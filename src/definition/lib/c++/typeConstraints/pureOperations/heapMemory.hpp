#ifndef lib_cpp_typeConstraints_pureOperations_heapMemoryHpp
#define lib_cpp_typeConstraints_pureOperations_heapMemoryHpp
template <typename targetDataType, typename ...parametersDataType>
concept heapAllocationable = requires (targetDataType a, parametersDataType ...b)
{
  a  new(b...);
};

template <typename targetDataType, typename ...parametersDataType>
concept heapArrayAllocationable = requires (targetDataType a, parametersDataType ...b)
{
  a  new [](b...);
};

template <typename targetDataType, typename ...parametersDataType>
concept heapDeallocationable = requires (targetDataType a, parametersDataType ...b)
{
  a  delete(b...);
};

template <typename targetDataType, typename ...parametersDataType>
concept heapArrayDeallocationable = requires (targetDataType a, parametersDataType ...b)
{
  a  delete [](b...);
};

template <typename dataType>
concept genericHeapAllocationable = heapAllocationable<dataType> ||  heapArrayAllocationable<dataType>;

template <typename dataType>
concept genericHeapDeallocationable = heapDeallocationable<dataType> ||  heapArrayDeallocationable<dataType>;

template <typename dataType>
concept heapMemoryable = genericHeapAllocationable<dataType> ||  genericHeapDeallocationable<dataType>;
#endif