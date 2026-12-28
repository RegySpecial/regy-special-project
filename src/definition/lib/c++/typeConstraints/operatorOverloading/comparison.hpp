#ifndef lib_cpp_typeConstraints_operatorOverloading_comparisonHpp
#define lib_cpp_typeConstraints_operatorOverloading_comparisonHpp
template <typename targetDataType, typename parameterDataType>
concept equalityOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator==(b);
};

template <typename targetDataType, typename parameterDataType>
concept inequalityOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator!=(b);
};

template <typename targetDataType, typename parameterDataType>
concept lowerOrEqualOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator<=(b);
};

template <typename targetDataType, typename parameterDataType>
concept greaterOrEqualOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator>=(b);
};

template <typename targetDataType, typename parameterDataType>
concept lowerOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator<(b);
};

template <typename targetDataType, typename parameterDataType>
concept greaterOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator>(b);
};

template <typename targetDataType, typename parameterDataType>
concept spaceshipOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator<=>(b);
};

template <typename targetDataType, typename parameterDataType>
concept relationshipOverloading = equalityOverloading<targetDataType, parameterDataType> || inequalityOverloading<targetDataType, parameterDataType> ||
                                  lowerOverloading<targetDataType, parameterDataType> || greaterOverloading<targetDataType, parameterDataType> ||
                                  lowerOrEqualOverloading<targetDataType, parameterDataType> || greaterOrEqualOverloading<targetDataType, parameterDataType> ||
                                  spaceshipOverloading<targetDataType, parameterDataType>;
#endif