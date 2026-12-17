/*
*@description Main entry point of the videogame
*@author Regy Special
*@date (First version [Linux]) 2026 July 19th Sunday, 15:46:00
*@license GNU General Public License to stop private corporation to not share source code
*/
#include "../../definition/main/c++/dialog.hpp"

dialog::dialog(mainWindow *root, unsigned char type)
{
  const char
    *titles[] = {
      "layoutMode",
      "Play",
      "Exit",
      "Options",
      "More information"
    };
  
  unsigned long
    dialogColors[] = {
      255,
      255<<8,
      255<<16,
      0xffff,
      0xffffff
    };

  this->root = root;
  this->type = type;

  this->x = 20;
  this->y = 20;
  this->width = this->root->width - 40;
  this->height = this->root->height - 40;

  this->title = titles[this->type];
  this->text.color = dialogColors[this->type];

  this->graphicMask = GCForeground;

  XSizeHints dimensionConfiguration = {
    .x = this->x,
    .y = this->y,
    .max_width = this->width,
    .max_height = this->height
  };

  XSetWindowAttributes dialogAttributes = {
    .background_pixel = this->background.color,
    .border_pixel = this->border.color,
    .event_mask = this->eventMask
  };

  this->identifier = XCreateWindow
  (
    this->root->display,
    this->root->identifier,
    this->x,
    this->y,
    this->width,
    this->height,
    this->border.width,
    this->root->screen->root_depth,
    InputOutput,
    this->root->screen->root_visual,
    this->attributeMask,
    &dialogAttributes
  );

  XSetStandardProperties
  (
    this->root->display,
    this->identifier,
    this->title,
    NULL,
    0,
    this->root->argv,
    this->root->argc,
    &dimensionConfiguration
  );

  XMapRaised(this->root->display,this->identifier);

  XGCValues gcValues = {
    .foreground = this->text.color
  };

  this->graphicId = XCreateGC(this->root->display,this->identifier,this->graphicMask,&gcValues);

  XMapRaised(this->root->display,this->identifier);
  XMapSubwindows(this->root->display,this->identifier);

  this->onClientMessage = [](XClientMessageEvent *event, void *extraArgs)
{
    dialog *self = (dialog*) extraArgs;
    if((Atom)event->data.l == XInternAtom(self->root->display, "WM_DELETE_WINDOW", 0))
      XUnmapWindow(self->root->display, self->identifier);
  };

  this->onExpose = [](XExposeEvent *event, void *extraArgs)
{
    dialog *self = (dialog*) extraArgs;
    const char
      *modeInformation[4][3]={
        {
          "1.I pulsanti di suggerimento e per saltare i rompicapi si ricaricano più velocemente (30 secondi)",
          "2.I rompicapi non richiedono competenze particolari",
          "3.Le azioni disponibili sono presenti all'interno della mappa"
        },
        {
          "1.I pulsanti di suggerimento e per saltare i rompicapi si ricaricano più lentamente (2 minuti)",
          "2.I rompicapi richiedono competenze leggermente più avanzate",
          "3.Le azioni disponibili sono presenti all'interno della mappa"
        },
        {
          "1.I pulsanti di suggerimento e per saltare i rompicapi si ricaricano ancora più lentamente (5 minuti)",
          "2.I rompicapi richiedono competenze più avanzate (livello scuola superiore)",
          "3.Nessuna azione disponibili all'interno della mappa"
        },
        {
          "1.Nessun suggerimento o possibilità di saltare un rompicapo",
          "2.I rompicapi richiedono competenze specifiche (livello scuola superiore/università)",
          "3.Nessuna azione disponibili all'interno della mappa"
        }
      },
      *moreInformationTextes[3] = {cpu, os, byteOrder},
      *optionsTextes[3] = {"Volume:", "Musica:", "Suoni:"};
    switch(self->type)
{
      case dialogType_layoutMode:
        XDrawString
        (
          self->root->display,
          self->identifier,
          self->graphicId,
          20,
          20,
          "Dialogo aperto, scegliere la modalità",
          sizeof "Dialogo aperto, scegliere la modalità"-1
        );
        break;
      case dialogType_play:
        for (unsigned char gameModeInformationPoint = 0; gameModeInformationPoint < 3; gameModeInformationPoint++)
          XDrawString
          (
            self->root->display,
            self->identifier,
            self->graphicId,
            20,
            self->root->height/10+40+20*gameModeInformationPoint,
            modeInformation[0][gameModeInformationPoint],
            strlen(modeInformation[0][gameModeInformationPoint])
          );
        break;
      case dialogType_exit:
        XDrawString
        (
          self->root->display,
          self->identifier,
          self->graphicId,
          20,
          20,
          "Sei sicuro di voler uscire?",
          sizeof "Sei sicuro di voler uscire?"-1
        );
        break;
      case dialogType_options:
        for (unsigned char optionIndex = 0; optionIndex < 3; optionIndex++)
          XDrawString
          (
            self->root->display,
            self->identifier,
            self->graphicId,
            20,
            20+20*(optionIndex+1),
            optionsTextes[optionIndex],
            strlen(optionsTextes[optionIndex])
          );
        break;
      case dialogType_moreInformation:
        XDrawString
        (
          self->root->display,
          self->identifier,
          self->graphicId,
          20,
          20,
          "Hardware Information:",
          sizeof "Hardware Information:"-1
        );
        for (unsigned char moreInformationIndex=0;moreInformationIndex<3;moreInformationIndex++)
          XDrawString
          (
            self->root->display,
            self->identifier,
            self->graphicId,
            40,
            20+20*(moreInformationIndex+1),
            moreInformationTextes[moreInformationIndex],
            strlen(moreInformationTextes[moreInformationIndex])
          );
        XDrawString
        (
          self->root->display,
          self->identifier,
          self->graphicId,
          20,
          20+20*(3+1),
          "Software Information:",
          sizeof "Software Information:"-1
        );
        XDrawString
        (
          self->root->display,
          self->identifier,
          self->graphicId,
          40,
          20 + 20 * (4 + 1),
          compiler,
          sizeof compiler-1
        );
        break;
    }
  };

  this->root->subWindows.push(this->identifier);
}

dialog::~dialog()
{
  this->root->subWindows.remove(this->identifier);
  XFreeGC(this->root->display, this->graphicId);
  XDestroySubwindows(this->root->display, this->identifier);
}

int dialog::show(unsigned int microseconds)
{
#if defined __WIN32 || defined __WIN64
  Sleep(microseconds);
  return ShowWinodw(this->identifier, SW_NORMAL);
#else
  usleep(microseconds);
  return XMapRaised(this->root->display, this->identifier);
#endif
}

int dialog::hide(unsigned int microseconds)
{
#if defined __WIN32 || defined __WIN64
  Sleep(microseconds);
  return ShowWinodw(this->identifier, SW_HIDE);
#else
  usleep(microseconds);
  return XUnmapWindow(this->root->display, this->identifier);
#endif
}