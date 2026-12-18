#ifndef lib_cpp_typeConstraints_operatorOverloading_assignment_arithmeticHpp
#define lib_cpp_typeConstraints_operatorOverloading_assignment_arithmeticHpp
template <typename targetDataType, typename parameterDataType>
concept additionAndAssignmentOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator+=(b);
};

template <typename targetDataType, typename parameterDataType>
concept subtractionAndAssignmentOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator-=(b);
};

template <typename targetDataType, typename parameterDataType>
concept multiplicationAndAssignmentOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator*=(b);
};

template <typename targetDataType, typename parameterDataType>
concept divisionAndAssignmentOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator/=(b);
};

template <typename targetDataType, typename parameterDataType>
concept remainderAndAssignmentOverloading = requires (targetDataType a, parameterDataType b)
{
  a.operator%=(b);
};

template <typename targetDataType, typename parameterDataType>
concept arithmeticAndAssignmentOverloading = additionAndAssignmentOverloading<targetDataType, parameterDataType> || subtractionAndAssignmentOverloading<targetDataType, parameterDataType> || multiplicationAndAssignmentOverloading<targetDataType, parameterDataType> ||
                                divisionAndAssignmentOverloading<targetDataType, parameterDataType> || remainderAndAssignmentOverloading<targetDataType, parameterDataType>;
#endif