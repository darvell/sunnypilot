"""Planner-only synthetic scenarios and recorded-input contracts, not actuator tests."""
from pathlib import Path
from tempfile import TemporaryDirectory

import numpy as np
from opendbc.car.subaru.interface import CarInterface
from opendbc.car.subaru.values import CAR
from openpilot.cereal import messaging
from openpilot.common.realtime import DT_MDL
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner
from openpilot.selfdrive.controls.radard import KalmanParams, Track
from openpilot.selfdrive.test.longitudinal_maneuvers.maneuver import Maneuver
from openpilot.tools.lib.logreader import save_log
from scripts.subaru_research.shadow_longitudinal import shadow


class TestCrosstrekPlanner(OpenpilotTestCase):
  def test_ideal_lead_response(self):
    cp = CarInterface.get_non_essential_params(CAR.SUBARU_CROSSTREK_2025)
    sp = CarInterface.get_non_essential_params_sp(cp, cp.carFingerprint)
    assert not cp.openpilotLongitudinalControl and sp.pcmCruiseSpeed
    simulated = cp.as_reader().as_builder()
    simulated.openpilotLongitudinalControl = True
    # Maneuver.evaluate() hardcodes Honda. Use its synthetic perception and ideal
    # acceleration integrator, but instantiate the planner with our delay instead.
    scenarios = [
      ('approach', 20, 90, [0, 1], [20, 0]),
      ('follow', 20, 35, [0, 10, 20], [20, 20, 0]),
      ('depart', 0, 5, [0, 5, 10], [0, 0, 5]),
      ('hold', 0, 5, [0, 15], [0, 0]),
    ]
    for name, speed, gap, times, lead in scenarios:
      with self.subTest(scenario=name):
        m = Maneuver(name, 30, initial_speed=speed, initial_distance_lead=gap, lead_relevancy=True,
                     speed_lead_values=lead, breakpoints=times, cruise_values=[20.] * len(times))
        m.planner = LongitudinalPlanner(simulated, sp, init_v=speed)
        m.track = Track(0, float(m.v_lead[0]), KalmanParams(DT_MDL))
        for i in range(len(m.t) - 1):
          m._step(i)
        assert np.isfinite(m.a_ego).all()
        assert min(m.x_lead[:len(m.t)] - m.x_ego) > .4
        if speed == 0:
          assert max(m.v_ego[m.t < 5]) == 0.
        if name == 'depart':
          assert abs(m.v_ego[-1] - 5.) < .2
        else:
          assert m.v_ego[-1] < .1 and m.planner.output_should_stop
        if name == 'hold':
          assert max(m.v_ego) == 0.

  def test_local_rlog(self):
    events = []

    def add(key, ms):
      msg = messaging.new_message(key, valid=True, logMonoTime=1_000_000_000 + ms * 1_000_000)
      events.append(msg)
      return getattr(msg, key)

    cp = add('carParams', 0)
    cp.carFingerprint = CAR.SUBARU_CROSSTREK_2025
    cp.pcmCruise = True
    cp.longitudinalActuatorDelay = .15
    add('carParamsSP', 0).pcmCruiseSpeed = True
    for t in (50, 100, 150, 200, 250):
      if t != 200:  # no fresh car state on this model step
        cs = add('carState', t - 1)
        cs.vEgo, cs.vCruise, cs.canValid = 5., 30., True
        cs.cruiseState.enabled = True
        cs.brakePressed = t == 100
      add('selfdriveState', t - 1).enabled = True
      cc = add('carControl', t - 1)
      cc.enabled = True
      for key in ('radarState', 'vehicleParameters', 'controlsState'):
        add(key, t - 1)
      model = add('modelV2', t)
      model.position.x, model.position.t = [0., 50.], [0., 10.]
      if t != 250:  # incomplete vision trajectory on the last step
        model.orientationRate.z, model.velocity.x = [.01, .01], [5., 5.]
      model.init('leadsV3', 2)
    with TemporaryDirectory() as folder:
      path = Path(folder) / 'rlog.zst'
      save_log(str(path), [e.as_reader() for e in events])
      result = shadow(path)
      assert result['evaluated'] == 2 and result['coverage']['intervals'] == 2
      assert result['excluded'] == {'driver_override': 1, 'unavailable_carState': 1, 'missing_model_data': 1}
      assert not result['transmitEnabled'] and not result['roadReadinessEstablished']
      cc.longActive = True
      save_log(str(path), [e.as_reader() for e in events])
      with self.assertRaisesRegex(ValueError, 'unexpected active'):
        shadow(path)
