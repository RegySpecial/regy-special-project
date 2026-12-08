#ifndef lib_cpp_typeConstraints_operatorOverloading_comparisonHpp
#define lib_cpp_typeConstraints_operatorOverloading_comparisonHpp
template <typename dataType>
concept equalityOverloading = requires (dataType a)
{
  a.operator==;
};

template <typename dataType>
concept inequalityOverloading = requires (dataType a)
{
  a.operator!=;
};

template <typename dataType>
concept lowerOrEqualOverloading = requires (dataType a)
{
  a.operator<=;
};

template <typename dataType>
concept greaterOrEqualOverloading = requires (dataType a)
{
  a.operator>=;
};

template <typename dataType>
concept lowerOverloading = requires (dataType a)
{
  a.operator<;
};

template <typename dataType>
concept greaterOverloading = requires (dataType a)
{
  a.operator>;
};

template <typename dataType>
concept comparisonOverloading = requires (dataType a)
{
  a.operator<=>;
};

template <typename dataType>
concept relationshipOverloading = equalityOverloading<dataType> || inequalityOverloading<dataType> ||
                                  lowerOverloading<dataType> || greaterOverloading<dataType> ||
                                  lowerOrEqualOverloading<dataType> || greaterOrEqualOverloading<dataType> ||
                                  comparisonOverloading<dataType>;
#endif