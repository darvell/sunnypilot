import argparse
import json
from pathlib import Path

import numpy as np

if __package__:
  from .stock_response import StockResponse
else:
  from stock_response import StockResponse


def bit(data: bytes, index: int) -> int:
  return (data[index // 8] >> (index % 8)) & 1


def analyze_stock_csv(path: Path) -> dict:
  from opendbc.car.subaru.carcontroller import CarController

  data = StockResponse(path)
  start, end = data.windows('throttle', .4)
  aligned_speed, future_accel = data.speed[start], data.accel[end]
  observed_throttle, observed_rpm, observed_brake = data.throttle[start], data.rpm[start], data.brake[start]
  predicted = np.array([CarController.longitudinal_commands(a, v) for a, v in zip(future_accel, aligned_speed, strict=True)]).reshape(-1, 3)

  light_decel = (future_accel >= -0.3) & (future_accel < -0.03)
  standstill_engaged = data.clean & data.standstill
  zero_negative = {str(speed_mps): {
    "negative": CarController.longitudinal_commands(-0.001, speed_mps),
    "zero": CarController.longitudinal_commands(0.0, speed_mps),
  } for speed_mps in (0.0, 5.0, 10.0, 20.0, 30.0)}

  def median(values, mask):
    return float(np.median(values[mask])) if mask.any() else None

  return {
    "path": str(path),
    "rows": len(data.t),
    "intervalValidityRecorded": data.interval_validity,
    "responseWindows": len(start),
    "durationSeconds": float(data.t[-1] - data.t[0]) if len(data.t) else 0.0,
    "engagedNoPedalRows": int(data.clean.sum()),
    "engagedStandstillRows": int(standstill_engaged.sum()),
    "standstillHold": {
      "throttleMedian": median(data.throttle, standstill_engaged),
      "rpmMedian": median(data.rpm, standstill_engaged),
      "brakeMedian": median(data.brake, standstill_engaged),
      "brakeP99": float(np.quantile(data.brake[standstill_engaged], 0.99)) if standstill_engaged.any() else None,
    },
    "lightDeceleration": {
      "rows": int(light_decel.sum()),
      "observedThrottleMedian": median(observed_throttle, light_decel),
      "observedRpmMedian": median(observed_rpm, light_decel),
      "observedBrakeActiveFraction": float(np.mean(observed_brake[light_decel] > 0)) if light_decel.any() else None,
      "predictedThrottleMedian": median(predicted[:, 0], light_decel),
      "predictedRpmMedian": median(predicted[:, 1], light_decel),
      "predictedBrakeActiveFraction": float(np.mean(predicted[:, 2][light_decel] > 0)) if light_decel.any() else None,
    },
    "zeroAccelContinuity": zero_negative,
  }


def route_events(identifier: str):
  from openpilot.tools.lib.logreader import LogReader, LogsUnavailable, ReadMode

  try:
    return LogReader(identifier, default_mode=ReadMode.RLOG, sort_by_time=True)
  except LogsUnavailable:
    return LogReader(identifier + "/a", default_mode=ReadMode.RLOG, sort_by_time=True)


def analyze_route(identifier: str) -> dict:
  current_state = None
  counts = {
    "cruiseControlFrames": 0,
    "cruiseButtonsFrames": 0,
    "legacyCruiseOnNonzero": 0,
    "legacyCruiseActivatedNonzero": 0,
    "legacyMainButtonNonzero": 0,
    "legacySetButtonNonzero": 0,
    "legacyResumeButtonNonzero": 0,
    "gen3CruiseOffMatchesAvailable": 0,
    "gen3CruiseOffLabeledFrames": 0,
  }

  for event in route_events(identifier):
    which = event.which()
    if which == "carState":
      current_state = event.carState
      continue
    if which != "can":
      continue

    for frame in event.can:
      if frame.src != 1:
        continue
      data = bytes(frame.dat)
      if frame.address == 0x240:
        counts["cruiseControlFrames"] += 1
        counts["legacyCruiseOnNonzero"] += bit(data, 40)
        counts["legacyCruiseActivatedNonzero"] += bit(data, 41)
        if current_state is not None:
          available = bool(current_state.cruiseState.available)
          counts["gen3CruiseOffMatchesAvailable"] += int((not bool(bit(data, 28))) == available)
          counts["gen3CruiseOffLabeledFrames"] += 1
      elif frame.address == 0x146:
        counts["cruiseButtonsFrames"] += 1
        counts["legacyMainButtonNonzero"] += bit(data, 42)
        counts["legacySetButtonNonzero"] += bit(data, 43)
        counts["legacyResumeButtonNonzero"] += bit(data, 44)

  labeled = counts["gen3CruiseOffLabeledFrames"]
  return {
    "route": identifier,
    **counts,
    "gen3CruiseOffAvailableMatchRate": counts["gen3CruiseOffMatchesAvailable"] / labeled if labeled else None,
  }


def main() -> None:
  parser = argparse.ArgumentParser(description="Audit Gen3 Subaru longitudinal assumptions against route evidence")
  parser.add_argument("--stock-csv", type=Path, action="append", default=[])
  parser.add_argument("--route", action="append", default=[])
  parser.add_argument("--output", type=Path)
  args = parser.parse_args()

  result = {
    "stockCommandData": [analyze_stock_csv(path) for path in args.stock_csv],
    "cruiseSignalData": [analyze_route(route) for route in args.route],
  }
  text = json.dumps(result, indent=2, sort_keys=True) + "\n"
  if args.output is None:
    print(text, end="")
  else:
    args.output.write_text(text)
    print(f"wrote {args.output}")


if __name__ == "__main__":
  main()
