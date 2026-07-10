#pragma once
#include "Fractal.hpp"

class BurningShip : public Fractal{
  public:

    BurningShip (int width, int height);
    ~BurningShip ();

    void CreateFractal () override;

    void CreateFractalPartial (int startrow, int endrow);
};
