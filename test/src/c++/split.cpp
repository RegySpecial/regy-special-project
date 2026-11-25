#include "../../../src/include/lib/c++/DSA/dataStructures/dynamicArray.hpp"
#include <stdio.h>

int main()
{
  char string[] = "al coso del coso succoso",
       pattern[] = "coso";
  dynamicArray<char> array(string, sizeof string / sizeof *string - 1),
                     match(pattern, sizeof pattern / sizeof *pattern - 1);
  dynamicArray<unsigned long long> search = array.search(&match);
  dynamicArray<dynamicArray<char>> split = array.split(&match);
  
  for (unsigned char i = 0; i < split.getSize(); i++)
    for (unsigned char j = 0; j < split.at(i).getSize(); j++)
      printf("%d%c", split.at(i).at(j), j < split.at(i).getSize() ? ' ' : '\n');
  
  return 0;
}