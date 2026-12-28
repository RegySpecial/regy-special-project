#ifndef lib_cpp_typeConstraints_pureOperations_commaHpp
#define lib_cpp_typeConstraints_pureOperations_commaHpp
template <typename targetDataType, typename parameterDataType>
concept commaable = requires (targetDataType a, parameterDataType b)
{
  a,b;
};
#endif