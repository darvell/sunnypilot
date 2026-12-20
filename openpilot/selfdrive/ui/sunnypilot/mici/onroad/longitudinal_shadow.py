"""Read the stock planner and car telemetry already recorded by loggerd. No control output."""
import math

from opendbc.car import structs
from opendbc.car.subaru.values import CAR
from openpilot.selfdrive.car.cruise import V_CRUISE_UNSET

SHADOW_PARAM = 'CrosstrekLongitudinalShadow'
SERVICES = ('longitudinalPlan', 'carState', 'carControl', 'selfdriveState')


def stock_crosstrek(cp) -> bool:
  return (cp is not None and cp.carFingerprint == CAR.SUBARU_CROSSTREK_2025 and cp.pcmCruise and
          not cp.openpilotLongitudinalControl and not cp.passive and not cp.dashcamOnly)


def eligible_sample(sm, now_ns: int) -> bool:
  if not all(sm.seen[s] and sm.valid[s] and sm.alive[s] and
             0 <= now_ns - sm.logMonoTime[s] <= 150_000_000 for s in SERVICES):
    return False
  cs, cc, plan = sm['carState'], sm['carControl'], sm['longitudinalPlan']
  if (not cs.canValid or cs.canTimeout or cs.accFaulted or cs.gearShifter != structs.CarState.GearShifter.drive or
      not cs.cruiseState.enabled or cs.cruiseState.nonAdaptive or not sm['selfdriveState'].enabled or
      not cc.enabled or cc.longActive or cc.cruiseControl.cancel or cc.cruiseControl.override or cs.brakePressed or cs.gasPressed):
    return False
  if not (0 < cs.vCruise < V_CRUISE_UNSET and math.isfinite(plan.aTarget) and math.isfinite(cs.aEgo)):
    return False
  if not now_ns - 150_000_000 <= plan.modelMonoTime <= sm.logMonoTime['longitudinalPlan']:
    return False
  return True


def shadow_text(state, now_ns: int) -> str | None:
  if not state.crosstrek_shadow or not state.started or not stock_crosstrek(state.CP):
    return None
  sm = state.sm
  if not all(state.received_since_started(s) for s in SERVICES) or not eligible_sample(sm, now_ns):
    return None
  cs, plan = sm['carState'], sm['longitudinalPlan']
  target = 'stop' if plan.shouldStop else f'{plan.aTarget:+.1f}'
  actual = 'hold' if cs.standstill and cs.cruiseState.standstill else f'{cs.aEgo:+.1f}'
  return f'Shadow {target}    Car {actual}'
