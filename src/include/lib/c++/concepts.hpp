#ifndef conceptsHpp
#define conceptsHpp

template <typename dataType>
concept operatorOverloading = requires (dataType a)
{
    {a.operator+};
    {a.operator-};
    {a.operator*};
    {a.operator/};
    {a.operator%};
    {a.operator!};
    {a.operator&&};
    {a.operator||};
    {a.operator~};
    {a.operator&};
    {a.operator|};
    {a.operator^};
    {a.operator<<};
    {a.operator>>};
    {a.operator()()};
    {a.operator->};
};

template <typename signedDataType>
concept signedNumber = (signedDataType) -1 < 0;

template <typename unsignedDataType>
concept unsignedNumber = !signedNumber<unsignedDataType>;
#endif