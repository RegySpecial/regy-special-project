#ifndef lib_cpp_typeConstraints_operatorOverloading_bitwise_logicHpp
#define lib_cpp_typeConstraints_operatorOverloading_bitwise_logicHpp
template <typename dataType>
concept bitwiseNotOverloading = requires (dataType a)
{
    operator~(a);
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseAndOverloading = requires (targetDataType a, parameterDataType b)
{
    a.operator&(b);
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseOrOverloading = requires (targetDataType a, parameterDataType b)
{
    a.operator|(b);
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseXorOverloading = requires (targetDataType a, parameterDataType b)
{
    a.operator^(b);
};

template <typename targetDataType, typename parameterDataType>
concept bitwiseLogicOverloading = bitwiseNotOverloading<targetDataType> || bitwiseAndOverloading<targetDataType, parameterDataType> ||
                                  bitwiseOrOverloading<targetDataType, parameterDataType> || bitwiseXorOverloading<targetDataType, parameterDataType>;
#endif