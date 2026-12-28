#ifndef lib_cpp_memory_copyHpp
#define lib_cpp_memory_copyHpp
#include "../typeConstraints/numbers.hpp"
#include "../typeConstraints/operatorOverloading/arithmetic.hpp"
#include "../typeConstraints/operatorOverloading/dataAccess.hpp"
#include "../typeConstraints/operatorOverloading/comparison.hpp"

template <typename sizeDataType = unsigned long long>
requires unsignedNumber<sizeDataType>
void *memoryCopy(void *destination, const void *source, sizeDataType bytes)
{
  unsigned char *destinationChunck = (unsigned char *) destination,
                *sourceChunck = (unsigned char *) source;

  for (sizeDataType i = 0; i < bytes; i++)
    destinationChunck[i] = sourceChunck[i];
  
  return destinationChunck;
}

template <typename sizeDataType = unsigned long long, typename bytesDataType = unsigned long long>
requires
unsignedNumber<sizeDataType> &&
unsignedNumber<bytesDataType>
void *memoryContigousCopy(void *destination, const void *source, sizeDataType size, bytesDataType bytes)
{
  unsigned char *destinationChunck = (unsigned char *) destination,
                *sourceChunck = (unsigned char *) source;

  for (sizeDataType i = 0; i < size * bytes; i++)
    destinationChunck[i] = sourceChunck[i];
  
  return destinationChunck;
}

template <typename pointerDataType, typename sizeDataType = unsigned long long>
requires
unsignedNumber<sizeDataType>
pointerDataType *copy(pointerDataType *destination, const pointerDataType *source, sizeDataType size)
{
  for (sizeDataType i = 0; i < size; i++)
    destination[i] = source[i];
  
  return destination;
}

template <typename pointerDataType, typename sizeDataType = unsigned long long, typename bytesDataType = unsigned long long>
requires
unsignedNumber<sizeDataType> &&
unsignedNumber<bytesDataType>
void *contigousCopy(pointerDataType *destination, const pointerDataType *source, sizeDataType size, bytesDataType bytes)
{
  for (sizeDataType i = 0; i < size * bytes; i++)
    destination[i] = source[i];
  
  return destination;
}
#endif