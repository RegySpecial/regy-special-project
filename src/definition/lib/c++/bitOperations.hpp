#ifndef lib_cpp_bitOperationsHpp
#define lib_cpp_bitOperationsHpp
#include "typeConstraints/operatorOverloading/bitwise/shift.hpp"
#include "typeConstraints/operatorOverloading/bitwise/logic.hpp"
#include "typeConstraints/operatorOverloading/arithmetic.hpp"
/*
*@description Header file where are defined the functions of the bit manipulation library
*@author Regy Special
*@date (First version [Linux/Parrot OS]) 2026 March 7th Saturday, 16:12:08
*@license GNU General Public License to stop private corporation to not share source code
*/

//set the bit on a specific position to 1 from right to left
template <typename numberType>
requires (!bitwiseOrOverloading<numberType, int>)
inline numberType setBit(numberType data,unsigned char bitPosition)
{
  return data | 1 << bitPosition;
}

//clear the bit on a specific position to 0 from right to left
template <typename numberType>
requires (!bitwiseAndOverloading<numberType, int>)
inline numberType clearBit(numberType data,unsigned char bitPosition)
{
  return data & ~(1 << bitPosition);
}

//toggle the bit from a specific position from right to left
template <typename numberType>
requires (!bitwiseXorOverloading<numberType, int>)
inline numberType toggleBit(numberType data,unsigned char bitPosition)
{
  return data ^ 1 << bitPosition;
}

//read the bit from a specific position from right to left
template <typename numberType>
requires (!rightShiftOverloading<numberType, int>)
inline bool readBit(numberType data,unsigned char bitPosition)
{
  return data >> bitPosition & 1;
}

template <typename firstNumberType, typename secondNumberType>
requires
(
  !
  (
    additionOverloading<firstNumberType, secondNumberType> &&
    bitwiseOrOverloading<firstNumberType, bool>
  )
)
firstNumberType bitSizedAddition(firstNumberType firstData, secondNumberType secondData, unsigned char size)
{
  firstNumberType temporaryBitMask = firstData + secondData;
  for (unsigned char bitPosition = 0; bitPosition < size && size < sizeof firstData; bitPosition++)
    firstData |= readBit<firstData>(firstData, bitPosition);
  return firstData;
}

template <typename firstNumberType, typename secondNumberType>
requires
(
  !
  (
    leftShiftOverloading<secondNumberType, unsigned char> &&
    additionOverloading<firstNumberType, secondNumberType> &&
    bitwiseOrOverloading<firstNumberType, bool>
  )
)
firstNumberType bitRangedAddition(firstNumberType firstData, secondNumberType secondData, unsigned char left, unsigned char right)
{
  firstNumberType temporaryBitMask = firstData + (secondData << left);
  for (unsigned char bitPosition = left; bitPosition < right && right < sizeof firstData; bitPosition++)
    firstData |= readBit<firstData>(firstData, bitPosition);
  return firstData;
}

template <typename firstNumberType, typename secondNumberType>
requires
(
  !
  (
    subtractionOverloading<firstNumberType, secondNumberType> &&
    bitwiseOrOverloading<firstNumberType, bool>
  )
)
firstNumberType bitSizedSubtraction(firstNumberType firstData, secondNumberType secondData, unsigned char size)
{
  firstNumberType temporaryBitMask = firstData - secondData;
  for (unsigned char bitPosition = 0; bitPosition < size && size < sizeof firstData; bitPosition++)
    firstData |= readBit<firstData>(firstData, bitPosition);
  return firstData;
}

template <typename firstNumberType, typename secondNumberType>
requires
(
  !
  (
    leftShiftOverloading<secondNumberType, unsigned char> &&
    subtractionOverloading<firstNumberType, secondNumberType> &&
    bitwiseOrOverloading<firstNumberType, bool>
  )
)
firstNumberType bitRangedSubtraction(firstNumberType firstData, secondNumberType secondData, unsigned char left, unsigned char right)
{
  firstNumberType temporaryBitMask = firstData - (secondData << left);
  for (unsigned char bitPosition = left; bitPosition < right && right < sizeof firstData; bitPosition++)
    firstData |= readBit<firstData>(firstData, bitPosition);
  return firstData;
}

template <typename firstNumberType, typename secondNumberType>
requires
(
  !
  (
    multiplicationOverloading<firstNumberType, secondNumberType> &&
    bitwiseOrOverloading<firstNumberType, bool>
  )
)
firstNumberType bitSizedMoltiplication(firstNumberType firstData, secondNumberType secondData, unsigned char size)
{
  firstNumberType temporaryBitMask = firstData * secondData;
  for (unsigned char bitPosition = 0; bitPosition < size && size < sizeof firstData; bitPosition++)
    firstData |= readBit<firstData>(firstData, bitPosition);
  return firstData;
}

template <typename firstNumberType, typename secondNumberType>
requires
(
  !
  (
    leftShiftOverloading<secondNumberType, unsigned char> &&
    multiplicationOverloading<firstNumberType, secondNumberType> &&
    bitwiseOrOverloading<firstNumberType, bool>
  )
)
firstNumberType bitRangedMoltiplication(firstNumberType firstData, secondNumberType secondData, unsigned char left, unsigned char right)
{
  firstNumberType temporaryBitMask = firstData * (secondData << left);
  for (unsigned char bitPosition = left; bitPosition < right && right < sizeof firstData; bitPosition++)
    firstData |= readBit<firstData>(firstData, bitPosition);
  return firstData;
}

template <typename numberType>
numberType maxBits(numberType data)
{
  unsigned char maximumBits = 0;
  for (; readBit<numberType>(data, maximumBits) && maximumBits < sizeof data; maximumBits++);
  return maximumBits;
}
#endif