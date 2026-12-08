#ifndef lib_cpp_typeConstraints_operatorOverloading_bitwise_shiftHpp
#define lib_cpp_typeConstraints_operatorOverloading_bitwise_shiftHpp
template <typename dataType>
concept leftShiftOverloading = requires (dataType a)
{
    a.operator<<;
};

template <typename dataType>
concept rightShiftOverloading = requires (dataType a)
{
    a.operator>>;
};

template <typename dataType>
concept bitShiftOverloading = leftShiftOverloading<dataType> || rightShiftOverloading<dataType>;
#endif