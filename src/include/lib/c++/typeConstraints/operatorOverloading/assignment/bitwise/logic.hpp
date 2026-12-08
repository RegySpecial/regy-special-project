#ifndef lib_cpp_typeConstraints_operatorOverloading_assignment_bitwise_logicHpp
#define lib_cpp_typeConstraints_operatorOverloading_assignment_bitwise_logicHpp
template <typename dataType>
concept bitwiseAndAndAssignmentOverloading = requires (dataType a)
{
  a.operator&=;
};

template <typename dataType>
concept bitwiseOrAndAssignmentOverloading = requires (dataType a)
{
  a.operator|=;
};

template <typename dataType>
concept bitwiseXorAndAssignmentOverloading = requires (dataType a)
{
  a.operator^=;
};

template <typename dataType>
concept bitwiseLogicAndAssignmentOverloading = bitwiseAndAndAssignmentOverloading<dataType> || bitwiseOrAndAssignmentOverloading<dataType> || bitwiseXorAndAssignmentOverloading<dataType>;
#endif