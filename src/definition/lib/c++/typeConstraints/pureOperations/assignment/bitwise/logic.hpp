#ifndef lib_cpp_typeConstraints_pureOperations_assignment_bitwise_logicHpp
#define lib_cpp_typeConstraints_pureOperations_assignment_bitwise_logicHpp
template <typename targetDataType, typename parameterDataType>
concept bitwiseAndableAndAssignable = requires (targetDataType a, parameterDataType b)
{
  a &= b;
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseOrableAndAssignable = requires (targetDataType a, parameterDataType b)
{
  a |= b;
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseXorableAndAssignable = requires (targetDataType a, parameterDataType b)
{
  a ^= b;
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseLogicAndAssignable = bitwiseAndableAndAssignable<targetDataType, parameterDataType> || bitwiseOrableAndAssignable<targetDataType, parameterDataType> || bitwiseXorableAndAssignable<targetDataType, parameterDataType>;
#endif