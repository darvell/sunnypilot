import csv
import json
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory
import unittest

from scripts.subaru_research.analyze_gen3_long import analyze_stock_csv


class TestStockResponse(unittest.TestCase):
  def setUp(self):
    temp = TemporaryDirectory()
    self.addCleanup(temp.cleanup)
    self.path = Path(temp.name) / 'stock.csv'

  def write_trace(self, times, **changes):
    with self.path.open('w', newline='') as f:
      base = {'time_s': 0, 'vEgo': 10, 'aEgo': 1, 'gasPressed': False, 'brakePressed': False,
              'cruiseEnabled': True, 'standstill': False, 'ES_Distance.Cruise_Throttle': 1900,
              'ES_Brake.Brake_Pressure': 0, 'ES_Status.Cruise_RPM': 1200, 'ES_Status.Cruise_Activated': 1}
      writer = csv.DictWriter(f, fieldnames=base)
      writer.writeheader()
      for i, t in enumerate(times):
        writer.writerow({**base, 'time_s': t, **{k: v[i] for k, v in changes.items() if i in v}})

  def fit(self):
    result = subprocess.run([sys.executable, '-m', 'scripts.subaru_research.fit_stock_long', str(self.path)],
                            check=True, capture_output=True, text=True)
    return json.loads(result.stdout)['breakpoints'][2]

  def test_export_preserves_short_pedal_press(self):
    from openpilot.cereal import messaging
    from openpilot.tools.lib.logreader import save_log
    from scripts.subaru_research.test_stop_and_go_research import StockCan

    car = StockCan()
    events = []
    for tick in range(20):
      t = 1_000_000_000 + tick * 10_000_000
      state = messaging.new_message('carState', valid=True, logMonoTime=t)
      state.carState.canValid = True
      state.carState.cruiseState.enabled = True
      state.carState.gasPressed = tick == 7
      events.append(state.as_reader())
      if tick % 5 == 0:
        frames = car.frames({(1, 0x220): 'ES_Brake', (1, 0x221): 'ES_Distance', (1, 0x222): 'ES_Status'})
        msg = messaging.new_message('can', len(frames), valid=True, logMonoTime=t + 1)
        for c, frame in zip(msg.can, frames, strict=True):
          c.address, c.dat, c.src = frame
        events.append(msg.as_reader())
    path = self.path.with_suffix('.zst')
    save_log(str(path), events)
    subprocess.run([sys.executable, '-m', 'scripts.subaru_research.analyze_stock_long', str(path), '--output', str(self.path)], check=True)
    with self.path.open() as f:
      self.assertEqual([r['valid'] for r in csv.DictReader(f)], ['True', 'True', 'False', 'True'])

  def test_time_not_row_count(self):
    self.write_trace([0, .01, .05, .10, .15, .20, .25, .30, .35, .40], aEgo={9: -.1})
    self.assertEqual(self.fit()['sample_counts']['positive'], 0)
    self.assertEqual(analyze_stock_csv(self.path)['lightDeceleration']['rows'], 1)

  def test_intervening_pedal_or_disengagement_invalidates_window(self):
    for key in ('gasPressed', 'brakePressed', 'cruiseEnabled'):
      with self.subTest(key=key):
        self.write_trace([i * .05 for i in range(9)], **{key: {3: key != 'cruiseEnabled'}}, aEgo={8: -.1})
        self.assertEqual(analyze_stock_csv(self.path)['lightDeceleration']['rows'], 0)
        self.assertIsNone(self.fit()['base_throttle'])

  def test_gaps_and_empty_bins_are_not_calibrations(self):
    self.write_trace([0, .05, .1, .15, .3, .35, .4, .45, .5])
    fit = self.fit()
    self.assertEqual(fit['sample_counts']['positive'], 0)
    self.assertIsNone(fit['max_brake_p99'])

  def test_clean_regular_trace(self):
    self.write_trace([i * .05 for i in range(10)], aEgo={8: 0, 9: -.1})
    self.assertEqual(self.fit()['base_throttle'], 1900)
    self.assertEqual(analyze_stock_csv(self.path)['lightDeceleration']['rows'], 1)
