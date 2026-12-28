#ifndef lib_cpp_typeConstraints_pureOperations_incrementOrDecrementHpp
#define lib_cpp_typeConstraints_pureOperations_incrementOrDecrementHpp
template <typename dataType>
concept preincrementable = requires (dataType a)
{
  ++a;
};

template <typename dataType>
concept predecrementable = requires (dataType a)
{
  --a;
};

template <typename dataType>
concept postincrementable = requires (dataType a)
{
  a++;
};

template <typename dataType>
concept postdecrementable = requires (dataType a)
{
  a--;
};

template <typename dataType>
concept incrementableOrDecrementable = preincrementable<dataType> || predecrementable<dataType> ||
                                          postincrementable<dataType> || postdecrementable<dataType>;
#endif