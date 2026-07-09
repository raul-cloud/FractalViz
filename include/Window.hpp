#pragma once

#include <SDL3/SDL.h> 
#include <vector>


class Window {

  private:
    
    const int W_win;
    const int H_win;
    bool IsRunning;
    bool InitializeWindow ();
  protected:

    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;

  public:

    Window ();
    Window (int W_win, int H_win);

    ~Window ();


    void DrawBg ();

    bool LoadTexture (std::vector<uint32_t>& img);

    void Draw (std::vector<uint32_t>& img);

    void Zoom ();

    bool GetWindowState () const;

    void SetWindowState (bool NewState);

};
