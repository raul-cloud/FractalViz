#include "../include/JuliaSet.hpp"
#include <complex>
#include <thread>
#include <numbers>
#include <cmath>

Julia::Julia (int width, int height) :
  Fractal(width, height) {

    palette = std::make_unique<Colors::HslCyclePalette>(1.0);
    // palette = std::make_unique<Colors::GradientPalette>(std::vector<Colors::ColorStop>{
    //     {0.0, 0, 7, 100},
    //     {0.16, 32,  107, 203},
    //     {0.42, 237, 255, 255},
    //     {0.6425, 255, 170, 0},
    //     {0.8575, 0,   2,   0},
    //     {1.0,  0,   7,   100}
    //     });

  }

Julia::~Julia () {}

void Julia::CreateFractal () {
  
  std::vector<std::thread> Thread;
  const int MAXNUMTHREADS = 15;

  int RowsThreads = height / MAXNUMTHREADS;

  for (int i{0}; i < MAXNUMTHREADS; ++i) {

    int startrow = RowsThreads * i;
    int endrow = (i == MAXNUMTHREADS - 1) ? height : (i + 1) * RowsThreads;
    Thread.emplace_back(&Julia::CreateFractalPartial, this, startrow, endrow);
  }

  for (auto& i : Thread) {

    if (i.joinable()) i.join();
  }
}

void Julia::CreateFractalPartial (int startrow, int endrow) {
  for (int y{startrow}; y < endrow; ++y) { 
    for (int x{0}; x < width; ++x) {
      std::complex<double> z(REAL_MIN + (REAL_MAX - REAL_MIN) * x / width, 
                             IMAGINARY_MIN + (IMAGINARY_MAX - IMAGINARY_MIN) * y / height);
      //std::complex<double> c(-0.7600,-0.0900);
      //std::complex<double> c(-0.4,0.6);
      double phi = std::numbers::phi_v<double>;
      //std::complex<double> c(phi - 2.0, phi - 1.0);
      //std::complex<double> c(-1.476, 0.0);
      std::complex<double> c(-0.80, 0.156);
      //
      int iter = 0;

      while (std::norm(z) < 256.00 && iter <= ITERMAX) {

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
