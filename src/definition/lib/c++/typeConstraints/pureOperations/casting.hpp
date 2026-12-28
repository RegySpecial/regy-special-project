#ifndef lib_cpp_typeConstraints_pureOperations_castingHpp
#define lib_cpp_typeConstraints_pureOperations_castingHpp
template <typename targetDataType, typename parameterDataType>
concept castable = requires (targetDataType a)
{
   (parameterDataType) a;
};
#endif