#ifndef lib_cpp_typeConstraints_operatorOverloading_signHpp
#define lib_cpp_typeConstraints_operatorOverloading_signHpp
template <typename dataType>
concept plusOverloading = requires (dataType a)
{
  operator+(a);
};

template <typename dataType>
concept minusOverloading = requires (dataType a)
{
  operator-(a);
};

template <typename dataType>
concept signOverloading = plusOverloading<dataType> || minusOverloading<dataType>;
#endif