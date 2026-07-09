#include "../include/Window.hpp"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <iostream>


Window::Window () :
  W_win(800), H_win(600), IsRunning(true) {

    if(!InitializeWindow())
      std::cerr << "ERROR\n";
  }

Window::Window(int w, int h) :
  W_win(w), H_win(h), IsRunning(true)  {
    if(!InitializeWindow())
      std::cerr << "ERROR\n";
  }

Window::~Window () {

  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

bool Window::InitializeWindow () {

  if (!SDL_Init(SDL_INIT_VIDEO)) {

    SDL_Log("Fatal Error occured while initializing SDL: %s", SDL_GetError());
    return false;
  }

  SDL_CreateWindowAndRenderer("FractalViz",
      W_win, H_win,
      SDL_WINDOW_RESIZABLE, 
      &window, &renderer);

  if (!window || !renderer) {

    SDL_Log("Fatal Error occured in function SDL_CreateWindowAndRenderer: %s", SDL_GetError());
    return false;
  }

  return true;
}

void Window::DrawBg () {

  SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
  SDL_RenderClear(renderer);
  SDL_RenderPresent(renderer);
}

bool Window::LoadTexture (std::vector<uint32_t>& img) {

  texture = SDL_CreateTexture(renderer,
      SDL_PIXELFORMAT_RGBA8888,
      SDL_TEXTUREACCESS_STREAMING,
      W_win, H_win);

  std::cerr << "Textura criada\n";
  
  SDL_UpdateTexture (texture, nullptr, img.data(), W_win * sizeof(uint32_t));

  if (!texture) {
    SDL_Log("Fatal Error in function SDL_UpdateTexture: %s", SDL_GetError());
    return false;
  }
  
  SDL_RenderTexture (renderer, texture, nullptr, nullptr);
  
  SDL_RenderPresent (renderer);

  std::cerr << "Textura sendo apresentada\n";
  return true;
}

void Window::Draw (std::vector<uint32_t>& img) {

  SDL_UpdateTexture (texture, nullptr, img.data(), W_win * sizeof(uint32_t));
  SDL_RenderTexture (renderer, texture, nullptr, nullptr);
  SDL_RenderPresent(renderer);
}

bool Window::GetWindowState () const {

  return this->IsRunning;
}

void Window::SetWindowState (bool NewState) {

  this->IsRunning = NewState;
}
