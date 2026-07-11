#include "../include/Fractal.hpp"
#include <algorithm>

Fractal::Fractal (int width, int height) :
  width(width), height(height),
  ITERMAX(500),
  REAL_MAX(2.0), REAL_MIN (-2.0),
  IMAGINARY_MAX (2.5), IMAGINARY_MIN (-2.5),
  SmoothIter (width * height, 0.0),
  imagem (width * height, 0x000000FF) {}

void Fractal::PaintFractal () {

  for (int i{0}; i < width * height; ++i) {

    double Smooth = SmoothIter[i];
    
    if (Smooth >= ITERMAX) {

      imagem[i] = Colors::Palette::PackRGBA(0, 0, 0);
      continue;
    }

    double t = Smooth / ITERMAX;
    t = std::clamp(t, 0.0, 1.0);
  
    imagem[i] = palette->GetColor(t);
  }
}

void Fractal::ZoomIn (int MouseX, int MouseY) {
  
  double real = REAL_MIN + (REAL_MAX - REAL_MIN) * static_cast<double>(MouseX) / width;
  double imaginary = IMAGINARY_MIN + (IMAGINARY_MAX - IMAGINARY_MIN) * static_cast<double>(MouseY) / height;

  double realwidth = (REAL_MAX - REAL_MIN) * zoom;
  double imaginaryheight = (IMAGINARY_MAX - IMAGINARY_MIN) * zoom;

  REAL_MAX = real + realwidth / 2.0;
  REAL_MIN = real - realwidth / 2.0;
  
  IMAGINARY_MAX = imaginary + imaginaryheight / 2.0;
  IMAGINARY_MIN = imaginary - imaginaryheight / 2.0;
}

void Fractal::ZoomOut (int MouseX, int MouseY) {

  double real = REAL_MIN + (REAL_MAX - REAL_MIN) * static_cast<double>(MouseX) / width;
  double imaginary = IMAGINARY_MIN + (IMAGINARY_MAX - IMAGINARY_MIN) * static_cast<double>(MouseY) / height;

  double realwidth = (REAL_MAX - REAL_MIN) / zoom;
  double imaginaryheight = (IMAGINARY_MAX - IMAGINARY_MIN) / zoom;

  REAL_MAX = real + realwidth / 2.0;
  REAL_MIN = real - realwidth / 2.0;
  
  IMAGINARY_MAX = imaginary + imaginaryheight / 2.0;
  IMAGINARY_MIN = imaginary - imaginaryheight / 2.0;
  
}

void Fractal::ResetImage () {

  REAL_MAX = 2.0;
  REAL_MIN = -2.0;
  IMAGINARY_MAX = 2.5;
  IMAGINARY_MIN = -2.5;
}

std::vector<uint32_t>& Fractal::ReturnImage () {

  return this->imagem;
}
