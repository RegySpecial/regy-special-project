#ifndef lib_cpp_graphic_widgets_styles_borderHpp
#define lib_cpp_graphic_widgets_styles_borderHpp
#include "../widget.hpp"
class border
{
  private:
      unsigned int width = 1;
      unsigned long color : 24 = 0xffffff,
                    style;
  public:
    border(unsigned int width, unsigned long color, unsigned long style);
};
#endif