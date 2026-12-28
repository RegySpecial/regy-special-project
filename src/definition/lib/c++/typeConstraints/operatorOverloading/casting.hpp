#ifndef lib_cpp_typeConstraints_operatorOverloading_castingHpp
#define lib_cpp_typeConstraints_operatorOverloading_castingHpp
template <typename targetDataType, typename parameterDataType>
concept castingOverloading = requires (targetDataType a)
{
  operator parameterDataType(a);
};
#endif