#pragma once

#include <cstdint>
#include <memory>
#include <vector>
#include "Colors.hpp"

class MandelBrot {

  private:
    
    int width;
    int height;
  
    const int itermax;

    double REAL_MAX;
    double REAL_MIN;
    double IMAGINARY_MAX;
    double IMAGINARY_MIN;

    std::vector<double> smoothiter;
    std::unique_ptr<Colors::Palette> palette;


  public:

    std::vector<uint32_t> imagem;
    
    MandelBrot (int width, int height);
    ~MandelBrot ();

    void CreateMandelBrot ();
    
    std::vector<uint32_t>& ReturnImage ();

};
