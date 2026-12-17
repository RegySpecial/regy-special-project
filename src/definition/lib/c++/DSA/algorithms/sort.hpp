/*
*@description Header file where are defined the functions of the array manipulation library 
*@author Regy Special
*@date (First version [Parrot GNU/Linux]) 2026-11-16 15:24:22.620000000 +0100
*@license GNU General Public License to stop private corporation to not share source code
*/
#ifndef sortHpp
#define sortHpp

#if defined __cplusplus || defined c_plusplus
extern "C" {
#endif
  typedef enum
  : unsigned char
  {
    sortAlgorithm_bubbleSort,
    sortAlgorithm_insertionSort,
    sortAlgorithm_selectionSort,
    sortAlgorithm_shellSort,
    sortAlgorithm_mergeSort,
    sortAlgorithm_quickSort,
    sortAlgorithm_heapSort,
  }
  sortAlgorithm;
#if defined __cplusplus || defined c_plusplus
}
#endif
template <typename itemsDataType>
void bubbleSort(itemsDataType *items, bool (*comparisonFunction)(itemsDataType, itemsDataType), unsigned long long endIndex)
{
  for (unsigned long long index = 0; index < endIndex - 1; index++)
    for (unsigned long long subindex = index + 1; subindex < endIndex; subindex++)
      if (comparisonFunction(items[index], items[subindex]))
      {
        itemsDataType tmp = items[index];
        items[index] = items[subindex];
        items[subindex] = tmp;
      }
}

template <typename itemsDataType>
void selectionSort(itemsDataType *items, bool (*comparisonFunction)(itemsDataType, itemsDataType), unsigned long long endIndex)
{
  for (unsigned long long index = 0; index < endIndex - 1; index++)
  {
    unsigned long long minOrMax = index + 1;
    for (; minOrMax < endIndex; minOrMax++)
      if (comparisonFunction(items[index], items[minOrMax]))
        minOrMax = index;
    itemsDataType tmp = items[index];
    items[index] = items[minOrMax];
    items[minOrMax] = tmp;
  }
}

template <typename itemsDataType>
void quickSort(itemsDataType *items, bool (*comparisonFunction)(itemsDataType, itemsDataType), unsigned long long startIndex, unsigned long long endIndex)
{ 
  if (startIndex < endIndex)
  {
    unsigned long long i = startIndex - 1;
    itemsDataType tmp;
    for (unsigned long long j = startIndex; j < endIndex; j++)
      if (comparisonFunction(items[j], items[endIndex]))
      {
        i++;
        tmp = items[i];
        items[i] = items[j];
        items[j] = tmp;
      }
    i++;
    tmp = items[i];
    items[i] = items[endIndex];
    items[endIndex] = tmp;
    quickSort(items, comparisonFunction, startIndex, i - 1);
    quickSort(items, comparisonFunction, i + 1, endIndex);
  }
}

template <typename itemsDataType>
void shellSort(itemsDataType *items, bool (*comparisonFunction)(itemsDataType, itemsDataType), unsigned long long endIndex)
{
  for (unsigned long long gap = endIndex / 2; gap > 0; gap /= 2)
    for (unsigned long long index = gap; index < endIndex; index++)
      for (unsigned long long subindex = index - gap; subindex >= 0 && comparisonFunction(items[subindex], items[subindex + gap]); subindex -= gap)
      {
        itemsDataType tmp = items[subindex];
        items[subindex] = items[subindex + gap];
        items[subindex + gap] = tmp;
      }
}

template <typename itemsDataType>
void mergeSort(itemsDataType items[], bool (*comparisonFunction)(itemsDataType, itemsDataType), unsigned long long endIndex)
{
  const unsigned long long leftSize = endIndex / 2,
                           rightSize = endIndex - leftSize;
  
  itemsDataType left[leftSize],
                right[rightSize];
  
  for (unsigned long long i = 0; i < leftSize; i++)
    left[i] = items[i];
  
  for (unsigned long long i = leftSize; i < endIndex; i++)
    right[i - leftSize] = items[i];
  
  if (endIndex > 1)
  {
    mergeSort(left, comparisonFunction, leftSize);
    mergeSort(right, comparisonFunction, rightSize);

    unsigned long long leftIndex = 0,
                       rightIndex = 0,
                       arrayIndex = 0;
    
    while (leftIndex < leftSize && rightIndex < rightSize)
      items[arrayIndex++] = comparisonFunction(left[leftIndex], right[rightIndex]) ? left[leftIndex++] : right[rightIndex++];

    while (leftIndex < leftSize)
      items[arrayIndex++] = left[leftIndex++];

    while (rightIndex < rightSize)
      items[arrayIndex++] = right[rightIndex++];
  }
}
#endif