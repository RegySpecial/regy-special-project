#include "../../../../../src/definition/lib/c++/DSA/algorithms/sort.hpp"
#include <stdio.h>

int main()
{
  int array[] = {1, 12, 12, 34, 3, 4, 239, 93, -23, 32};
  unsigned char size = sizeof array / sizeof *array;
  quickSort<int>(array, [](int a, int b)->bool{
    return a % 2;
  }, 0, size - 1);

  for (unsigned char i = 0; i < size; i++)
    printf("%d%c", array[i], i < size - 1 ? ' ' : '\n');

  return 0;
}
