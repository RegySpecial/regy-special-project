#ifndef lib_cpp_memory_comparisonHpp
#define lib_cpp_memory_comparisonHpp
template <typename sizeDataType = unsigned long long>
long long memoryComparison(void *destination, const void *source, sizeDataType bytes)
{
  unsigned char *destinationChunck = (unsigned char *) destination,
                *sourceChunck = (unsigned char *) source;

  for (sizeDataType i = 0; i < bytes; i++)
    if (destinationChunck[i] != sourceChunck[i])
      return destinationChunck[i] - sourceChunck[i];
  
  return 0;
}

template <typename sizeDataType = unsigned long long, typename bytesDataType = unsigned long long>
long long memoryContigousComparison(void *destination, const void *source, sizeDataType size, bytesDataType bytes)
{
  unsigned char *destinationChunck = (unsigned char *) destination,
                *sourceChunck = (unsigned char *) source;

  for (sizeDataType i = 0; i < size * bytes; i++)
    if (destinationChunck[i] != sourceChunck[i])
      return destinationChunck[i] - sourceChunck[i];
  
  return 0;
}

template <typename pointerDataType, typename sizeDataType = unsigned long long>
long long comparison(pointerDataType *destination, const pointerDataType *source, sizeDataType size)
{
  for (sizeDataType i = 0; i < size; i++)
    if (destination[i] != source[i])
      return destination[i] - source[i];
  
  return 0;
}

template <typename pointerDataType, typename sizeDataType = unsigned long long, typename bytesDataType = unsigned long long>
long long contigousComparison(pointerDataType *destination, const pointerDataType *source, sizeDataType size, bytesDataType bytes)
{
  for (sizeDataType i = 0; i < size * bytes; i++)
    if (destination[i] != source[i])
      return destination[i] - source[i];
  
  return 0;
}
#endif