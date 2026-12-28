#ifndef lib_cpp_typeConstraints_operatorOverloading_numbersHpp
#define lib_cpp_typeConstraints_operatorOverloading_numbersHpp

#include "comparison.hpp"

template <typename signedDataType>
concept signedNumber = !lowerOverloading<signedDataType, int> && (signedDataType) -1 < 0;

template <typename unsignedDataType>
concept unsignedNumber = !greaterOrEqualOverloading<unsignedDataType, int> && (unsignedDataType) -1 >= 0;
#endif