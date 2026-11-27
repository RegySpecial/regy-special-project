#ifndef screenHpp 
#define screenHpp

#include "../core.hpp"

class screen
{
  private:
    unsigned int width,
                 height;
    int identifier,
        depth;
    dynamicArray<int> availableDepths;
  public:
    screen();
    inline unsigned int getWidth() const
    {
      return this->width;
    }
    inline unsigned int getHeight() const
    {
      return this->height;
    }
    inline int getIdentifier() const
    {
      return this->identifier;
    }
    inline int getDepth() const
    {
      return this->depth;
    }
    inline dynamicArray<int> getAvailableDepths()
    {
      return this->availableDepths;
    }
};
#endif