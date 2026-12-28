#include <stdio.h>

int main() {
  char string[] = "al coso del coso succoso",
       pattern[] = "coso";
  unsigned long longestPrefixSuffixTable[4] = {};
  for
  (
    unsigned long position = 1,
                  candidate = 0;
    pattern[position];
  )
  {
    if (pattern[position] == pattern[candidate])
    {
      candidate++;
      longestPrefixSuffixTable[position] = candidate;
      position++;
    }
    else if (candidate)
      candidate = longestPrefixSuffixTable[candidate - 1];
    else
    {
      longestPrefixSuffixTable[position] = 0;
      position++;
    }
  }

  for
  (
    unsigned long thisIndex = 0,
                  sourceIndex = 0;
    string[thisIndex];
  )
  {
    if (string[thisIndex] == pattern[sourceIndex])
    {
      thisIndex++;
      sourceIndex++;
      if (sourceIndex == sizeof pattern / sizeof *pattern - 1)
      {
        printf("find at %lu\n", thisIndex - sourceIndex);
        sourceIndex = longestPrefixSuffixTable[sourceIndex - 1];
      }
    }
    else if (sourceIndex)
      sourceIndex = longestPrefixSuffixTable[sourceIndex - 1];
    else
      thisIndex++;
  }
  return 0;
}
