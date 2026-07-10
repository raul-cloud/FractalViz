#include "../include/MandelBrot.hpp"
#include <cmath>
#include <complex>


MandelBrot::MandelBrot(int width, int height) :
  Fractal(width, height)
{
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

void MandelBrot::CreateFractal () {
  
  for (int y{0}; y < height; ++y) {
    for (int x{0}; x < width; ++x) {
      std::complex<double> c(REAL_MIN + (REAL_MAX - REAL_MIN) * x / width,
                             IMAGINARY_MIN + (IMAGINARY_MAX - IMAGINARY_MIN) * y / height);
      std::complex<double> z = 0.0;
      int iter = 0;

      while (std::norm(z) < 256.0 && iter < ITERMAX) {
        
        z = z * z + c;
        iter++;
      }
      double smooth = static_cast<double>(iter);
      
      if (iter < ITERMAX) { 

        double logZn = std::log(std::norm(z)) / 2.0;
        double nu = std::log(logZn / std::log(2.0)) / std::log(2.0);
        smooth = iter + 1 - nu;
      }
      
      SmoothIter[y * width + x] = smooth; 
    }
  }
}
