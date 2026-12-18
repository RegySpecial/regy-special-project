#ifndef lib_cpp_typeConstraints_operatorOverloading_assignment_bitwise_shiftHpp
#define lib_cpp_typeConstraints_operatorOverloading_assignment_bitwise_shiftHpp
template <typename targetDataType, typename parameterDataType>
concept leftShiftAndAssignmentOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator<<=(b);
};

template <typename targetDataType, typename parameterDataType>
concept rightShiftAndAssignmentOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator>>=(b);
};

template <typename targetDataType, typename parameterDataType>
concept bitShiftAndAssignmentOverloading = leftShiftAndAssignmentOverloading<targetDataType, parameterDataType> || rightShiftAndAssignmentOverloading<targetDataType, parameterDataType>;
#endif