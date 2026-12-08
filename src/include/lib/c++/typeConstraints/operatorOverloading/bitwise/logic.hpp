#ifndef lib_cpp_typeConstraints_operatorOverloading_bitwise_logicHpp
#define lib_cpp_typeConstraints_operatorOverloading_bitwise_logicHpp
template <typename dataType>
concept bitwiseNotOverloading = requires (dataType a)
{
    a.operator~;
};

template <typename dataType>
concept bitwiseAndOverloading = requires (dataType a)
{
    a.operator&;
};

template <typename dataType>
concept bitwiseOrOverloading = requires (dataType a)
{
    a.operator|;
};

template <typename dataType>
concept bitwiseXorOverloading = requires (dataType a)
{
    a.operator^;
};

template <typename dataType>
concept bitwiseLogicOverloading = bitwiseNotOverloading<dataType> || bitwiseAndOverloading<dataType> ||
                                  bitwiseOrOverloading<dataType> || bitwiseXorOverloading<dataType>;
#endif