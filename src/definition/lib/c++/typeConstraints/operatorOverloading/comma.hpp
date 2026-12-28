#ifndef lib_cpp_typeConstraints_operatorOverloading_commaHpp
#define lib_cpp_typeConstraints_operatorOverloading_commaHpp
template <typename targetDataType, typename parameterDataType>
concept commaOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator,(b);
};
#endif