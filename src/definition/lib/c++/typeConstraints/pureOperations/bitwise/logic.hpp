#ifndef lib_cpp_typeConstraints_pureOperations_bitwise_logicHpp
#define lib_cpp_typeConstraints_pureOperations_bitwise_logicHpp
template <typename dataType>
concept bitwiseNegatable = requires (dataType a)
{
  ~a;
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseAndable = requires (targetDataType a, parameterDataType b)
{
  a & b;
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseOrable = requires (targetDataType a, parameterDataType b)
{
  a | b;
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseXorable = requires (targetDataType a, parameterDataType b)
{
  a ^ b;
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseLogic = bitwiseNegatable<targetDataType> || bitwiseAndable<targetDataType, parameterDataType> ||
                                  bitwiseOrable<targetDataType, parameterDataType> || bitwiseXorable<targetDataType, parameterDataType>;
#endif