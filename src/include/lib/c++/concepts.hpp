#ifndef conceptsHpp
#define conceptsHpp

template <typename dataType>
concept additionOverloading = requires (dataType a)
{
    a.operator+;
};

template <typename dataType>
concept subtractionOverloading = requires (dataType a)
{
    a.operator-;
};

template <typename dataType>
concept multiplicationOverloading = requires (dataType a)
{
    a.operator*;
};

template <typename dataType>
concept divisionOverloading = requires (dataType a)
{
    a.operator/;
};

template <typename dataType>
concept remainderOverloading = requires (dataType a)
{
    a.operator%;
};

template <typename dataType>
concept logicNotOverloading = requires (dataType a)
{
    a.operator!;
};

template <typename dataType>
concept logicAndOverloading = requires (dataType a)
{
    a.operator&&;
};

template <typename dataType>
concept logicOrOverloading = requires (dataType a)
{
    a.operator||;
};

template <typename dataType>
concept bitwiseNotOverloading = requires (dataType a)
{
    a.operator~;
};

template <typename dataType>
concept BitwiseAndOverloading = requires (dataType a)
{
    a.operator&;
};

template <typename dataType>
concept bitwiseOrOverloading = requires (dataType a)
{
    a.operator|;
};

template <typename dataType>
concept bitwiseXorOverloading = requires (dataType a)
{
    a.operator^;
};

template <typename dataType>
concept leftShiftOverloading = requires (dataType a)
{
    a.operator<<;
};

template <typename dataType>
concept rightShiftOverloading = requires (dataType a)
{
    a.operator>>;
};

template <typename dataType>
concept curlParenthesisOverloading = requires (dataType a)
{
    a.operator();
};

template <typename dataType>
concept arrowOverloading = requires (dataType a)
{
    a.operator->;
};

template <typename dataType>
concept indexOverloading = requires (dataType a)
{
    a.operator[];
};

template <typename dataType>
concept castingOverloading = requires (dataType a)
{
    a.operator dataType;
};

template <typename dataType>
concept incrementOverloading = requires (dataType a)
{
    a.operator++;
};

template <typename dataType>
concept decrementOverloading = requires (dataType a)
{
    a.operator--;
};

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
concept logicAndAndAssignmentOverloading = requires (dataType a)
{
    a.operator&=;
};

template <typename dataType>
concept logicOrAndAssignmentOverloading = requires (dataType a)
{
    a.operator|=;
};

template <typename dataType>
concept logicXorAndAssignmentOverloading = requires (dataType a)
{
    a.operator^=;
};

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
concept assignmentOverloading = requires (dataType a)
{
    a.operator=;
};

template <typename dataType>
concept equalOverloading = requires (dataType a)
{
    a.operator==;
};

template <typename dataType>
concept notEqualOverloading = requires (dataType a)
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
concept operatorOverloading = template <typename dataType>
concept additionOverloading = requires (dataType a)
{
    a.operator+;
};

template <typename dataType>
concept subtractionOverloading = requires (dataType a)
{
    a.operator-;
};

template <typename dataType>
concept multiplicationOverloading = requires (dataType a)
{
    a.operator*;
};

template <typename dataType>
concept divisionOverloading = requires (dataType a)
{
    a.operator/;
};

template <typename dataType>
concept remainderOverloading = requires (dataType a)
{
    a.operator%;
};

template <typename dataType>
concept logicNotOverloading = requires (dataType a)
{
    a.operator!;
};

template <typename dataType>
concept logicAndOverloading = requires (dataType a)
{
    a.operator&&;
};

template <typename dataType>
concept logicOrOverloading = requires (dataType a)
{
    a.operator||;
};

template <typename dataType>
concept bitwiseNotOverloading = requires (dataType a)
{
    a.operator~;
};

template <typename dataType>
concept BitwiseAndOverloading = requires (dataType a)
{
    a.operator&;
};

template <typename dataType>
concept bitwiseOrOverloading = requires (dataType a)
{
    a.operator|;
};

template <typename dataType>
concept bitwiseXorOverloading = requires (dataType a)
{
    a.operator^;
};

template <typename dataType>
concept leftShiftOverloading = requires (dataType a)
{
    a.operator<<;
};

template <typename dataType>
concept rightShiftOverloading = requires (dataType a)
{
    a.operator>>;
};

template <typename dataType>
concept curlParenthesisOverloading = requires (dataType a)
{
    a.operator();
};

template <typename dataType>
concept arrowOverloading = requires (dataType a)
{
    a.operator->;
};

template <typename dataType>
concept indexOverloading = requires (dataType a)
{
    a.operator[];
};

template <typename dataType>
concept castingOverloading = requires (dataType a)
{
    a.operator dataType;
};

template <typename dataType>
concept incrementOverloading = requires (dataType a)
{
    a.operator++;
};

template <typename dataType>
concept decrementOverloading = requires (dataType a)
{
    a.operator--;
};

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
concept logicAndAndAssignmentOverloading<dataType> || logicOrAndAssignmentOverloading<dataType> || logicXorAndAssignmentOverloading<dataType> || leftShiftAndAssignmentOverloading<dataType> || rightShiftAndAssignmentOverloading<dataType> || assignmentOverloading<dataType> || equalOverloading<dataType> || notEqualOverloading<dataType> || lowerOrEqualOverloading<dataType> greaterOrEqualOverloading<dataType> || lowerOverloading<dataType> || greaterOverloading<dataType>

template <typename signedDataType>
concept signedNumber = !(castingOverloading<signedDataType> || lowerOverloading<signedDataType>) && (signedDataType) -1 < 0;

template <typename unsignedDataType>
concept unsignedNumber = !(castingOverloading<unsignedDataType> || lowerOrEqualOverloading<unsignedDataType>) && (unsignedDataType) -1 >= 0;
#endif