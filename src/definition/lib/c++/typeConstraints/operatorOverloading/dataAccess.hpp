#ifndef lib_cpp_typeConstraints_operatorOverloading_dataAccessHpp
#define lib_cpp_typeConstraints_operatorOverloading_dataAccessHpp
template <typename targetDataType, typename ...parametersDataType>
concept functionCallOverloading = requires (targetDataType a, parametersDataType ...b)
{
  a.operator()(b...);
};

template <typename dataType>
concept arrowOverloading = requires (dataType a)
{
  a.operator->();
};

template <typename targetDataType, typename parameterDataType>
concept arrowAndDeferenceOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator->*(b);
};

template <typename targetDataType, typename ...parametersDataType>
concept indexOverloading = requires (targetDataType a, parametersDataType ...b)
{
  a.operator[](b...);
};
#endif