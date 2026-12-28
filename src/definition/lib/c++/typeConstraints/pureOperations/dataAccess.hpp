#ifndef lib_cpp_typeConstraints_pureOperations_dataAccessHpp
#define lib_cpp_typeConstraints_pureOperations_dataAccessHpp
template <typename targetDataType, typename ...parametersDataType>
concept functionCallable = requires (targetDataType a, parametersDataType ...b)
{
  a(b...);
};

template <typename targetDataType, typename parameterDataType>
concept arrowAndDeferenceable = requires (targetDataType a, parameterDataType b)
{
  a->*b;
};

template <typename targetDataType, typename ...parametersDataType>
concept indexable = requires (targetDataType a, parametersDataType ...b)
{
  a[b...];
};

template <typename datatype>
concept addressable = requires (datatype a)
{
  &a;
};

template <typename datatype>
concept deferencable = requires (datatype a)
{
  *a;
};
#endif