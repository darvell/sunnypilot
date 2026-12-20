"""Export eligible stock-mode planner samples from one local Crosstrek rlog to stdout."""
import argparse
import csv
from pathlib import Path
import sys
import warnings

from opendbc.can import CANParser
from openpilot.cereal.messaging import SubMaster
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.longitudinal_shadow import SERVICES, SHADOW_PARAM, eligible_sample, stock_crosstrek
from openpilot.tools.lib.logreader import LogReader
from scripts.subaru_research.analyze_stock_long import ADDRESSES, DBC, MESSAGES


def samples(reader):
  cp = reader.first('carParams')
  if not stock_crosstrek(cp):
    raise ValueError('requires a stock-cruise Crosstrek rlog with carParams')
  init = reader.first('initData')
  setting = next((int(e.value == b'1') for e in init.params.entries if e.key == SHADOW_PARAM), '') if init else ''
  sm = SubMaster(list(SERVICES))
  parser = CANParser(DBC, [(name, 0) for name in MESSAGES], 1)
  seen = {}
  start = None
  for event in reader:
    t = event.logMonoTime
    if start is None:
      start = t
    if event.which() == 'can':
      if not event.valid:
        seen.clear()
        continue
      frames = [(f.address, bytes(f.dat), f.src) for f in event.can if f.src == 1 and f.address in ADDRESSES]
      if frames:
        for addr in parser.update([t, frames]):
          seen[addr] = t
    elif event.which() in SERVICES:
      sm.update_msgs(t * 1e-9, [event])
      if event.which() != 'longitudinalPlan' or not eligible_sample(sm, t):
        continue
      cs, plan = sm['carState'], event.longitudinalPlan
      fresh = all(addr in seen and 0 <= t - seen[addr] <= 100_000_000 for addr in ADDRESSES)
      yield {'time_s': (t - start) / 1e9, 'shadow_setting': setting, 'speed_mps': cs.vEgo, 'set_kph': cs.vCruise,
             'target_mps2': plan.aTarget, 'should_stop': int(plan.shouldStop), 'source': str(plan.longitudinalPlanSource),
             'measured_mps2': cs.aEgo, 'hold': int(cs.standstill and cs.cruiseState.standstill),
             'eyesight_throttle_raw': parser.vl['ES_Distance']['Cruise_Throttle'] if fresh else '',
             'eyesight_brake_raw': parser.vl['ES_Brake']['Brake_Pressure'] if fresh else ''}


def main():
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument('rlog', type=Path)
  args = parser.parse_args()
  if not args.rlog.is_file():
    parser.error('expected a local rlog')
  with warnings.catch_warnings():
    warnings.simplefilter('error', RuntimeWarning)
    try:
      writer = None
      for row in samples(LogReader(str(args.rlog.resolve()), sources=[], sort_by_time=True)):
        if writer is None:
          writer = csv.DictWriter(sys.stdout, fieldnames=list(row))
          writer.writeheader()
        writer.writerow(row)
      if writer is None:
        parser.error('no eligible stock cruise samples')
    except (ValueError, RuntimeWarning) as exc:
      parser.error(str(exc))


if __name__ == '__main__':
  main()
