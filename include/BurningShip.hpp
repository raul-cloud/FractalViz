#pragma once

#include "Colors.hpp"
#include <cstdint>
#include <memory>
#include <vector>

class BurningShip {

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
    
    BurningShip (int width, int height);
    ~BurningShip ();

    void CreateBurningShip ();

    void ZoomIn (int MouseX, int MouseY);
    void ZoomOut ();
    
    std::vector<uint32_t>& ReturnImage ();

};
