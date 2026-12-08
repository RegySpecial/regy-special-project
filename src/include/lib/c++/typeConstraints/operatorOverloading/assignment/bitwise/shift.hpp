#ifndef lib_cpp_typeConstraints_operatorOverloading_assignment_bitwise_shiftHpp
#define lib_cpp_typeConstraints_operatorOverloading_assignment_bitwise_shiftHpp
template <typename dataType>
concept leftShiftAndAssignmentOverloading = requires (dataType a)
{
  a.operator<<=;
};

template <typename dataType>
concept rightShiftAndAssignmentOverloading = requires (dataType a)
{
  a.operator>>=;
};

template <typename dataType>
concept bitShiftAndAssignmentOverloading = leftShiftAndAssignmentOverloading<dataType> || rightShiftAndAssignmentOverloading<dataType>;
#endif