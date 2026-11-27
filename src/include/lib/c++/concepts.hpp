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

template <typename signedDataType>
concept signedNumber = (signedDataType) -1 < 0;

template <typename unsignedDataType>
concept unsignedNumber = !signedNumber<unsignedDataType>;
#endif