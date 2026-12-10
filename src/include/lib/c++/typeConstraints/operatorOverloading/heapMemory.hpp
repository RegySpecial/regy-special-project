#ifndef lib_cpp_typeConstraints_operatorOverloading_heapMemoryHpp
#define lib_cpp_typeConstraints_operatorOverloading_heapMemoryHpp
template <typename targetDataType, typename ...parametersDataType>
concept heapAllocationOverloading = requires (targetDataType a, parametersDataType ...b)
{
  a.operator new(b...);
};

template <typename targetDataType, typename ...parametersDataType>
concept heapArrayAllocationOverloading = requires (targetDataType a, parametersDataType ...b)
{
  a.operator new [](b...);
};

template <typename targetDataType, typename ...parametersDataType>
concept heapDeallocationOverloading = requires (targetDataType a, parametersDataType ...b)
{
  a.operator delete(b...);
};

template <typename targetDataType, typename ...parametersDataType>
concept heapArrayDeallocationOverloading = requires (targetDataType a, parametersDataType ...b)
{
  a.operator delete [](b...);
};

template <typename dataType>
concept genericHeapAllocationOverloading = heapAllocationOverloading<dataType> ||  heapArrayAllocationOverloading<dataType>;

template <typename dataType>
concept genericHeapDeallocationOverloading = heapDeallocationOverloading<dataType> ||  heapArrayDeallocationOverloading<dataType>;

template <typename dataType>
concept heapMemoryOverloading = genericHeapAllocationOverloading<dataType> ||  genericHeapDeallocationOverloading<dataType>;
#endif