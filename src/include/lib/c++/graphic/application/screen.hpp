#ifndef screenHpp 
#define screenHpp

#include "application.hpp"

class screen
{
  public:
    application *app;
    unsigned int width,
                 height;
    int identifier,
        depth;
    dynamicArray<int> availableDepths;
    screen(application *app);
};
#endif