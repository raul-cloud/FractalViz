
#include "../include/App.hpp"
#include <SDL3/SDL_events.h>
#include <iostream>

App::App() :
win(1000, 800), mb(1000,800) {

  InitApp();

}

void App::InitApp () {
 
  win.DrawBg();
  mb.CreateMandelBrot();
  std::cerr << "Mandelbrot criado\n";
  win.LoadTexture(mb.ReturnImage());
  std::cerr << "Textura carregada\n";
}

App::~App () {}

void App::EventRead () {

  while(SDL_PollEvent(&event)) {

    if (event.type == SDL_EVENT_QUIT) { 

      win.SetWindowState(false);
    }
    std::cerr << "Mouse pos x: " << event.motion.x 
    << "\nMouse pos y: " << event.motion.y << "\n";
  }
}

void App::RunApp () {

  while (win.GetWindowState()) {
    EventRead();
  }
} 



