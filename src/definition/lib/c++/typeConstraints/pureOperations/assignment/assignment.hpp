#ifndef lib_cpp_typeConstraints_pureOperations_assignment_assignmentHpp
#define lib_cpp_typeConstraints_pureOperations_assignment_assignmentHpp
template <typename targetDataType, typename parameterDataType>
concept Assignable = requires (targetDataType a, parameterDataType b)
{
  a = b;
};
#endif