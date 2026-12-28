#ifndef lib_cpp_typeConstraints_pureOperations_logicHpp
#define lib_cpp_typeConstraints_pureOperations_logicHpp
template <typename dataType>
concept logicNegatable = requires (dataType a)
{
  !a;
};

template <typename targetDataType, typename parameterDataType>
concept logicAndable = requires (targetDataType a, parameterDataType b)
{
  a && b;
};

template <typename targetDataType, typename parameterDataType>
concept logicOrable = requires (targetDataType a, parameterDataType b)
{
  a || b;
};

template <typename targetDataType, typename parameterDataType>
concept logicable = logicNegatable<targetDataType> || logicAndable<targetDataType, parameterDataType> || logicOrable<targetDataType, parameterDataType>;
#endif