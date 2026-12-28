/*
*@description C++ source code for the main window of the videogame
*@author Regy Special
*@date (First version [Linux/Parrot OS]) 2026 July 6th Monday 15:50:56
*@license GNU General Public License to stop private corporation to not share source code
*/
#include "../../../../definition/lib/c++/graphic/widgets/window.hpp"
window::window(application *app, const char *title)
{
  this->app = app;

  this->title = title;

  this->x = 0;
  this->y = 0;
  this->width = 
  #if defined __WIN32 || defined __WIN64
  GetSystemMetrics(SM_CXSCREEN)
  #else
  this->app->getScreenInformation().getWidth()
  #endif
  ;
  this->height = 
  #if defined __WIN32 || defined __WIN64
  GetSystemMetrics(SM_CYSCREEN)
  #else
  this->app->getScreenInformation().getHeight()
  #endif
  ;

  this->background.color = 0;
  this->border.color = 0xffffff;
  #if defined __WIN32 || defined __WIN64
  WNDCLASSA windowClass = {
    .style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC,
    .lpfnWndProc = WindowProc,
    .hInstance = this->instanceHandle  ,
    .hIcon = (HICON) LoadImageA
    (
      windowClass.hInstance,
      "F:/Regy Special/Regy Special Project/blob/images/RegySpecial.ico",
      IMAGE_ICON,
      0,
      0,
      LR_LOADFROMFILE
    ),
    .hCursor = LoadCursor(windowClass.hInstance,IDC_ARROW),
    .hbrBackground = 0,
    .lpszMenuName = this->title,
    .lpszClassName = this->title
  };

  assert(RegisterClassA(&windowClass));

  this->identifier = CreateWindowA
  (
    windowClass.lpszClassName,//window class name
    this->title,//window title
    WS_POPUP | WS_VISIBLE,//window style
    this->x,//window x
    this->y,//window y
    this->width,//window width
    this->height,//window height
    NULL,//window parent
    (HMENU)MainWindow_MainWindow,//window menu
    windowClass.hInstance,//window instance
    NULL//window extra info(lparam)
  );

  HANDLE_WM_PAINT(MainWindow,0,0,PaintTheIntro);
  #else
  this->eventMask = ExposureMask | ResizeRedirectMask;
  this->attributeMask = CWBorderWidth | CWBackPixel | CWBorderPixel | CWEventMask;
  
  XSetWindowAttributes mainWindowAttributes = {
    .background_pixel = this->background.color,
    .border_pixel = this->border.color,
    .event_mask = this->eventMask
  };

  XSizeHints
    mainWindowBounds = {
      .x = this->x,
      .y = this->y,
      .max_width = this->width,
      .max_height = this->height
    };
  
  this->identifier = XCreateWindow
  (
    this->app->getDisplay(),
    XDefaultRootWindow(this->app->getDisplay()),
    this->x,
    this->y,
    this->width,
    this->height,
    this->border.width,
    this->app->getScreenInformation().getDepth(),
    InputOutput,
    XDefaultVisual(this->app->getDisplay(), this->app->getScreenInformation().getIdentifier()),
    this->attributeMask,
    &mainWindowAttributes
  );

  XSetStandardProperties
  (
    this->app->getDisplay(),
    this->identifier,
    this->title,
    NULL,
    0,
    this->app->getArgumentVector(),
    this->app->getArgumentCount(),
    &mainWindowBounds
  );
  #endif
}

window::~window()
{
#if defined __WIN32 || defined __WIN64
  assert(UnregisterClassA(&windowClass));
  assert(DestroyWindow(this->identifier));
#else
  assert(XDestroySubwindows(this->app->getDisplay(), this->identifier));
  assert(XDestroyWindow(this->app->getDisplay(), this->identifier));
#endif
}

bool window::show(unsigned int microseconds)
{
#if defined __WIN32 || defined __WIN64
  Sleep(microseconds);
  return ShowWinodw(this->identifier, SW_NORMAL);
#else
  return usleep(microseconds) != -1 && XMapRaised(this->app->getDisplay(), this->identifier);
#endif
}

bool window::hide(unsigned int microseconds)
{
#if defined __WIN32 || defined __WIN64
  Sleep(microseconds);
  return ShowWinodw(this->identifier, SW_HIDE);
#else
  return usleep(microseconds) != -1 && XUnmapWindow(this->app->getDisplay(), this->identifier);
#endif
}

bool window::addEventListener(eventState eventId, void (*listener)(event *eventClass, widget *target, void *extraArguments))
{
  if (0 > eventId || eventId > eventState_max)
  {
    errorMessage("Invalid event identifier\n");
    return 0;
  }

  event eventClass(this, eventId);
  eventClass.listener = listener;

  this->eventMask = setBit<long>(this->eventMask, eventId);
  XSelectInput(this->app->getDisplay(), this->identifier, this->eventMask);
  this->app->getEventQueue().push(eventClass);
  return 1;
}

bool window::removeEventListener(eventState eventId)
{
  if (0 > eventId || eventId > eventState_focus_out)
  {
    errorMessage("Invalid event identifier\n");
    return 0;
  }

  this->eventMask = clearBit<long>(this->eventMask, eventId);
  XSelectInput(this->app->getDisplay(), this->identifier, this->eventMask);
  this->app->getEventQueue().pop();
  return 1;
}