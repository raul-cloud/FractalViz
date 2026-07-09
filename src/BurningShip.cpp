
#include "../include/BurningShip.hpp"
#include <complex>
#include <cstdlib>


constexpr auto i_unit = std::literals::complex_literals::operator""i(1.L);

BurningShip::BurningShip (int _width, int _height) :
  width(_width), height(_height),
  itermax (1000),
  REAL_MAX(2.0), REAL_MIN(-2.0),
  IMAGINARY_MAX(1.5), IMAGINARY_MIN(-1.5),
  imagem(width * height, 0x000000FF) {}

BurningShip::~BurningShip  () {}

void BurningShip::CreateBurningShip() {

  for (int y{0}; y < height; ++y) { 
    for (int x{0}; x < width; ++x) {
      
      std::complex<double> c(REAL_MIN + (REAL_MAX - REAL_MIN) * x / width, 
                             IMAGINARY_MIN + (IMAGINARY_MAX - IMAGINARY_MIN) * y / height);

      std::complex<double> z = 0.0;

      int iter = 0;

      while (std::norm(z) < 4.00 && iter <= itermax) {

        z = std::pow((std::abs(z.real()) + i_unit * (std::abs(z.imag()))), 2) + c;
        iter++;
      }

      imagem[y * width + x] = iter;
    }
  }

  for (int i{0}; i < width * height; ++i) {

    int numiter = imagem[i];

    uint32_t gray = static_cast<uint32_t>(255.0 * numiter / itermax);
    uint32_t color = (gray << 24) | (gray << 16) | (gray << 8) | 0xFF;

    imagem[i] = color;
  }
}

std::vector<uint32_t>& BurningShip::ReturnImage () {
  return this->imagem;
}
