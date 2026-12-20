"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import time

import raylib_nb as rl

from openpilot.selfdrive.ui.mici.onroad.hud_renderer import HudRenderer
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.longitudinal_shadow import shadow_text
from openpilot.selfdrive.ui.sunnypilot.onroad.blind_spot_indicators import BlindSpotIndicators
from openpilot.selfdrive.ui.sunnypilot.onroad.rear_sonar import RearSonarIndicators
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.text_measure import measure_text_cached


class HudRendererSP(HudRenderer):
  def __init__(self):
    super().__init__()
    self.blind_spot_indicators = BlindSpotIndicators()
    self.rear_sonar_indicators = RearSonarIndicators()
    self._sp_engaged: bool = False

  def _update_state(self) -> None:
    super()._update_state()
    self.blind_spot_indicators.update()
    self.rear_sonar_indicators.update()

    sp_engaged = ui_state.engaged
    if sp_engaged != self._sp_engaged:
      self._chestnut_fade_time = rl.get_time() if sp_engaged else 0
    self._sp_engaged = sp_engaged

  def _render(self, rect: rl.Rectangle) -> None:
    super()._render(rect)
    self.blind_spot_indicators.render(rect)
    self.rear_sonar_indicators.render(rect)

    if not self._can_draw_top_icons or rect.width < 440 or self.rear_sonar_indicators.detected:
      return
    text = shadow_text(ui_state, time.monotonic_ns())
    if text is not None:
      size = 18
      width = measure_text_cached(self._font_semi_bold, text, size).x
      x, y = rect.x + (rect.width - width) / 2, rect.y + rect.height - 60
      rl.draw_rectangle_rounded(rl.Rectangle(x - 10, y - 3, width + 20, 28), 0.5, 6, rl.Color(0, 0, 0, 190))
      rl.draw_text_ex(self._font_semi_bold, text, rl.Vector2(x, y), size, 0, rl.WHITE)
