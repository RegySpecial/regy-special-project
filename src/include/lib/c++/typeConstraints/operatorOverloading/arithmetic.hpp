#ifndef lib_cpp_typeConstraints_operatorOverloading_arithmeticHpp
#define lib_cpp_typeConstraints_operatorOverloading_arithmeticHpp
template <typename dataType>
concept additionOverloading = requires (dataType a)
{
    a.operator+;
};

template <typename dataType>
concept subtractionOverloading = requires (dataType a)
{
    a.operator-;
};

template <typename dataType>
concept multiplicationOverloading = requires (dataType a)
{
    a.operator*;
};

template <typename dataType>
concept divisionOverloading = requires (dataType a)
{
    a.operator/;
};

template <typename dataType>
concept remainderOverloading = requires (dataType a)
{
    a.operator%;
};

template <typename dataType>
concept arithmeticOverloading = additionOverloading<dataType> || subtractionOverloading<dataType> || multiplicationOverloading<dataType> ||
                                divisionOverloading<dataType> || remainderOverloading<dataType>;
#endif