#ifndef lib_cpp_typeConstraints_operatorOverloading_assignment_assignmentHpp
#define lib_cpp_typeConstraints_operatorOverloading_assignment_assignmentHpp
template <typename dataType>
concept assignmentOverloading = requires (dataType a)
{
  a.operator=;
};
#endif