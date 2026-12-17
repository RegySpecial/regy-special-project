#include "../../../../definition/lib/c++/graphic/application/screen.hpp"

screen::screen()
{
  displayConnection *display = 
  #ifdef WaylandEnabled
  wl_display_connect
  #else
  XOpenDisplay
  #endif
  (0);

  if (!display)
  {
    puts("Failed to process display connection!");
    return;
  }

  Screen *screenDataStructure = XDefaultScreenOfDisplay(display);

  if (!screenDataStructure)
  {
    puts("Failed to process screen!");
    #ifdef WaylandEnabled
    wl_display_disconnect
    #else
    XCloseDisplay
    #endif
    (display);
    return;
  }

  this->width = screenDataStructure->width;
  this->height = screenDataStructure->height;
  this->identifier = XDefaultScreen(display);
  this->depth = XDefaultDepthOfScreen(screenDataStructure);
  for (unsigned long long i = 0; i < screenDataStructure->ndepths; i++)
    this->availableDepths.push(screenDataStructure->depths[i].depth);
  
  #ifdef WaylandEnabled
  wl_display_disconnect
  #else
  XCloseDisplay
  #endif
  (display);
}