#ifndef lib_cpp_typeConstraints_pureOperations_assignment_arithmeticHpp
#define lib_cpp_typeConstraints_pureOperations_assignment_arithmeticHpp
template <typename targetDataType, typename parameterDataType>
concept addableAndAssignable = requires (targetDataType a, parameterDataType b)
{
  a += b;
};

template <typename targetDataType, typename parameterDataType>
concept substractableAndAssignable = requires (targetDataType a, parameterDataType b)
{
  a -= b;
};

template <typename targetDataType, typename parameterDataType>
concept multipliableAndAssignable = requires (targetDataType a, parameterDataType b)
{
  a *= b;
};

template <typename targetDataType, typename parameterDataType>
concept divisibleAndAssignable = requires (targetDataType a, parameterDataType b)
{
  a /= b;
};

template <typename targetDataType, typename parameterDataType>
concept remainderableAndAssignable = requires (targetDataType a, parameterDataType b)
{
  a %= b;
};

template <typename targetDataType, typename parameterDataType>
concept arithmeticableAndAssignable = addableAndAssignable<targetDataType, parameterDataType> || substractableAndAssignable<targetDataType, parameterDataType> || multipliableAndAssignable<targetDataType, parameterDataType> ||
                                divisibleAndAssignable<targetDataType, parameterDataType> || remainderableAndAssignable<targetDataType, parameterDataType>;
#endif