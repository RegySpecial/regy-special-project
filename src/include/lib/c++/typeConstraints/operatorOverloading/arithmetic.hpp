#ifndef lib_cpp_typeConstraints_operatorOverloading_arithmeticHpp
#define lib_cpp_typeConstraints_operatorOverloading_arithmeticHpp
#include <concepts>
template <typename targetDataType, typename parameterDataType>
concept additionOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator+(b);
};

template <typename targetDataType, typename parameterDataType>
concept subtractionOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator-(b);
};

template <typename targetDataType, typename parameterDataType>
concept multiplicationOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator*(b);
};

template <typename targetDataType, typename parameterDataType>
concept divisionOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator/(b);
};

template <typename targetDataType, typename parameterDataType>
concept remainderOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator%(b);
};

template <typename targetDataType, typename parameterDataType>
concept arithmeticOverloading = additionOverloading<targetDataType, parameterDataType> || subtractionOverloading<targetDataType, parameterDataType> || multiplicationOverloading<targetDataType, parameterDataType> ||
                                divisionOverloading<targetDataType, parameterDataType> || remainderOverloading<targetDataType, parameterDataType>;
#endif