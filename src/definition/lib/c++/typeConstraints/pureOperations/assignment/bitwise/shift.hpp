#ifndef lib_cpp_typeConstraints_pureOperations_assignment_bitwise_shiftHpp
#define lib_cpp_typeConstraints_pureOperations_assignment_bitwise_shiftHpp
template <typename targetDataType, typename parameterDataType>
concept leftShiftableAndAssignable = requires (targetDataType a, parameterDataType b)
{
  a <<= b;
};

template <typename targetDataType, typename parameterDataType>
concept rightShiftableAndAssignable = requires (targetDataType a, parameterDataType b)
{
  a >>= b;
};

template <typename targetDataType, typename parameterDataType>
concept bitShiftableAndAssignable = leftShiftableAndAssignable<targetDataType, parameterDataType> || rightShiftableAndAssignable<targetDataType, parameterDataType>;
#endif