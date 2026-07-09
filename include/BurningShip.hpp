#pragma once

#include <cstdint>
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


  public:

    std::vector<uint32_t> imagem;
    
    BurningShip (int width, int height);
    ~BurningShip ();

    void CreateBurningShip ();
    
    std::vector<uint32_t>& ReturnImage ();

};
