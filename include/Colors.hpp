#pragma once
#include <cstdint>
#include <algorithm>
#include <tuple>
#include <vector>
#include <cmath>

namespace Colors {

  class Palette {

    public:
      virtual ~Palette () = default;
      virtual uint32_t GetColor (double t) const = 0;

    // protected:

      static uint32_t PackRGBA (uint32_t r, uint32_t g, uint32_t b, uint32_t a = 255) {
        return (static_cast<uint32_t>(r) << 24) |
               (static_cast<uint32_t>(g) << 16) |
               (static_cast<uint32_t>(b) << 8)  |
               a;
      }
  };

  class GrayScalePalette : public Palette {

    public:
      uint32_t GetColor (double t) const override;
  };

  struct ColorStop {double pos; uint32_t r,g,b; };

  class GradientPalette : public Palette {
    
    private:
      std::vector<ColorStop> stops;

    public:
      
      GradientPalette (std::vector<ColorStop> s);
      uint32_t GetColor (double t) const override;

    private:

      static uint8_t Lerp (uint8_t a, uint8_t b, double t) {
        return static_cast<uint8_t>(a + (b - a) * t );
      }
  };

  class HsvCyclePalette : public Palette {

    double frequency;

    public:

      HsvCyclePalette (double freq = 1.0);

      uint32_t GetColor (double t) const override;

    private:

      static std::tuple<uint8_t,uint8_t,uint8_t> HsvToRGB(double h, double s, double v) {

        double c = v * s;
        double x = c * (1 - std::fabs(std::fmod(h / 60.0, 2) - 1));
        double m = v - c;
        double r,g,b;

        if      (h < 60)  { r=c; g=x; b=0; }
        else if (h < 120) { r=x; g=c; b=0; }
        else if (h < 180) { r=0; g=c; b=x; }
        else if (h < 240) { r=0; g=x; b=c; }
        else if (h < 300) { r=x; g=0; b=c; }
        else              { r=c; g=0; b=x; }

        return {
          static_cast<uint8_t>((r+m) * 255),
          static_cast<uint8_t>((g+m) * 255),
          static_cast<uint8_t>((b+m) * 255)
        };
      } 
  };

  class HslCyclePalette : public Palette {

    private:
      double frequency;

    public:

      explicit HslCyclePalette (double freq = 1.0);
      uint32_t GetColor (double t) const override;

    private:

      static std::tuple<uint8_t,uint8_t,uint8_t> HslToRGB (double h, double s, double l) {

        double c = (1 - std::fabs(2 * l - 1)) * s;
        double x = c * (1 - std::fabs(std::fmod(h / 60.0 ,2) - 1));
        double m = l - c / 2.0;
        double r,g,b;

        if      (h < 60.0)  { r=c; g=x; b=0; }
        else if (h < 120.0) { r=x; g=c; b=0; }
        else if (h < 180.0) { r=0; g=c; b=x; }
        else if (h < 240.0) { r=0; g=x; b=c; }
        else if (h < 300.0) { r=x; g=0; b=c; }
        else                { r=c; g=0; b=x; }

        return {
          static_cast<uint8_t>((r+m) * 255),
          static_cast<uint8_t>((g+m) * 255),
          static_cast<uint8_t>((b+m) * 255)
        };
      }
  };

  class HsiCyclePalette : public Palette {

    private:
      double frequency;

    public:
      explicit HsiCyclePalette (double frequency = 1.0);
      uint32_t GetColor (double t) const override;

    private:

      static std::tuple<uint8_t,uint8_t,uint8_t> HsiToRGB (double h, double s, double i) {

        h = std::fmod(h,360.0);

        double hrad = h * M_PI / 180.0;

        double r,g,b;

        if (h < 120.0) {

          b = i * (1 - s);
          r = i * (1 + (s * std::cos(hrad) / std::cos(60.0 * M_PI / 180.0 - hrad)));
          g = 3 * i - (b + r);
        }

        else if (h < 240.0) {

          double hshift = (h - 120.0) * M_PI / 180.0;
          r = i * (1 - s);
          g = i * (1 + (s * std::cos(hshift) / std::cos(60.0 * M_PI / 180.0 - hshift)));
          b = 3 * i - (r + g);
        }

        else {

          double hshift = (h - 240.0) * M_PI / 180.0;
          g = i * (1 - s);
          b = i * (1 + (s * std::cos(hshift) / std::cos(60.0 * M_PI / 180.0 - hshift)));
          r = 3 * i - (b + g);
        }
          return {
            static_cast<uint8_t>(std::clamp(r,0.0,1.0) * 255.0),
            static_cast<uint8_t>(std::clamp(g,0.0,1.0) * 255.0),
            static_cast<uint8_t>(std::clamp(b,0.0,1.0) * 255.0)
          };
      }
  };
}
