#ifndef lib_cpp_typeConstraints_operatorOverloading_logicHpp
#define lib_cpp_typeConstraints_operatorOverloading_logicHpp
template <typename dataType>
concept logicNotOverloading = requires (dataType a)
{
    a.operator!;
};

template <typename dataType>
concept logicAndOverloading = requires (dataType a)
{
    a.operator&&;
};

template <typename dataType>
concept logicOrOverloading = requires (dataType a)
{
    a.operator||;
};

template <typename dataType>
concept logicOverloading = logicNotOverloading<dataType> || logicAndOverloading<dataType> || logicOrOverloading<dataType>;
#endif