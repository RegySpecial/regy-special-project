#ifndef lib_cpp_typeConstraints_operatorOverloading_incrementOrDecrementHpp
#define lib_cpp_typeConstraints_operatorOverloading_incrementOrDecrementHpp
template <typename dataType>
concept incrementOverloading = requires (dataType a)
{
    a.operator++;
};

template <typename dataType>
concept decrementOverloading = requires (dataType a)
{
    a.operator--;
};

template <typename dataType>
concept incrementOrDecrementOverloading = incrementOverloading<dataType> || decrementOverloading<dataType>;
#endif