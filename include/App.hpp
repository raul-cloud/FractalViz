#include "MandelBrot.hpp"
#include "BurningShip.hpp"
#include "Window.hpp"


class App {

  private:

    Window win;
    //MandelBrot mb;
    BurningShip bs;
    SDL_Event event;

    void InitApp ();

  public:

    App ();
    ~App ();

    void RunApp ();
    void EventRead ();



};
