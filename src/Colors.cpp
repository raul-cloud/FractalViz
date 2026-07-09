
#include "../include/Colors.hpp"
#include <algorithm>
#include <cstdint>

uint32_t Colors::GrayScalePalette::GetColor (double t) const {

  // if (iter >= itermax) return PackRGBA(0, 0, 0);

  uint8_t v = static_cast<uint8_t>(255.0 * t);
  return PackRGBA(v, v, v);
}

Colors::GradientPalette::GradientPalette (std::vector<Colors::ColorStop> s) :
  stops(std::move(s)) {}

uint32_t Colors::GradientPalette::GetColor (double t) const {

  t = std::clamp(t, 0.0, 1.0);

  for (int i{0}; i + 1 < static_cast<int>(stops.size()); ++i) {

    if (t >= stops[i].pos && t <= stops[i + 1].pos) {

      double localT = (t - stops[i].pos) / (stops[i + 1].pos - stops[i].pos);
      uint8_t r = Lerp (stops[i].r, stops[i + 1].r, localT);
      uint8_t g = Lerp (stops[i].g, stops[i + 1].g, localT);
      uint8_t b = Lerp (stops[i].b, stops[i + 1].b, localT);

      return PackRGBA(r, g, b);

    }
  }
  return PackRGBA(stops.back().r, stops.back().g, stops.back().b);
}

//
// Colors::GradientPalette classicblue({
//     {0.0, 0, 7, 100},
//     {0.16, 32, 107, 203},
//     {0.42, 237, 255, 255},
//     {0.6425, 255, 170, 0},
//     {0.8575, 0, 2, 0},
//     {1.0, 0, 7, 100}
//     });
