#!/usr/bin/env python3

import os
import unittest

from openpilot.common.test import OpenpilotTestCase
from openpilot.common.params import Params
import openpilot.system.manager.manager as manager
from opendbc.car.structs import car
from openpilot.system.manager.process_config import driver_monitoring, managed_processes, procs
from openpilot.common.hardware import HARDWARE

os.environ['FAKEUPLOAD'] = "1"


class TestManager(OpenpilotTestCase):
  def setup_method(self):
    HARDWARE.set_power_save(False)

    # ensure clean CarParams
    params = Params()
    params.clear_all()

  def teardown_method(self):
    manager.manager_cleanup()

  def test_disable_driver_monitoring_configuration(self):
    params = Params()
    params.put_bool("DisableDriverMonitoring", True, block=True)
    params.put_bool("AlwaysOnDM", True, block=True)
    params.put_bool("RecordFrontLock", True, block=True)
    params.put_bool("RecordFront", True, block=True)
    params.put_bool("IsDriverViewEnabled", True, block=True)
    params.put_bool("DriverTooDistracted", True, block=True)

    manager.configure_driver_monitoring(params)

    assert os.environ["DISABLE_DRIVER"] == "1"
    assert params.get_bool("AlwaysOnDM")
    assert params.get_bool("RecordFrontLock")
    assert not params.get_bool("RecordFront")
    assert not params.get_bool("IsDriverViewEnabled")
    assert params.get("DriverTooDistracted") is None

    params.put_bool("DisableDriverMonitoring", False, block=True)
    manager.configure_driver_monitoring(params)
    assert "DISABLE_DRIVER" not in os.environ

  def test_driver_monitoring_process_predicate(self):
    params = Params()
    CP = car.CarParams.new_message()
    params.put_bool("DisableDriverMonitoring", False, block=True)
    assert driver_monitoring(True, params, CP)

    params.put_bool("DisableDriverMonitoring", True, block=True)
    params.put_bool("IsDriverViewEnabled", True, block=True)
    assert not driver_monitoring(True, params, CP)
    assert not driver_monitoring(False, params, CP)

  def test_duplicate_procs(self):
    assert len(procs) == len(managed_processes), "Duplicate process names"

  def test_set_params_with_default_value(self):
    params = Params()
    params.clear_all()

    os.environ['PREPAREONLY'] = '1'
    manager.main()
    for k in params.all_keys():
      default_value = params.get_default_value(k)
      if default_value is not None:
        assert params.get(k) == default_value
    assert params.get("OpenpilotEnabledToggle")
    assert params.get("RouteCount") == 0


if __name__ == "__main__":
  unittest.main()
