#include "../../../../../src/definition/lib/c++/bitOperations.hpp"
#include <stdio.h>
#include <string.h>

class leftShift_undefinedBehavior
{
  public:
    unsigned char input;
    leftShift_undefinedBehavior(unsigned char input)
    {
      this->input = input;
    }
    void operator<<(unsigned char input)
    {
      for (;;printf("You failed with %u, AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAH!", input));
    }
};

int main()
{
  puts("\e[38;2;0;255;0mProgramma di test per le operazioni per i bit\e[0m");

  for (bool loop = 1; loop;)
  {
    int bitOperationScan;
    do
    {
      char bitOperationOrExit[25];
      printf("Inserire il tipo di operazione per i bit o esci scrivendo \"exit\":");
      bitOperationScan = scanf("%s", bitOperationOrExit);

      if (!strcmp(bitOperationOrExit, "exit"))
        loop = 0;
      else if (!strcmp(bitOperationOrExit, "setBit"))
      {
        int numberDataType;
        do
        {
          char dataType[sizeof "unsigned long long"];
          printf("Inserire il tipo di dato del bersaglio:");
          numberDataType = scanf("%s", dataType);
          if (!(strcmp(dataType, "char") && strcmp(dataType, "unsigned char")))
          {

          }
        }
        while (numberDataType != 1);
      }
      else if (!strcmp(bitOperationOrExit, "clearBit"))
        puts("you digited \"clearBit\" #2");
      else
        printf("\"%s\" è un operazione invalida!\n", bitOperationOrExit);
    }
    while (bitOperationScan != 1);
  }

  puts("\e[38;2;255;0;0mUscita dal programma di test per le operazioni per i bit\e[0m");
  return 0;
}