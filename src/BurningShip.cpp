
#include "../include/BurningShip.hpp"
#include <complex>
#include <cstdlib>
#include <memory>
#include <algorithm>


constexpr double zoom = 0.5;
constexpr auto i_unit = std::literals::complex_literals::operator""i(1.L);

BurningShip::BurningShip (int _width, int _height) :
  width(_width), height(_height),
  itermax (100),
  REAL_MAX(2.0), REAL_MIN(-2.0),
  IMAGINARY_MAX(2.5), IMAGINARY_MIN(-2.5),
  smoothiter(width * height, 0.0),
  imagem(width * height, 0x000000FF) {

    palette = std::make_unique<Colors::GradientPalette>(std::vector<Colors::ColorStop>{
        {0.0, 0, 7, 100},
        {0.16, 32,  107, 203},
        {0.42, 237, 255, 255},
        {0.6425, 255, 170, 0},
        {0.8575, 0,   2,   0},
        {1.0,  0,   7,   100}
        });
  }

BurningShip::~BurningShip  () {}

void BurningShip::CreateBurningShip() {
  for (int y{0}; y < height; ++y) { 
    for (int x{0}; x < width; ++x) {
      std::complex<double> c(REAL_MIN + (REAL_MAX - REAL_MIN) * x / width, 
                             IMAGINARY_MIN + (IMAGINARY_MAX - IMAGINARY_MIN) * y / height);
      std::complex<double> z = 0.0;

      int iter = 0;

      while (std::norm(z) < 256.00 && iter <= itermax) {

        z = std::pow((std::abs(z.real()) + i_unit * (std::abs(z.imag()))), 2) + c;
        iter++;
      }

      double smooth = static_cast<double>(iter);

      if (iter < itermax) { 
        
        double logZn = std::log(std::norm(z)) / 2.0;
        double nu = std::log(logZn / std::log(2.0)) / std::log(2.0);
        smooth = iter + 1 - nu;
      }

      smoothiter[y * width + x] = smooth; 
    }
  }
  
  for (int i = 0; i < width * height; ++i) {

    double smooth = smoothiter[i];

    if (smooth >= itermax) {
      imagem[i] = Colors::Palette::PackRGBA(0, 0, 0); 
      continue;
    }

    double t = smooth / itermax;
    t = std::clamp(t, 0.0, 1.0);
    imagem[i] = palette->GetColor(t); 
  }
}

void BurningShip::ZoomIn(int MouseX, int MouseY) {

  

  double real = REAL_MIN + (REAL_MAX - REAL_MIN) * static_cast<double>(MouseX) / width;
  double imaginary = IMAGINARY_MIN + (IMAGINARY_MAX - IMAGINARY_MIN) * static_cast<double>(MouseY) / height;

  double realwidth = (REAL_MAX - REAL_MIN) * zoom;
  double imaginaryheight = (IMAGINARY_MAX - IMAGINARY_MIN) * zoom;


  REAL_MAX = real + realwidth / 2.0;
  REAL_MIN = real - realwidth / 2.0;

  IMAGINARY_MAX = imaginary + imaginaryheight / 2.0;
  IMAGINARY_MIN = imaginary - imaginaryheight / 2.0;

}

void BurningShip::ZoomOut () {

  REAL_MAX = 2.0;
  REAL_MIN = -2.0;

  IMAGINARY_MAX = 2.5;
  IMAGINARY_MIN = -2.5;
}


std::vector<uint32_t>& BurningShip::ReturnImage () {
  return this->imagem;
}
