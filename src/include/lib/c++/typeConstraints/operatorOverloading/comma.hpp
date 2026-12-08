#ifndef lib_cpp_typeConstraints_operatorOverloading_commaHpp
#define lib_cpp_typeConstraints_operatorOverloading_commaHpp
template <typename dataType>
concept commaOverloading = requires (dataType a)
{
    a.operator,;
};
#endif