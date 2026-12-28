#ifndef lib_cpp_graphic_widgets_styles_fontHpp
#define lib_cpp_graphic_widgets_styles_fontHpp
#include "../widget.hpp"
class font
{
  private:
    Font identifier = 0;
    char *foundry,
         *family;
    unsigned int size,
           weight,
           slant,
           style;
  public:
    font(char *family, unsigned int size, unsigned int weight);
    inline Font getIdentifier() const
    {
      return this->identifier;
    }
    inline char *getFoundry() const
    {
      return this->foundry;
    }
    inline char *getFamily() const
    {
      return this->family;
    }
    inline unsigned int getSize() const
    {
      return this->size;
    }
      inline unsigned int getWeight() const
    {
      return this->weight;
    }
    inline unsigned int getSlant() const
    {
      return this->slant;
    }
    inline unsigned int getStyle() const
    {
      return this->style;
    }
    bool setSize(unsigned int size);
    bool setWeight(unsigned int weight);
    bool setSlant(unsigned int slant);
    bool setStyle(unsigned int style);
};
#endif