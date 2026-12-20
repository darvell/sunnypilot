# Crosstrek longitudinal shadow (comma four)

With the car off, open Settings > Developer > longitudinal shadow. The switch defaults off and appears after a stock-cruise 2024–25 Crosstrek is recognized. It does not enable alpha control. EyeSight retains cruise, braking and resume.

During engaged adaptive cruise, Shadow is the running stock-mode planner's acceleration target and Car is measured acceleration, both in m/s². Negative numbers mean deceleration. `Shadow stop` is a planner decision, not a traffic light classifier, brake command or promise to stop. `Car hold` means both the car and cruise report standstill. The display hides on alerts, pedal input, invalid or old data, and narrow navigation views. It does not run the separate experimental-control MPC configuration.

Normal route logging already records planner, vehicle, and CAN messages regardless of the switch. The switch is stored in the route's initData. For a local full rlog, from the source checkout:

```sh
.venv/bin/python -m scripts.subaru_research.export_longitudinal_shadow /path/to/rlog.zst > shadow.csv
```

Rows use the newest preceding state at each eligible plan, not screenshots or evidence the HUD was visible. `shadow_setting` is 1 for on, 0 for off, blank when absent (including older routes). `source` selects the acceleration candidate; `should_stop` can come from a different candidate. EyeSight throttle and brake fields are raw factory requests, not acceleration or measured hydraulic pressure. They are blank without fresh bus 1 messages. A nonzero exit means the export is unusable. Keep route data private.
