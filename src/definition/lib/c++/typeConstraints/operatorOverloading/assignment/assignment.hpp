#ifndef lib_cpp_typeConstraints_operatorOverloading_assignment_assignmentHpp
#define lib_cpp_typeConstraints_operatorOverloading_assignment_assignmentHpp
template <typename targetDataType, typename parameterDataType>
concept assignmentOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator=(b);
};
#endif