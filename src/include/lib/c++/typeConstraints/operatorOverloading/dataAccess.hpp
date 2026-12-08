#ifndef lib_cpp_typeConstraints_operatorOverloading_dataAccessHpp
#define lib_cpp_typeConstraints_operatorOverloading_dataAccessHpp
template <typename dataType>
concept functionCallOverloading = requires (dataType a)
{
    a.operator();
};

template <typename dataType>
concept arrowOverloading = requires (dataType a)
{
    a.operator->;
};

template <typename dataType>
concept arrowAndDeferenceOverloading = requires (dataType a)
{
    a.operator->*;
};

template <typename dataType>
concept indexOverloading = requires (dataType a)
{
    a.operator[];
};

template <typename dataType>
concept dataAccessOverloading = functionCallOverloading<dataType> || arrowOverloading<dataType> ||
                                arrowAndDeferenceOverloading<dataType> || indexOverloading<dataType>;
#endif