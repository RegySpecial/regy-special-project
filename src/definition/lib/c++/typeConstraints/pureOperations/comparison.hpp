#ifndef lib_cpp_typeConstraints_pureOperations_comparisonHpp
#define lib_cpp_typeConstraints_pureOperations_comparisonHpp
template <typename targetDataType, typename parameterDataType>
concept equable = requires (targetDataType a, parameterDataType b)
{
  a == b;
};

template <typename targetDataType, typename parameterDataType>
concept inequable = requires (targetDataType a, parameterDataType b)
{
  a != b;
};

template <typename targetDataType, typename parameterDataType>
concept lowerOrEquable = requires (targetDataType a, parameterDataType b)
{
  a <= b;
};

template <typename targetDataType, typename parameterDataType>
concept greaterOrEquable = requires (targetDataType a, parameterDataType b)
{
  a >= b;
};

template <typename targetDataType, typename parameterDataType>
concept lowerable = requires (targetDataType a, parameterDataType b)
{
  a < b;
};

template <typename targetDataType, typename parameterDataType>
concept greaterable = requires (targetDataType a, parameterDataType b)
{
  a > b;
};

template <typename targetDataType, typename parameterDataType>
concept spaceshipable = requires (targetDataType a, parameterDataType b)
{
  a <=> b;
};

template <typename targetDataType, typename parameterDataType>
concept relatable = equable<targetDataType, parameterDataType> || inequable<targetDataType, parameterDataType> ||
                                  lowerable<targetDataType, parameterDataType> || greaterable<targetDataType, parameterDataType> ||
                                  lowerOrEquable<targetDataType, parameterDataType> || greaterOrEquable<targetDataType, parameterDataType> ||
                                  spaceshipable<targetDataType, parameterDataType>;
#endif