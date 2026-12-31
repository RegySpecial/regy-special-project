#include "../../../../../src/definition/lib/c++/DSA/dataStructures/dynamicArray.hpp"
#include <stdio.h>

int main()
{
  int S_array[] = {123, 132, 132, 2, 94, 93, 23},
      T_array[] = {2334, 23, 243, 423, 42, 423, 23};
  
  /*
  {123, 132, 132, 2, 94, 93, 23, 2334, 23, 243, 423, 42, 423, 23}
  {123, 132, 2, 94, 93, 23, 2334, 243, 423, 42}
  */
  dynamicArray<int> S = dynamicArray<int>(S_array, sizeof S_array / sizeof *S_array),
                    T = dynamicArray<int>(T_array, sizeof T_array / sizeof *T_array),
                    join = S.join(&T);

  for (unsigned char i = 0; i < join.getSize(); i++)
    printf("%d%c", join.at(i), i < join.getSize() - 1 ? ' ' : '\n');

  return 0;
}