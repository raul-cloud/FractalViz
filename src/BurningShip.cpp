
#include "../include/BurningShip.hpp"
#include <complex>
#include <cstdlib>
#include <chrono>
#include <iostream>
#include <vector>
#include <thread>

constexpr auto i_unit = std::literals::complex_literals::operator""i(1.L);

BurningShip::BurningShip (int _width, int _height) :
  Fractal(_width, _height)

  {

    palette = std::make_unique<Colors::HsvCyclePalette>(3.0);

    //
    // palette = std::make_unique<Colors::GradientPalette>(std::vector<Colors::ColorStop>{
    //     {0.0, 0, 7, 100},
    //     {0.16, 32,  107, 203},
    //     {0.42, 237, 255, 255},
    //     {0.6425, 255, 170, 0},
    //     {0.8575, 0,   2,   0},
    //     {1.0,  0,   7,   100}
    //     });
  }

BurningShip::~BurningShip  () {}

void BurningShip::CreateFractal () {
  
  std::vector<std::thread> Thread;
  const int MAXNUMTHREADS = 15;

  int RowsThreads = height / MAXNUMTHREADS;

  for (int i{0}; i < MAXNUMTHREADS; ++i) {

    int startrow = RowsThreads * i;
    int endrow = (i == MAXNUMTHREADS - 1) ? height : (i + 1) * RowsThreads;
    Thread.emplace_back(&BurningShip::CreateFractalPartial, this, startrow, endrow);
  }

  for (auto& i : Thread) {

    if (i.joinable()) i.join();
  }
}

void BurningShip::CreateFractalPartial (int startrow, int endrow) {

  for (int y{startrow}; y < endrow; ++y) { 
    for (int x{0}; x < width; ++x) {
      std::complex<double> c(REAL_MIN + (REAL_MAX - REAL_MIN) * x / width, 
                             IMAGINARY_MIN + (IMAGINARY_MAX - IMAGINARY_MIN) * y / height);
      std::complex<double> z = 0.0;

      int iter = 0;

      while (std::norm(z) < 256.00 && iter <= ITERMAX) {

        z = std::pow((std::abs(z.real()) + i_unit * (std::abs(z.imag()))), 2) + c;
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
