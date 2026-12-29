#pragma once

#include <array>
#include <cstdint>

namespace esphome::dashboard_config {

// Main-loop only. A flush may cover just part of one tile. Keep the last
// submitted RGB565 sample for each slot, never a pointer into LVGL's buffer.
struct RenderTrace {
  struct Flush {
    uint32_t ms;
    uint8_t covered, changed;
    bool last;
  };
  std::array<Flush, 32> recent{};
  uint32_t flushes{}, frames{}, invalidations{}, unreadable{}, changes{};
  uint32_t polls{}, failures{}, disabled_edges{};
  uint8_t initialized{};
  std::array<uint16_t, 6> previous{};

  template<typename ReadPixel>
  void submit(uint32_t ms, bool last, bool large, ReadPixel read) {
    Flush event{ms, 0, 0, last};
    for (unsigned i = 0; i < previous.size(); ++i) {
      // Blank strip between the icon and the state badge, on the 3x2 grid.
      const int x = 16 + (i % 3) * (large ? 264 : 260) + 92;
      const int y = 72 + (i / 3) * 168 + 28;
      uint16_t pixel;
      if (!read(x, y, pixel)) continue;
      const uint8_t mask = 1U << i;
      event.covered |= mask;
      if ((initialized & mask) && pixel != previous[i]) event.changed |= mask;
      initialized |= mask;
      previous[i] = pixel;
    }
    if (event.changed) ++changes;
    if (last) ++frames;
    recent[flushes++ % recent.size()] = event;
  }
};

}  // namespace esphome::dashboard_config
