"""Replay the longitudinal planner over a local stock-ACC Crosstrek rlog. No hardware or publishers.

This reuses recorded model actions, not camera inference. Planner state is private to
this process. We never construct a CarInterface or persist a modified CarParams.
"""
import argparse
from collections import Counter
import hashlib
import json
import math
from pathlib import Path
import warnings

import numpy as np

from opendbc.car.subaru.values import CAR
from openpilot.cereal import custom, log
from openpilot.common.prefix import OpenpilotPrefix
from openpilot.selfdrive.car.cruise import V_CRUISE_UNSET
from openpilot.selfdrive.controls.lib.longcontrol import LongCtrlState
from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner, LongitudinalPlanSource
from openpilot.selfdrive.modeld.constants import ModelConstants
from openpilot.tools.lib.logreader import LogReader

# At most three recorded periods old, using only data available at the model timestamp.
MAX_AGE_MS = {'carState': 30, 'controlsState': 30, 'carControl': 30, 'selfdriveState': 30,
              'radarState': 150, 'vehicleParameters': 150, 'modelV2': 0}
SOURCES = {v: k for k, v in LongitudinalPlanSource.schema.enumerants.items()}


def exclusion(events, t):
  for key, age_ms in MAX_AGE_MS.items():
    e = events.get(key)
    if e is None or not e.valid or not 0 <= t - e.logMonoTime <= age_ms * 1_000_000:
      return f'unavailable_{key}'
  cs = events['carState'].carState
  if not cs.canValid or cs.accFaulted or cs.steerFaultPermanent:
    return 'car_fault'
  if not cs.cruiseState.enabled or not events['selfdriveState'].selfdriveState.enabled or not events['carControl'].carControl.enabled:
    return 'not_engaged'
  if cs.brakePressed or cs.gasPressed or events['carControl'].carControl.cruiseControl.override:
    return 'driver_override'
  if not 0 < cs.vCruise < V_CRUISE_UNSET:
    return 'unset_speed'
  model = events['modelV2'].modelV2
  trajectories = (model.position.t, model.position.x, model.velocity.x, model.orientationRate.z)
  if (len(model.leadsV3) < 2 or not model.position.t or model.position.t[-1] <= 0 or
      any(len(v) != len(model.position.t) for v in trajectories)):
    return 'missing_model_data'
  if not all(math.isfinite(x) for v in trajectories for x in v):
    return 'nonfinite_input'
  radar = events['radarState'].radarState
  for idx, lead in enumerate((radar.leadOne, radar.leadTwo)):
    if lead.present and lead.modelProb > .5 and len(model.leadsV3[idx].a) != len(ModelConstants.LEAD_T_IDXS):
      return 'missing_lead_data'
  if not all(map(math.isfinite, (cs.vEgo, cs.aEgo, model.action.desiredAcceleration, events['vehicleParameters'].vehicleParameters.roll))):
    return 'nonfinite_input'
  return None


def shadow(path: Path) -> dict:
  if not path.is_file():
    raise ValueError('expected a local rlog file')
  with warnings.catch_warnings(record=True) as caught:
    warnings.simplefilter('always', RuntimeWarning)
    reader = LogReader(str(path), sources=[], sort_by_time=True)
    cp, sp = reader.first('carParams'), reader.first('carParamsSP')
  if cp is None or sp is None or cp.carFingerprint != CAR.SUBARU_CROSSTREK_2025:
    raise ValueError('expected a Crosstrek segment with carParams and carParamsSP')
  if cp.openpilotLongitudinalControl or not cp.pcmCruise or not sp.pcmCruiseSpeed:
    raise ValueError('expected recorded stock longitudinal control')

  # Like the upstream maneuver tests, simulate active planning only. This private
  # copy is never used for safety selection, control output, or any device API.
  planner_cp = cp.as_builder()
  planner_cp.openpilotLongitudinalControl = True
  optional = {'gpsLocation': log.GpsLocationData(), 'gpsLocationExternal': log.GpsLocationData(),
              'liveMapDataSP': custom.LiveMapDataSP(), 'carStateSP': custom.CarStateSP()}
  events = {}
  reasons, sources, coverage = Counter(), Counter(), Counter()
  faults = set()
  targets = []
  last_model = None
  planner = None
  for event in reader:
    key, t = event.which(), event.logMonoTime
    if key == 'pandaStates':
      faults.update(str(f) for p in event.pandaStates for f in p.faults)
    if key not in MAX_AGE_MS:
      continue
    if key == 'carControl' and event.carControl.longActive:
      raise ValueError('unexpected active longitudinal output in a stock trace')
    events[key] = event
    # A short driver intervention, fault or stream dropout between two model
    # messages must break continuity even if the next sample is healthy.
    if (not event.valid or (key == 'carState' and (event.carState.brakePressed or event.carState.gasPressed or
        not event.carState.canValid or not event.carState.cruiseState.enabled or event.carState.accFaulted)) or
        (key == 'carControl' and (not event.carControl.enabled or event.carControl.cruiseControl.override)) or
        (key == 'selfdriveState' and not event.selfdriveState.enabled)):
      planner = None
    if key != 'modelV2':
      continue
    coverage['modelFrames'] += 1
    reason = exclusion(events, t)
    if reason:
      reasons[reason] += 1
      planner = None
      continue
    sm = {name: getattr(e, name) for name, e in events.items()} | optional
    cs = sm['carState']
    if planner is None or last_model is None or t - last_model > 75_000_000:
      planner = LongitudinalPlanner(planner_cp, sp, init_v=cs.vEgo, init_a=cs.aEgo)
      coverage['intervals'] += 1
    last_model = t
    sm['controlsState'] = sm['controlsState'].as_builder()
    sm['controlsState'].longControlState = LongCtrlState.pid
    planner.update(sm)
    target = float(planner.output_a_target)
    if not math.isfinite(target):
      raise ValueError('nonfinite shadow target')
    targets.append(target)
    source = SOURCES[planner.mpc.source]
    radar = sm['radarState']
    if (source == 'lead0' and not radar.leadOne.present) or (source == 'lead1' and not radar.leadTwo.present):
      source = 'mpcFallback'
    sources[source] += 1
    coverage['withLead'] += int(radar.leadOne.present or radar.leadTwo.present)
    coverage['atStandstill'] += int(cs.standstill)
    coverage['stopRequested'] += int(planner.output_should_stop)
    coverage['negativeTarget'] += int(target < 0)
  return {'file': path.name, 'sha256': hashlib.sha256(path.read_bytes()).hexdigest(), 'transmitEnabled': False,
          'roadReadinessEstablished': False, 'perception': 'recorded modelV2; no new camera inference',
          'warnings': sorted({str(w.message) for w in caught}), 'pandaFaults': sorted(faults),
          'excluded': dict(reasons), 'coverage': dict(coverage), 'evaluated': len(targets), 'sources': dict(sources),
          'targetMps2': dict(zip(('min', 'median', 'max'), np.percentile(targets, [0, 50, 100]).tolist(), strict=True)) if targets else None}


def main() -> int:
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument('logs', nargs='+', type=Path)
  args = parser.parse_args()
  failed = False
  for path in args.logs:
    try:
      with OpenpilotPrefix():
        result = shadow(path)
      failed |= bool(result['warnings'] or result['pandaFaults'] or not result['evaluated'])
    except (ValueError, OSError) as exc:
      result = {'file': path.name, 'error': str(exc), 'transmitEnabled': False, 'roadReadinessEstablished': False}
      failed = True
    print(json.dumps(result, allow_nan=False))
  return int(failed)


if __name__ == '__main__':
  raise SystemExit(main())
