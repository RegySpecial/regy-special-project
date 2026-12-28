#ifndef lib_cpp_typeConstraints_pureOperations_bitwise_shiftHpp
#define lib_cpp_typeConstraints_pureOperations_bitwise_shiftHpp
template <typename targetDataType, typename parameterDataType>
concept leftShiftable = requires (targetDataType a, parameterDataType b)
{
  a << b;
};

template <typename targetDataType, typename parameterDataType>
concept rightShiftable = requires (targetDataType a, parameterDataType b)
{
  a >> b;
};

template <typename targetDataType, typename parameterDataType>
concept bitShiftable = leftShiftable<targetDataType, parameterDataType> || rightShiftable<targetDataType, parameterDataType>;
#endif