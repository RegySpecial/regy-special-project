#ifndef lib_cpp_typeConstraints_operatorOverloading_logicHpp
#define lib_cpp_typeConstraints_operatorOverloading_logicHpp
template <typename dataType>
concept logicNotOverloading = requires (dataType a)
{
  operator!(a);
};

template <typename targetDataType, typename parameterDataType>
concept logicAndOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator&&(b);
};

template <typename targetDataType, typename parameterDataType>
concept logicOrOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator||(b);
};

template <typename targetDataType, typename parameterDataType>
concept logicOverloading = logicNotOverloading<targetDataType> || logicAndOverloading<targetDataType, parameterDataType> || logicOrOverloading<targetDataType, parameterDataType>;
#endif