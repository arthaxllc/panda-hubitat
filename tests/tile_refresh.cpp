// Host-side LVGL regression. Build with the same LVGL sources as ESPHome.
#include "components/hubitat_dashboard/tile_style.h"
#include <cassert>
#include <initializer_list>
#include <cstdio>

static uint16_t pixels[96 * 64];
static uint16_t sample;
static unsigned changes;
static void flush(lv_display_t *display, const lv_area_t *area, uint8_t *data) {
  if (area->x1 <= 40 && area->x2 >= 40 && area->y1 <= 30 && area->y2 >= 30) {
    const auto *buf = lv_display_get_buf_active(display);
    const auto pixel = *static_cast<uint16_t *>(lv_draw_buf_goto_xy(buf, 40 - area->x1, 30 - area->y1));
    if (pixel != sample) ++changes;
    sample = pixel;
  }
  lv_display_flush_ready(display);
}
static void settle(lv_display_t *display) {
  for (int i = 0; i < 40; ++i) {
    lv_tick_inc(5);
    lv_timer_handler();
    lv_refr_now(display);
  }
}
int main() {
  lv_init();
  auto *display = lv_display_create(96, 64);
  lv_display_set_buffers(display, pixels, nullptr, sizeof(pixels), LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(display, flush);
  for (bool on : {false, true}) {
    auto *button = lv_button_create(lv_screen_active());
    lv_obj_set_size(button, 88, 56);
    lv_obj_set_pos(button, 0, 0);
    lv_obj_set_state(button, LV_STATE_CHECKED, on);
    const auto color = lv_color_hex(on ? 0x2c2f35 : 0x141f30);
    const auto disabled = LV_STATE_DISABLED | (on ? LV_STATE_CHECKED : 0);
    lv_obj_set_style_bg_color(button, color, on ? LV_STATE_CHECKED : 0);
    lv_obj_set_style_bg_color(button, color, disabled);
    lv_obj_set_style_color_filter_opa(button, LV_OPA_TRANSP, LV_STATE_DISABLED);
    for (bool fixed : {false, true}) {
      if (fixed) esphome::hubitat_dashboard::preserve_disabled_tint(button);
      settle(display);
      changes = 0;
      lv_obj_add_state(button, LV_STATE_DISABLED);
      settle(display);
      assert(lv_obj_has_state(button, LV_STATE_DISABLED));
      lv_obj_remove_state(button, LV_STATE_DISABLED);
      settle(display);
      std::printf("checked=%d fixed=%d sample changes=%u\n", on, fixed, changes);
      assert(fixed ? changes == 0 : changes >= 2);
    }
    lv_obj_delete(button);
  }
  lv_display_delete(display);
}
