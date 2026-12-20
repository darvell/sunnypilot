"""Timestamp-aligned observations from analyze_stock_long exports. No actuation."""
import csv
from pathlib import Path

import numpy as np


class StockResponse:
  def __init__(self, path: Path):
    with path.open(newline='') as f:
      rows = list(csv.DictReader(f))

    def numbers(key, default=''):
      return np.array([float(row.get(key, default) or 'nan') for row in rows], dtype=float)

    self.interval_validity = bool(rows and 'valid' in rows[0])
    self.t = numbers('time_s')
    if not np.isfinite(self.t).all() or np.any(np.diff(self.t) <= 0):
      raise ValueError('expected a single chronological stock trace')
    self.speed, self.accel = numbers('vEgo'), numbers('aEgo')
    self.throttle = numbers('ES_Distance.Cruise_Throttle')
    self.rpm = numbers('ES_Status.Cruise_RPM')
    self.brake = numbers('ES_Brake.Brake_Pressure')
    self.standstill = np.array([r['standstill'] == 'True' for r in rows], dtype=bool)
    self.clean = np.array([r['cruiseEnabled'] == 'True' and r['brakePressed'] == r['gasPressed'] == 'False'
                           and r.get('valid', 'True') == 'True' for r in rows], dtype=bool)
    self.clean &= np.isfinite([self.speed, self.accel, self.throttle, self.brake, self.rpm]).all(axis=0)
    self.clean &= numbers('ES_Status.Cruise_Activated') == 1
    for field in ('ES_Status.Cruise_Fault', 'ES_Distance.Cruise_Fault', 'ES_Distance.Cruise_Soft_Disable',
                  'ES_Brake.Cruise_Brake_Fault', 'ES_Brake.AEB_Status'):
      self.clean &= numbers(field, '0') == 0
    # The exporter can emit several rows for a single ECU cycle. Do not count a held
    # request twice just because the other two messages arrived in a later envelope.
    self.fresh = {}
    for name, key in [('throttle', 'raw_0x221'), ('brake', 'raw_0x220')]:
      self.fresh[name] = np.array([key not in row or bool(row[key] and (i == 0 or rows[i-1][key] != row[key]))
                                   for i, row in enumerate(rows)], dtype=bool)

  def windows(self, signal: str, delay: float, period: float = .05) -> tuple[np.ndarray, np.ndarray]:
    if not np.isfinite([delay, period]).all() or delay < 0 or period <= 0:
      raise ValueError('expected finite nonnegative delay and positive sample period')
    # Never extrapolate the tail. Pair with the closest sample within half a period.
    start = np.flatnonzero(self.clean & self.fresh[signal])
    target = self.t[start] + delay
    right = np.searchsorted(self.t, target)
    keep = right < len(self.t)
    start, target, right = start[keep], target[keep], right[keep]
    left = np.maximum(start, right - 1)
    end = np.where(target - self.t[left] <= self.t[right] - target, left, right)
    # A single invalid row anywhere in the interval invalidates the observation,
    # even if a pedal was released or cruise re-engaged before the endpoint.
    gap = np.diff(self.t, prepend=self.t[:1]) > 1.5 * period
    breaks = np.cumsum(~self.clean | gap)
    ok = (np.abs(self.t[end] - target) <= period / 2) & (breaks[start] == breaks[end]) & (end >= start)
    return start[ok], end[ok]
