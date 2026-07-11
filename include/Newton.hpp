#pragma once 

#include "Fractal.hpp"

class Newton : public Fractal {

  public:

    Newton (int width, int height);
    ~Newton ();

    void CreateFractal ();

    void CreateFractalPartial (int startrow, int endrow);
};
