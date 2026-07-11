#pragma once

#include "Fractal.hpp"

class Julia : public Fractal {

  public:
    Julia(int width, int height);
    ~Julia();
    void CreateFractal ();
    void CreateFractalPartial (int startrow, int endrow);
};
