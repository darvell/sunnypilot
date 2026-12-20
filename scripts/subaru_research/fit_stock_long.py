import argparse
import json
from pathlib import Path

import numpy as np

if __package__:
  from .stock_response import StockResponse
else:
  from stock_response import StockResponse

SPEED_BREAKPOINTS = [0., 5., 10., 15., 20., 25., 30.]


def quantile(values, percentile):
  return float(np.quantile(values, percentile)) if len(values) else None


def main() -> None:
  parser = argparse.ArgumentParser(description="Derive empirical stock EyeSight longitudinal tables from analyze_stock_long.py CSV output")
  parser.add_argument("csv", type=Path)
  parser.add_argument("--throttle-delay", type=float, default=0.4)
  parser.add_argument("--brake-delay", type=float, default=0.25)
  parser.add_argument("--sample-period", type=float, default=0.05, help="expected cadence in seconds, not a row offset")
  args = parser.parse_args()

  data = StockResponse(args.csv)
  gas, gas_end = data.windows('throttle', args.throttle_delay, args.sample_period)
  brake, brake_end = data.windows('brake', args.brake_delay, args.sample_period)
  gas_speed, gas_accel = data.speed[gas], data.accel[gas_end]
  gas_throttle, gas_rpm, gas_brake = data.throttle[gas], data.rpm[gas], data.brake[gas]
  brake_speed, brake_accel, brake_value = data.speed[brake], data.accel[brake_end], data.brake[brake]

  result = {"source": str(args.csv), "interval_validity_recorded": data.interval_validity,
            "response_windows": {"throttle": len(gas), "brake": len(brake)},
            "delays_s": {"throttle": args.throttle_delay, "brake": args.brake_delay}, "breakpoints": []}

  for speed_bp in SPEED_BREAKPOINTS:
    window = 2. if speed_bp < 20. else 3.
    near_gas = ((np.abs(gas_speed - speed_bp) <= window) &
                (gas_brake == 0) & (gas_throttle > 808))
    base = near_gas & (np.abs(gas_accel) <= 0.15)
    positive = near_gas & (gas_accel >= 0.35)

    near_brake = ((np.abs(brake_speed - speed_bp) <= window) &
                  (brake_value > 0) & (brake_accel <= -0.2))

    values = {
      "speed_mps": speed_bp,
      "base_throttle": quantile(gas_throttle[base], 0.5),
      "max_throttle_p99": quantile(gas_throttle[positive], 0.99),
      "base_rpm": quantile(gas_rpm[base], 0.5),
      "max_rpm_p99": quantile(gas_rpm[positive], 0.99),
      "max_brake_p99": quantile(brake_value[near_brake], 0.99),
      "sample_counts": {"base": int(base.sum()), "positive": int(positive.sum()), "brake": int(near_brake.sum())},
    }
    result["breakpoints"].append(values)

  print(json.dumps(result, indent=2))


if __name__ == "__main__":
  main()
