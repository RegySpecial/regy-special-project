#ifndef lib_cpp_typeConstraints_operatorOverloading_assignment_arithmeticHpp
#define lib_cpp_typeConstraints_operatorOverloading_assignment_arithmeticHpp
template <typename dataType>
concept additionAndAssignmentOverloading = requires (dataType a)
{
  a.operator+=;
};

template <typename dataType>
concept subtractionAndAssignmentOverloading = requires (dataType a)
{
  a.operator-=;
};

template <typename dataType>
concept multiplicationAndAssignmentOverloading = requires (dataType a)
{
  a.operator*=;
};

template <typename dataType>
concept divisionAndAssignmentOverloading = requires (dataType a)
{
  a.operator/=;
};

template <typename dataType>
concept remainderAndAssignmentOverloading = requires (dataType a)
{
  a.operator%=;
};

template <typename dataType>
concept arithmeticAndAssignmentOverloading = additionAndAssignmentOverloading<dataType> || subtractionAndAssignmentOverloading<dataType> ||
                                             multiplicationAndAssignmentOverloading<dataType> || divisionAndAssignmentOverloading<dataType> ||
                                             remainderAndAssignmentOverloading<dataType>;
#endif