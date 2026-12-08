#ifndef lib_cpp_typeConstraints_operatorOverloading_castingHpp
#define lib_cpp_typeConstraints_operatorOverloading_castingHpp
template <typename dataType>
concept castingOverloading = requires (dataType a)
{
  a.operator dataType;
};
#endif