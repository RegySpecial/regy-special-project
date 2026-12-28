#include "../../../../../src/definition/lib/c++/DSA/dataStructures/dynamicArray.hpp"
#include <stdio.h>

int main()
{
  char string[] = "al coso del coso succoso",
       pattern[] = "coso";
  dynamicArray<char> array(string, sizeof string / sizeof *string - 1),
                     match(pattern, sizeof pattern / sizeof *pattern - 1);
  dynamicArray<unsigned long long> search = array.search(&match);
  dynamicArray<dynamicArray<char>> split = array.split(&match);
  
  printf("%llu %llu\n", split.getSize(), split.at(0).getSize());
  
  return 0;
}
