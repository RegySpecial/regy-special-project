#ifndef lib_cpp_typeConstraints_operatorOverloading_heapMemoryHpp
#define lib_cpp_typeConstraints_operatorOverloading_heapMemoryHpp
template <typename dataType>
concept heapAllocationOverloading = requires (dataType a)
{
  a.operator new;
};

template <typename dataType>
concept heapArrayAllocationOverloading = requires (dataType a)
{
  a.operator new [];
};

template <typename dataType>
concept heapDeallocationOverloading = requires (dataType a)
{
  a.operator delete;
};

template <typename dataType>
concept heapArrayDeallocationOverloading = requires (dataType a)
{
  a.operator delete [];
};

template <typename dataType>
concept genericHeapAllocationOverloading = heapAllocationOverloading<dataType> ||  heapArrayAllocationOverloading<dataType>;

template <typename dataType>
concept genericHeapDeallocationOverloading = heapDeallocationOverloading<dataType> ||  heapArrayDeallocationOverloading<dataType>;

template <typename dataType>
concept heapMemoryOverloading = genericHeapAllocationOverloading<dataType> ||  genericHeapDeallocationOverloading<dataType>;
#endif