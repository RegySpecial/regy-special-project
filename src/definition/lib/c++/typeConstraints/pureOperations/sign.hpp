#ifndef lib_cpp_typeConstraints_pureOperations_signHpp
#define lib_cpp_typeConstraints_pureOperations_signHpp
template <typename dataType>
concept plusable = requires (dataType a)
{
  +a;
};

template <typename dataType>
concept minusable = requires (dataType a)
{
  -a;
};

template <typename dataType>
concept signable = plusable<dataType> || minusable<dataType>;
#endif