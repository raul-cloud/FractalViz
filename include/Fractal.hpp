#pragma once 

#include "Colors.hpp"
#include <memory>
#include <vector>

constexpr double zoom = 0.5;

class Fractal {

  protected:

    int width;
    int height;

    const int ITERMAX;

    double REAL_MAX;
    double REAL_MIN;
    double IMAGINARY_MAX;
    double IMAGINARY_MIN;

    std::vector<double> SmoothIter;
    std::unique_ptr<Colors::Palette> palette;
    std::vector<uint32_t> imagem;

  public:

    Fractal (int width, int height);
    
    virtual ~Fractal () = default;

    virtual void CreateFractal () = 0;

    void PaintFractal ();

    void ZoomIn (int MouseX, int MouseY);
    void ZoomOut (int MouseX, int MouseY);
    void ResetImage ();

    std::vector<uint32_t>& ReturnImage ();

};
