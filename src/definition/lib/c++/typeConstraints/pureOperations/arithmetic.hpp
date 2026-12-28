#ifndef lib_cpp_typeConstraints_pureOperations_arithmeticHpp
#define lib_cpp_typeConstraints_pureOperations_arithmeticHpp
template <typename targetDataType, typename parameterDataType>
concept addable = requires (targetDataType a, parameterDataType b)
{
  a + b;
};

template <typename targetDataType, typename parameterDataType>
concept substractable = requires (targetDataType a, parameterDataType b)
{
  a - b;
};

template <typename targetDataType, typename parameterDataType>
concept multipliable = requires (targetDataType a, parameterDataType b)
{
  a * b;
};

template <typename targetDataType, typename parameterDataType>
concept divisible = requires (targetDataType a, parameterDataType b)
{
  a / b;
};

template <typename targetDataType, typename parameterDataType>
concept remainderable = requires (targetDataType a, parameterDataType b)
{
  a % b;
};

template <typename targetDataType, typename parameterDataType>
concept arithmetic = addable<targetDataType, parameterDataType> || substractable<targetDataType, parameterDataType> || multipliable<targetDataType, parameterDataType> ||
                                divisible<targetDataType, parameterDataType> || remainderable<targetDataType, parameterDataType>;
#endif