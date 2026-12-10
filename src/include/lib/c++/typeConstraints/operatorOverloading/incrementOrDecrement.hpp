#ifndef lib_cpp_typeConstraints_operatorOverloading_incrementOrDecrementHpp
#define lib_cpp_typeConstraints_operatorOverloading_incrementOrDecrementHpp
template <typename dataType>
concept preincrementOverloading = requires (dataType a)
{
    operator++(a);
};

template <typename dataType>
concept predecrementOverloading = requires (dataType a)
{
    operator--(a);
};

template <typename dataType>
concept postincrementOverloading = requires (dataType a)
{
    a.operator++(0);
};

template <typename dataType>
concept postdecrementOverloading = requires (dataType a)
{
    a.operator--(0);
};

template <typename dataType>
concept incrementOrDecrementOverloading = preincrementOverloading<dataType> || predecrementOverloading<dataType> ||
                                          postincrementOverloading<dataType> || postdecrementOverloading<dataType>;
#endif