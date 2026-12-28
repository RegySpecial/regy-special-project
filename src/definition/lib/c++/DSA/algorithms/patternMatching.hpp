#ifndef lib_cpp_DSA_algorithms_patternMatchingHpp
#define lib_cpp_DSA_algorithms_patternMatchingHpp
#include "../dataStructures/dynamicSet.hpp"
template
<
  typename dataType,
  typename stringSizeDataType,
  typename patternSizeDataType
>
dynamicSet<unsigned long long> knuthMorrisPratt_patternMatching
(
  dataType *string,
  stringSizeDataType stringSize,
  const dataType *pattern,
  patternSizeDataType patternSize
)
{

}
#endif