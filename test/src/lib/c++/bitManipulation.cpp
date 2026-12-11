#include "../../../../src/include/lib/c++/bitOperations.hpp"
#include <stdio.h>
#include <string.h>

int main()
{
  puts("\e[38;2;0;255;0mProgramma di test per le operazioni per i bit\e[0m");
  for (;;)
  {
    int bitOperationScan;
    do
    {
      char bitOperationOrExit[25];
      printf("Inserire il tipo di operazione per i bit o esci scrivendo \"exit\":");
      bitOperationScan = scanf("%s", bitOperationOrExit);
      if (!strcmp(bitOperationOrExit, "exit"))
        return 0;
      else if (strcmp(bitOperationOrExit, "setBit") || strcmp(bitOperationOrExit, "clearBit"))
        printf("\"%s\" è un operazione invalida!\n", bitOperationOrExit);
    }
    while (bitOperationScan != 1);
  }
}
