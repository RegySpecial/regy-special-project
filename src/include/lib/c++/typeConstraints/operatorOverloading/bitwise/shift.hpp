#ifndef lib_cpp_typeConstraints_operatorOverloading_bitwise_shiftHpp
#define lib_cpp_typeConstraints_operatorOverloading_bitwise_shiftHpp
template <typename targetDataType, typename parameterDataType>
concept leftShiftOverloading = requires (targetDataType a, parameterDataType b)
{
    a.operator<<(b);
};

template <typename targetDataType, typename parameterDataType>
concept rightShiftOverloading = requires (targetDataType a, parameterDataType b)
{
    a.operator>>(b);
};

template <typename targetDataType, typename parameterDataType>
concept bitShiftOverloading = leftShiftOverloading<targetDataType, parameterDataType> || rightShiftOverloading<targetDataType, parameterDataType>;
#endif