#include "../../../../include/lib/c++/graphic/application/screen.hpp"

screen::screen(application *app)
{
  this->app = app;
	Screen *screenDataStructure = XDefaultScreenOfDisplay(this->app->getDisplay());
  this->width = screenDataStructure->width;
  this->height = screenDataStructure->height;
  this->identifier = XDefaultScreen(this->app->getDisplay());
  this->depth = XDefaultDepthOfScreen(screenDataStructure);
  for (unsigned long long i = 0; i < screenDataStructure->ndepths; i++)
	  this->availableDepths.push(screenDataStructure->depths[i].depth);
}