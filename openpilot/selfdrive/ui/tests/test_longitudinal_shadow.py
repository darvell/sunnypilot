import unittest
from types import SimpleNamespace

from opendbc.car import structs
from opendbc.car.subaru.values import CAR
from openpilot.cereal import messaging
from openpilot.common.params import Params
from openpilot.common.prefix import OpenpilotPrefix
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.longitudinal_shadow import SHADOW_PARAM, SERVICES, shadow_text


class TestLongitudinalShadow(unittest.TestCase):
  def setUp(self):
    self.enterContext(OpenpilotPrefix())
    self.now = 3_000_000_000
    self.events = {s: messaging.new_message(s, valid=True, logMonoTime=self.now) for s in SERVICES}
    self.cc = self.events['carControl'].carControl
    self.cc.enabled = True
    self.events['selfdriveState'].selfdriveState.enabled = True
    self.cs = self.events['carState'].carState
    self.cs.gearShifter = 'drive'
    self.cs.canValid = self.cs.cruiseState.enabled = True
    self.cs.vCruise = 60.
    self.cs.aEgo = -.4
    self.plan = self.events['longitudinalPlan'].longitudinalPlan
    self.plan.modelMonoTime = self.now - 10_000_000
    self.plan.aTarget = -1.2
    cp = structs.CarParams(carFingerprint=CAR.SUBARU_CROSSTREK_2025, pcmCruise=True)
    self.ui = SimpleNamespace(started=True, crosstrek_shadow=True, CP=cp, sm=messaging.SubMaster(list(SERVICES)),
                              received_since_started=lambda s: self.ui.sm.seen[s])

  def read(self):
    self.now += 1_000_000
    self.ui.sm.update_msgs(self.now * 1e-9, [e.as_reader() for e in self.events.values()])
    return shadow_text(self.ui, self.now)

  def test_disabled_by_default_and_read_only(self):
    self.ui.crosstrek_shadow = Params().get(SHADOW_PARAM, return_default=True)
    self.assertIsNone(self.read())
    self.ui.crosstrek_shadow = True
    before = {k: v.to_dict() for k, v in self.events.items()}
    self.assertEqual(self.read(), 'Shadow -1.2    Car -0.4')
    self.assertEqual(before, {k: v.to_dict() for k, v in self.events.items()})
    self.plan.shouldStop = True
    self.assertEqual(self.read(), 'Shadow stop    Car -0.4')
    self.cs.standstill = self.cs.cruiseState.standstill = True
    self.assertEqual(self.read(), 'Shadow stop    Car hold')

  def test_drop_on_override_or_wrong_mode(self):
    for obj, field, val in [(self.ui.CP, 'openpilotLongitudinalControl', True), (self.ui.CP, 'carFingerprint', 'MOCK'),
                            (self.cc, 'longActive', True), (self.cc.cruiseControl, 'cancel', True), (self.ui, 'started', False),
                            (self.cs, 'gasPressed', True), (self.cs, 'brakePressed', True), (self.cs.cruiseState, 'enabled', False),
                            (self.cs, 'vCruise', 255.), (self.cs, 'canTimeout', True), (self.cs, 'gearShifter', 'reverse'),
                            (self.plan, 'aTarget', float('nan')), (self.plan, 'modelMonoTime', self.now - 500_000_000)]:
      with self.subTest(field=field):
        old = getattr(obj, field)
        setattr(obj, field, val)
        self.assertIsNone(self.read())
        setattr(obj, field, old)

  def test_late_or_invalid_stream(self):
    for event in self.events.values():
      event.valid = False
      self.assertIsNone(self.read())
      event.valid = True
      event.logMonoTime = self.now - 200_000_000
      self.assertIsNone(self.read())
      event.logMonoTime = self.now
      self.assertIsNotNone(self.read())
