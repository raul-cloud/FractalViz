#pragma once
#include <cstdint>
#include <vector>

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
}
