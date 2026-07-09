
#include "../include/MandelBrot.hpp"
#include <algorithm>
#include <cmath>
#include <complex>
#include <memory>


MandelBrot::MandelBrot(int _width, int _height) :
  width(_width), height(_height),
  itermax (50),
  REAL_MAX(2.0), REAL_MIN(-2.0),
  IMAGINARY_MAX(1.5), IMAGINARY_MIN(-1.5),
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

MandelBrot::~MandelBrot () {}

void MandelBrot::CreateMandelBrot() {
    
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            std::complex<double> c(
                REAL_MIN + (REAL_MAX - REAL_MIN) * x / width,
                IMAGINARY_MIN + (IMAGINARY_MAX - IMAGINARY_MIN) * y / height);
            std::complex<double> z = 0.0;
            int iter = 0;

            while (std::norm(z) < 256.0 && iter < itermax) {
                z = z * z + c;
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

std::vector<uint32_t>& MandelBrot::ReturnImage () {
  return this->imagem;
}

