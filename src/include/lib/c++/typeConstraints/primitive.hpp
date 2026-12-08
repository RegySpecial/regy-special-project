#ifndef lib_cpp_typeConstraints_primitiveHpp
#define lib_cpp_typeConstraints_primitiveHpp
#include "operatorOverloading/operatorOverloading.hpp"

template <typename signedDataType>
concept signedNumber = noOperatorOverloading<signedDataType> && (signedDataType) -1 < 0;

template <typename unsignedDataType>
concept unsignedNumber = noOperatorOverloading<unsignedDataType> && (unsignedDataType) -1 >= 0;
#endif