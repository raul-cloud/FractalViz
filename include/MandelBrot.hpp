#pragma once
#include "Fractal.hpp"

class MandelBrot : public Fractal{
  public:
    
    MandelBrot (int width, int height);
    ~MandelBrot ();

    void CreateFractal () override;

    void CreateFractalPartial (int startrow, int endrow);
};
