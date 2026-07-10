#include "MandelBrot.hpp"
#include "BurningShip.hpp"
#include "Window.hpp"
#include <memory>


class App {

  private:

    Window win;
    std::unique_ptr<Fractal> bs;
    //BurningShip bs;
    SDL_Event event;

    void InitApp ();

  public:

    App ();
    ~App ();

    void RunApp ();
    void EventRead ();



};
