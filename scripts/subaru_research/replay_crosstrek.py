"""Check saved Crosstrek rlogs against the stock-long controller and Panda. Never sends CAN.

The input is logged carControl, not a closed-loop drive. --mads and --comfort select
independent replay configurations, not device settings. A partial log is not a pass.
"""
import argparse
from collections import Counter
from itertools import islice
import json
from pathlib import Path
import warnings

from opendbc.car import gen_empty_fingerprint, structs
from opendbc.car.car_helpers import FRAME_FINGERPRINT
from opendbc.car.can_definitions import CanData
from opendbc.car.fw_versions import match_fw_to_car
from opendbc.car.subaru.interface import CarInterface
from opendbc.car.subaru.values import CAR
from opendbc.safety import ALTERNATIVE_EXPERIENCE
from opendbc.safety.tests.libsafety import libsafety_py
from opendbc.sunnypilot.car.interfaces import _initialize_subaru_comfort
from openpilot.tools.lib.logreader import LogReader


def replay(path: Path, *, mads: bool, comfort: bool) -> dict:
  if not path.is_file():
    raise ValueError(f"not a saved log: {path}")
  platform = CAR.SUBARU_CROSSTREK_2025
  with warnings.catch_warnings(record=True) as caught:
    warnings.simplefilter('always', RuntimeWarning)
    reader = LogReader(str(path), sources=[])
    recorded = reader.first('carParams')
  if recorded is not None and recorded.carFingerprint != platform:
    raise ValueError('log carParams does not match the Crosstrek')
  fw = list(recorded.carFw) if recorded is not None else []
  if fw and match_fw_to_car(fw, '') != (True, {platform}):
    raise ValueError('firmware does not uniquely match the Crosstrek')
  fingerprint = gen_empty_fingerprint()
  for messages in islice(reader.filter('can'), FRAME_FINGERPRINT):
    for frame in messages:
      if frame.src < 3:
        fingerprint[frame.src][frame.address] = len(frame.dat)
  cp = CarInterface.get_params(platform, fingerprint, fw, False, False, docs=False)
  sp = CarInterface.get_params_sp(cp, platform, fingerprint, fw, False, False, docs=False)
  if cp.openpilotLongitudinalControl or cp.dashcamOnly:
    raise ValueError("expected the stock-long Crosstrek angle configuration")
  if comfort:
    _initialize_subaru_comfort(cp, sp, {"SubaruAutoVehicleHold": "1", "SubaruStopStartOff": "1"})
  if mads:
    cp.alternativeExperience |= ALTERNATIVE_EXPERIENCE.ENABLE_MADS
  ci = CarInterface(cp, sp)
  safety = libsafety_py.libsafety
  cc = structs.CarControl()
  cc_sp = structs.CarControlSP()
  stats: Counter = Counter()
  faults: Counter = Counter()
  tx: Counter = Counter()
  last_tick = None
  first_can = None
  previous_angle_frame = None
  previous_request = False
  for msg in reader:
    t = msg.logMonoTime
    if msg.which() == 'pandaStates' and msg.pandaStates:
      # Before this handshake the stock camera legitimately appears on the main bus.
      if str(msg.pandaStates[0].safetyModel) != 'subaru':
        if last_tick is not None:
          faults['left_subaru_mode'] += 1
        last_tick = None
        previous_request = False
        previous_angle_frame = None
      elif last_tick is None:
        safety.init_tests()
        safety.set_current_safety_param_sp(sp.safetyParam)
        safety.set_alternative_experience(cp.alternativeExperience)
        safety.safety_mads_alternative_experience()
        if safety.set_safety_hooks(structs.CarParams.SafetyModel.subaru, cp.safetyConfigs[0].safetyParam) != 0:
          raise RuntimeError('failed to initialize Subaru safety')
        if bool(safety.get_enable_mads()) != mads:
          raise RuntimeError('incorrect MADS configuration')
        last_tick = t
    if msg.which() == 'carControl':
      command = msg.carControl
      cc.enabled, cc.latActive = command.enabled, command.latActive
      cc.actuators.steeringAngleDeg = command.actuators.steeringAngleDeg
      cc.hudControl.leadVisible = command.hudControl.leadVisible
      cc.cruiseControl.cancel = command.cruiseControl.cancel
      stats['commands'] += 1
    if msg.which() != 'can':
      continue
    first_can = t if first_can is None else first_can
    frames = [CanData(c.address, c.dat, c.src) for c in msg.can if c.src < 3]
    if last_tick is not None:
      safety.set_timer((t // 1000) & 0xFFFFFFFF)
      for addr, data, bus in frames:
        if not safety.safety_rx_hook(libsafety_py.make_CANPacket(addr, bus, data)):
          faults[f'invalid_rx_{addr:#x}'] += 1
    cs, _ = ci.update([(t, frames)])
    _, sends = ci.apply(cc.as_reader(), cc_sp, t)
    if last_tick is None:
      continue
    stats['samples'] += 1
    if t - first_can > 5_000_000_000 and not cs.canValid:
      faults['can_invalid_after_startup'] += 1
    if t - last_tick >= 1_000_000_000:
      last_tick = t
      safety.safety_tick()
      stats['watchdog_ticks'] += 1
      if not safety.safety_config_valid():
        faults['watchdog_invalid'] += 1
    if cc.latActive and any(addr == 0x124 for addr, _, _ in sends):
      stats['logged_lat_active'] += 1
      stats['driver_grip'] += cs.steeringPressed
    for addr, data, bus in sends:
      tx[hex(addr)] += 1
      if not safety.safety_tx_hook(libsafety_py.make_CANPacket(addr, bus, data)):
        faults[f'rejected_tx_{addr:#x}'] += 1
      if addr == 0x124:
        if previous_angle_frame is not None and stats['samples'] - previous_angle_frame != 2:
          faults['angle_cadence'] += 1
        previous_angle_frame = stats['samples']
        request = bool(data[1] & 0x10)
        stats['steering_requests'] += request
        # This counts request-bit transitions, not missing messages or proven
        # unwanted disengagements. Driver handoffs can be intentional.
        stats['request_drops_while_lat_active'] += previous_request and not request and cc.latActive
        stats['requests_with_driver_press'] += request and cs.steeringPressed
        previous_request = request
    if safety.get_relay_malfunction():
      faults['relay_malfunction'] += 1
    if safety.safety_redundancy_fault:
      faults['redundancy_fault'] += 1
  for key in ('watchdog_ticks', 'commands'):
    if not stats[key]:
      faults[f'no_{key}'] += 1
  if not tx['0x124']:
    faults['no_angle_stream'] += 1
  return {"firmware_checked": bool(fw), "mads": mads, "comfort": comfort, "stats": stats, "tx": tx, "faults": faults,
          "warnings": sorted({str(w.message) for w in caught if issubclass(w.category, RuntimeWarning)})}


def main() -> int:
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument('logs', type=Path, nargs='+')
  parser.add_argument('--mads', action='store_true')
  parser.add_argument('--comfort', action='store_true')
  args = parser.parse_args()
  failed = False
  for path in args.logs:
    result = replay(path, mads=args.mads, comfort=args.comfort)
    print(json.dumps({'log': str(path), **result}, sort_keys=True))
    failed |= bool(result['faults'] or result['warnings'])
  return int(failed)


if __name__ == '__main__':
  raise SystemExit(main())
