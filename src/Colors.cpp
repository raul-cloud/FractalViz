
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

Colors::HsvCyclePalette::HsvCyclePalette(double freq) :
  frequency(freq) {}

uint32_t Colors::HsvCyclePalette::GetColor(double t) const {

  if (t >= 1.0) return PackRGBA(0, 0, 0);

  double hue = std::fmod(t * 360.0 * frequency, 360.0);
  auto [r,g,b] = HsvToRGB(hue, 1.0, 1.0);

  return PackRGBA(r, g, b);
}

Colors::HslCyclePalette::HslCyclePalette (double freq) :
  frequency(freq) {}

uint32_t Colors::HslCyclePalette::GetColor (double t) const {

  if (t >= 1.0) return PackRGBA(0, 0, 0);

  double hue = std::fmod(t * 360.0 * frequency, 360.0);
  auto [r,g,b] = HslToRGB(hue, 0.5, 0.4);

  return PackRGBA(r, g, b);
}

Colors::HsiCyclePalette::HsiCyclePalette(double freq) :
  frequency(freq) {}

  uint32_t Colors::HsiCyclePalette::GetColor (double t) const {

    if (t >= 1.0) return PackRGBA(0, 0, 0);

    double hue = std::fmod(t * 360.0 * frequency, 360.0);
    auto [r, g, b] = HsiToRGB(hue, 1.0, 1.0);

    return PackRGBA(r, g, b);
  }
