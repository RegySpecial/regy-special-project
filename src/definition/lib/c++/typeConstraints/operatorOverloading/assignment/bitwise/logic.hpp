#ifndef lib_cpp_typeConstraints_operatorOverloading_assignment_bitwise_logicHpp
#define lib_cpp_typeConstraints_operatorOverloading_assignment_bitwise_logicHpp
template <typename targetDataType, typename parameterDataType>
concept bitwiseAndAndAssignmentOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator&=(b);
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseOrAndAssignmentOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator|=(b);
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseXorAndAssignmentOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator^=(b);
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseLogicAndAssignmentOverloading = bitwiseAndAndAssignmentOverloading<targetDataType, parameterDataType> || bitwiseOrAndAssignmentOverloading<targetDataType, parameterDataType> || bitwiseXorAndAssignmentOverloading<targetDataType, parameterDataType>;
#endif