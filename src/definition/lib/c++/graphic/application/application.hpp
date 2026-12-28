#ifndef applicationHpp
#define applicationHpp

#include "events.hpp"
#include "screen.hpp"

class application
{
  private:
    #if defined __WIN32 || defined __WIN64
    HINSTANCE instanceHandle,
              previousInstanceHandle;
    char *cmdline;
    int cmdshow;
    #else
    int argc;
    char **argv,
         **envp;
    displayConnection *display;
    gameContextStructure gameContextContainer;
    dynamicArray<event> eventQueue;
    dynamicArray<unsigned int> errorQueue;
    screen *screenInformation;
    #endif
  public:
    #if defined __WIN32 || defined __WIN64
    application(HINSTANCE instanceHandle  , HINSTANCE previousInstanceHandle, char *cmdline, int cmdshow);
    #else
    application(int argc, char **argv, char **envp);
    #endif
    ~application();
    #if defined __WIN32 || defined __WIN64
    inline HINSTANCE getInstanceHandle() const
    {
      return this->instanceHandle  ;
    }
    inline HINSTANCE getPreviousInstanceHandle() const
    {
      return this->previousInstanceHandle;
    }
    inline char *getCommandLine() const
    {
      return this->cmdline;
    }
    inline int getCommandShow() const
    {
      return this->cmdshow;
    }
    #else
    inline int getArgumentCount() const
    {
      return this->argc;
    }
    inline char **getArgumentVector() const
    {
      return this->argv;
    }
    inline char **getEnvironmentVariables() const
    {
      return this->envp;
    }
    inline displayConnection *getDisplay()
    {
      return this->display;
    }
    inline dynamicArray<event> getEventQueue() const
    {
      return this->eventQueue;
    }
    inline dynamicArray<unsigned int> errorQueue() const
    {
      return this->errorQueue;
    }
    inline screen getScreenInformation() const
    {
      return *this->screenInformation;
    }
    #endif
    void eventLoop(unsigned int microseconds);
};
#endif