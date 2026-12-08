#ifndef lib_cpp_typeConstraints_operatorOverloading_operatorOverloadingHpp
#define lib_cpp_typeConstraints_operatorOverloading_operatorOverloadingHpp

#include "arithmetic.hpp"
#include "logic.hpp"
#include "bitwise/logic.hpp"
#include "bitwise/shift.hpp"
#include "assignment/arithmetic.hpp"
#include "assignment/bitwise/logic.hpp"
#include "assignment/bitwise/shift.hpp"
#include "assignment/assignment.hpp"
#include "comparison.hpp"
#include "incrementOrDecrement.hpp"
#include "dataAccess.hpp"
#include "casting.hpp"
#include "comma.hpp"
#include "heapMemory.hpp"
#include "coAwait.hpp"

template <typename dataType>
concept operatorOverloading = arithmeticOverloading<dataType> || logicOverloading<dataType> || bitwiseLogicOverloading<dataType> ||
                              bitShiftOverloading<dataType> || dataAccessOverloading<dataType> || castingOverloading<dataType> ||
                              incrementOrDecrementOverloading<dataType> || arithmeticAndAssignmentOverloading<dataType> || bitwiseLogicAndAssignmentOverloading<dataType> ||
                              bitShiftAndAssignmentOverloading<dataType> || assignmentOverloading<dataType> || relationshipOverloading<dataType> ||
                              commaOverloading<dataType> || heapMemoryOverloading<dataType> || coAwaitOverloading<dataType>;

template <typename dataType>
concept noOperatorOverloading = !operatorOverloading<dataType>;

template <typename signedDataType>
concept signedNumber = noOperatorOverloading<signedDataType> && (signedDataType) -1 < 0;

template <typename unsignedDataType>
concept unsignedNumber = noOperatorOverloading<unsignedDataType> && (unsignedDataType) -1 >= 0;
#endif