#pragma once

#include "lvgl.h"

namespace esphome::hubitat_dashboard {

inline void preserve_disabled_tint(lv_obj_t *button) {
  // LVGL 9 animates the theme's 50% grey recolor independently of the
  // background and color filter. Keep input disabled without tinting children.
  lv_obj_set_style_color_filter_opa(button, LV_OPA_TRANSP, LV_STATE_DISABLED);
  lv_obj_set_style_recolor_opa(button, LV_OPA_TRANSP, LV_STATE_DISABLED);
}

}  // namespace esphome::hubitat_dashboard
