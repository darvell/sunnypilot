from opendbc.can import CANPacker
from opendbc.car import Bus, structs
from opendbc.car.subaru.interface import CarInterface
from opendbc.car.subaru.values import CAR, DBC
from openpilot.cereal import custom, log, messaging
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.car.helpers import convert_to_capnp
from openpilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlanner
from openpilot.sunnypilot.selfdrive.controls.lib.e2e_alerts_helper import E2EAlertsHelper
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP, ET


class TestStockHoldAlert(OpenpilotTestCase):
  def setup_method(self):
    platform = CAR.SUBARU_CROSSTREK_2025
    cp = CarInterface.get_non_essential_params(platform)
    self.ci = CarInterface(cp, CarInterface.get_non_essential_params_sp(cp, platform))
    self.ci.update([])
    self.packer = CANPacker(DBC[platform][Bus.pt])
    self.sm = messaging.SubMaster(['carState', 'carStateSP', 'carControl', 'radarState', 'modelV2', 'controlsState',
                                    'selfdriveState', 'liveMapDataSP', 'vehicleParameters', 'gpsLocation', 'gpsLocationExternal'], poll='modelV2')
    Params().put_bool('LeadDepartAlert', True, block=True)
    Params().put_bool('GreenLightAlert', True, block=True)
    self.helper = E2EAlertsHelper()
    self.planner = None
    self.control_skew = 0
    self.n = 0

  def sample(self, gap, *, hold=True, lead=True, brake=False, enabled=True, stale=False, canceled=False, moving=False, valid=True):
    self.n += 1
    t = self.n * 50_000_000
    frames = [self.packer.make_can_msg(name, bus, {}) for name, bus in (
      ('Throttle', 0), ('Brake_Pedal', 0), ('BodyInfo', 0), ('Dashlights', 0), ('Steering_Torque', 0),
      ('Steering_2', 0), ('ES_LKAS_State', 2), ('ES_STATIC_1', 2), ('CruiseControl', 1), ('ES_Brake', 1))]
    frames.append(self.packer.make_can_msg('Wheel_Speeds', 1, dict.fromkeys(('FL', 'FR', 'RL', 'RR'), 10 if moving else 0)))
    frames.extend([self.packer.make_can_msg('Transmission', 0, {'Gear': 121}),
                   self.packer.make_can_msg('Brake_Status', 1, {'Brake': brake}),
                   self.packer.make_can_msg('ES_Status', 1, {'Cruise_Activated': not canceled, 'Cruise_Hold': hold}),
                   self.packer.make_can_msg('ES_DashStatus', 2, {'Cruise_On': 1, 'Cruise_State': 3 if hold else 0, 'Car_Follow': lead})])
    if not stale:
      frames.append(self.packer.make_can_msg('ES_Distance', 1, {'Car_Follow': lead, 'Distance_Swap': 1, 'Close_Distance': gap}))
    cs, sp = self.ci.update([(t, frames)])
    msgs = {key: messaging.new_message(key, valid=True, logMonoTime=t) for key in self.sm.services}
    msgs['carState'].carState = cs
    msgs['carStateSP'].carStateSP = convert_to_capnp(sp)
    msgs['carStateSP'].valid = valid
    msgs['carControl'].logMonoTime = max(0, t + self.control_skew)
    cc = msgs['carControl'].carControl
    cc.enabled = enabled
    cc.cruiseControl.resume = hold  # even a planner hint may not actuate stock HOLD
    _, sends = self.ci.apply(cc.as_reader(), structs.CarControlSP(), t)
    assert not any(addr in (0x40, 0x139, 0x220, 0x221, 0x222) for addr, _, _ in sends)
    model = msgs['modelV2'].modelV2
    model.position.x, model.position.t = [0., 100.], [0., 10.]
    model.orientationRate.z, model.velocity.x = [.01, .01], [1., 1.]
    msgs['selfdriveState'].selfdriveState.enabled = enabled
    self.sm.update_msgs(t / 1e9, [msg.as_reader() for msg in msgs.values()])
    if self.planner is not None:
      self.planner.update(self.sm)
      events = self.planner.events_sp
    else:
      events = EventsSP()
      self.helper.update(self.sm, events)
    assert not self.helper.green_light_alert
    assert events.has(custom.OnroadEventSP.EventName.e2eChime) == self.helper.lead_depart_alert
    if self.helper.lead_depart_alert:
      assert len(events.create_alerts([ET.PERMANENT])) == 1
    return self.helper.lead_depart_alert

  def test_one_notification_per_stop(self):
    assert not any(self.sample(1.2) for _ in range(100))
    alerts = [self.sample(2.6) for _ in range(30)]
    assert sum(alerts) == 1 and not any(alerts[:6])
    assert not any(self.sample(1.2) for _ in range(40))
    assert not any(self.sample(3.2) for _ in range(40))
    assert not self.sample(3., moving=True, hold=False)
    assert not any(self.sample(1.2) for _ in range(40))
    assert sum(self.sample(3.) for _ in range(20)) == 1

  def test_no_chime_without_fresh_confirmed_hold(self):
    for condition in ({'hold': False}, {'lead': False}, {'brake': True}, {'canceled': True}, {'enabled': False}, {'valid': False}):
      with self.subTest(condition=condition):
        assert not any(self.sample(1.2, **condition) for _ in range(45))
        assert not any(self.sample(3., **condition) for _ in range(20))

  def test_noise_saturation_and_stale_range(self):
    assert not any(self.sample(1.2) for _ in range(40))
    assert not any(self.sample(1.4) for _ in range(10))
    assert not self.sample(3.)
    assert not any(self.sample(3., stale=True) for _ in range(10))
    assert not any(self.sample(1.2) for _ in range(40))
    assert not any(self.sample(5.) for _ in range(20))

  def test_published_event_uses_lead_chime_not_green_light(self):
    planner = LongitudinalPlanner(self.ci.CP, self.ci.CP_SP)
    self.planner = planner
    self.helper = planner.e2e_alerts_helper
    packets = []

    class Sink:
      def send(self, name, event):
        assert name == 'longitudinalPlanSP'
        packets.append(event.to_bytes())

    for gap in [1.2] * 40 + [3.] * 20:
      if self.sample(gap):
        planner.publish_longitudinal_plan_sp(self.sm, Sink())
    assert len(packets) == 1
    with log.Event.from_bytes(packets[0]) as msg:
      assert msg.valid
      plan = msg.longitudinalPlanSP
      assert plan.e2eAlerts.leadDepartAlert and not plan.e2eAlerts.greenLightAlert
      events = EventsSP()
      events.add_from_msg(plan.events)
      assert events.create_alerts([ET.PERMANENT])[0].audible_alert == log.SelfdriveState.AudibleAlert.prompt

  def test_cancel_or_brake_while_departure_pending(self):
    for condition in ({'brake': True}, {'canceled': True}, {'lead': False}, {'valid': False}):
      with self.subTest(condition=condition):
        assert not any(self.sample(1.2) for _ in range(40))
        assert not any(self.sample(3.) for _ in range(6))
        assert not self.sample(3., **condition)
        assert not any(self.sample(3.) for _ in range(10))

  def test_service_order_and_age(self):
    self.control_skew = -200_000_000
    assert not any(self.sample(1.2) for _ in range(40))
    assert not any(self.sample(3.) for _ in range(20))
    self.control_skew = 3_000_000
    assert not any(self.sample(1.2) for _ in range(40))
    assert sum(self.sample(3.) for _ in range(20)) == 1

  def test_disabled_by_default(self):
    Params().remove('LeadDepartAlert')
    self.helper = E2EAlertsHelper()
    assert not any(self.sample(1.2) for _ in range(40))
    assert not any(self.sample(3.) for _ in range(20))
