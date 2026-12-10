#ifndef lib_cpp_typeConstraints_coAwaitHpp
#define lib_cpp_typeConstraints_coAwaitHpp
template <typename dataType>
concept coAwaitOverloading = requires (dataType a)
{
  operator co_await(a);
};
#endif