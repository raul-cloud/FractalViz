
#include "../include/App.hpp"
#include <SDL3/SDL_events.h>
#include <iostream>

App::App() :
win(1920, 1080) {
  
 // mb = std::make_unique<MandelBrot>(1920,1080);
  bs = std::make_unique<BurningShip>(1920,1080);
  InitApp();

}

void App::InitApp () {
 
  win.DrawBg();
  bs->CreateFractal();
  bs->PaintFractal();
  std::cerr << "Mandelbrot criado\n";
  win.LoadTexture(bs->ReturnImage());
  std::cerr << "Textura carregada\n";
}

App::~App () {}

void App::EventRead () {

  while(SDL_PollEvent(&event)) {

    if (event.type == SDL_EVENT_QUIT) { 

      win.SetWindowState(false);
    }

    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {

      if (event.button.button == 1) {

        bs->ZoomIn(event.button.x, event.button.y);
        bs->CreateFractal();
        bs->PaintFractal();
        win.Draw(bs->ReturnImage());


        std::cerr << "Mouse button esq x: " << event.button.x << " "
          << "Mouse button esq y: " << event.button.y << "\n";
      }

      else if (event.button.button == 3) {

        bs->ZoomOut(event.button.x, event.button.y);
        bs->CreateFractal();
        bs->PaintFractal();
        win.Draw(bs->ReturnImage());
        std::cerr << "Mouse button dir x: " << event.button.x << " "
          << "Mouse button dir y: " << event.button.y << "\n";
      }
    }
  }
}

void App::RunApp () {

  while (win.GetWindowState()) {
    EventRead();
  }
} 



