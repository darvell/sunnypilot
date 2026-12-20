# 2024 Crosstrek: what is missing for openpilot longitudinal?

**Research decision, 2026-12-15.** Keep EyeSight as the only longitudinal authority on the existing car. The 1.0 speed planner runs. None of the available logs establish a safe transition to openpilot control. This is a lab research tree, not an install recommendation. Cabin-camera configuration is independent of this decision.

## Which control path can work?

1. **Stock ACC with a driver-selected speed.** Already supported. EyeSight commands the engine and brakes. Openpilot can assist laterally. This does not give the model the ability to stop for a signal, command a speed, or resume after HOLD. A displayed recommendation or AVH is not longitudinal actuation.
2. **Supervisory speed control with EyeSight retained.** Attractive for following and braking, but requires a documented, bounded speed-request interface with accepted-speed feedback and explicit driver priority. No such confirmed interface was found on this vehicle. Camera announcements are not independent Set/Resume inputs. Even a proven speed-setting interface would not, by itself, implement stop-to-zero or restart.
3. **Direct control.** The only path here to full model-directed longitudinal. Before considering a vehicle test, prove an independent engagement/cancellation source and single command ownership on a representative, isolated hardware-in-the-loop rig. Preserve stock emergency braking and fault recovery. Do not use ordinary cruise Main as Set. A vehicle-specific hardware/control interface may be necessary; the Gen1 relay approach is not portable as-is.

The main technical difference is topology. Gen2 Subaru D puts the factory distance, brake and status messages on the alternate bus. Steering interception is on a different path. The current steering relay does not isolate the longitudinal sender. Brake and throttle signals also exist on the alternate bus, so camera-side stop-and-go traffic is not evidence of receiver acceptance. Sending competing requests, clearing errors, relaxing Panda checks or raising steering limits would not resolve ownership.

## Evidence required, in order

- **Establish a healthy stock baseline first.** Obtain the exact lab harness revision and OEM wiring diagram, and a complete, labeled stationary recording from the actual vehicle with factory functions intact. Preserve all bus timestamps, counter/checksum health, Panda build, startup sequence, full-rate rlogs, CarParams/CarParamsSP, and independent timestamps for physical Main, Set, Resume, Cancel, distance and pedal inputs, including negative controls. Separate startup bus faults from persistent faults; `interruptRateCan2` was present even in passive recordings. See `audit_passive_capture.py`. An incomplete or faulted capture is not a pass.
- **Prove intent independently.** Compare each physical press and release with factory state and commanded speed. A signal that merely echoes an ACC state change is not a button. If the proposed control mode loses the only source of intent, stop and resolve the input interface. `opendbc_repo/opendbc/car/subaru/carstate.py` contains an experimental Main-edge substitute, not evidence of a physical Set button. A mode request, ignition edge or restored connection must not start motion.
- **Prove arbitration and recovery off-vehicle.** Demonstrate one recognized command owner at each boundary, including cold start, crank, restart, loss of power, communication loss and factory return. Verify stock emergency braking, manual brake priority, immediate cancellation, and no unintended re-engagement. Require independent measurement at the receiving side, not just a host TX log, a diagnostic response, or Panda acceptance. If ownership or factory safety retention cannot be proven with this hardware, stay stock.
- **Measure response on this specific car.** Preserve synchronized vehicle speed, acceleration, pedals, gear, grades, lead track, stock requests, HOLD, and independently observed movement. Estimate response delays separately from engine/brake behavior and use held-out traces. Establish low-speed stopping, sustained hold and deliberate resume separately. Do not extrapolate from unobserved bins or a different trim. Do not treat an ideal planner maneuver as a measured stopping distance.

## What was actually measured

- Route 28/0: negative response `7f 28 22` at +0.944 s from first CAN. The response address is `0x78f`, not the request address. After that reply there were 717 physical bus-1 messages **each** for `0x220`, `0x221`, `0x222` over another 38.54 s, excluding returned/rejected echoes. Zero `longActive` messages. A later relay fault does not establish the earlier steering fault's cause. This route is not a brake test.
- Route 26/0: 790 model messages, 40 ACC-engaged, four with no initialized speed. 36 planner updates in one interval (~1.8 s): 28 model-limited, eight cruise-limited, no leads, negative targets or stops. `interruptRateCan2` present. 31 eligible throttle-response windows at 400 ms and 34 brake-channel windows at 250 ms, but **zero positive braking samples meeting the fit criteria**. These are assumed comparison delays, not calibrated delays. Route 1e/29 is partial and cannot be used as a clean run.
- In the public 2025 stock CSV, 3,705 time-aligned light-deceleration observations show a positive brake request in 21.9% of cases, versus 7.3% for the existing experimental mapping. This comparison uses future acceleration as a retrospective label. It does not establish stopping performance, a new brake threshold or suitability for the 2024 car. Older CSVs do not preserve the validity of intervening 100 Hz states.
- Indexed search found 22 repositories with Crosstrek plus longitudinal references, 11 distinct controller blobs. Every corresponding interface sampled disabled alpha longitudinal. Cross-checked commaai/opendbc#3689, #3795 and #3945-49, mpurnell1's Forester work, NylonDiamond's 2024 observations and StarPilot. This is not an exhaustive survey of private or experimental branches.

## Offline tools

Use the built sunnypilot environment from the repository root. The shadow CLI accepts local stock-ACC rlogs with both car parameter messages. There is no actuator or CAN publisher in it. It uses a private planner-only copy and retained model outputs, not a fresh perception run from video. Navigation/optional map inputs use defaults. It reports a nonzero exit on warnings, Panda faults, unsupported input, or no evaluated samples. An MPC fallback is not a detected lead.

```sh
python -m scripts.subaru_research.shadow_longitudinal <stock-rlog.zst>
python -m scripts.subaru_research.analyze_stock_long <stock-rlog.zst> --output stock.csv
python -m scripts.subaru_research.fit_stock_long stock.csv
python -m scripts.subaru_research.analyze_gen3_long --stock-csv stock.csv
python -m unittest scripts.subaru_research.test_stock_response scripts.subaru_research.test_shadow_longitudinal
```

The response tools pair timestamps within half a nominal period and reject gaps over 1.5 periods or a pedal, disengagement or invalid sample inside a window. The exporter records validity between consecutive observations. Missing bins return null, not a prior speed's fitted values. For independent controller-ownership and HOLD checks, see `stop-and-go-review.md` and `stop_and_go_research.py`. None of the tools enable vehicle longitudinal control.
