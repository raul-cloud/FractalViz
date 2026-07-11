#include "../include/Newton.hpp"
#include <complex>
#include <thread>

Newton::Newton (int width, int height) :
  Fractal(width, height) {

  }

Newton::~Newton () {}

void Newton::CreateFractal () {

  std::vector<std::thread> Thread;
  const int MAXNUMTHREADS = 15;
  int RowsThreads = height / MAXNUMTHREADS;

  for (int i{0}; i < MAXNUMTHREADS; ++i) {

    int startrow = RowsThreads * i;
    int endrow = (i == MAXNUMTHREADS - 1) ? height : (i + 1) * RowsThreads;
    Thread.emplace_back(&Newton::CreateFractalPartial, this, startrow, endrow);
  }

  for (auto& i : Thread) {

    if (i.joinable()) i.join();
  }


}

void Newton::CreateFractalPartial (int startrow, int endrow) {

  for (int y{startrow}; y < endrow; ++y) {
    for (int x{0}; x < width; ++x) {

      std::complex<double> z(0.5,1.2);

      std::complex<double> alpha = 1.0;

      int iter = 0;


      while (std::norm(z) < 256.0 && iter < ITERMAX) {

        std::complex<double> Pz = std::pow(z, 3) - 1.0;
        std::complex<double> dPz = 3.0 * (std::pow(z, 2));

        z = z - (alpha * (Pz / dPz));

        iter++;
      }

      double smooth = static_cast<double>(iter);

      if (iter < ITERMAX) {

        double logZn = std::log(std::norm(z)) / 2.0;
        double nu =  std::log(logZn / std::log(2.0)) / std::log(2.0);
        smooth = iter + 1 - nu;
      }
      SmoothIter[y * width + x] = smooth;
    }
  }
}
