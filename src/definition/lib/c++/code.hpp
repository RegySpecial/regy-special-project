#ifndef codeHpp
#define codeHpp
/*
*@description Header file where is defined the dynamic array data structure class of the dynamic array data structure library
*@author Regy Special
*@date (First version [Linux/Parrot OS]) 2026 June 16th Tuesday, 19:11:26
*@license GNU General Public License to stop private corporation to not share source code
*/
#include "typeConstraints/numbers.hpp"
#include "typeConstraints/operatorOverloading/bitwise/shift.hpp"

template <typename returnDataType = unsigned long long>
requires signedNumber<returnDataType> || unsignedNumber<returnDataType>
returnDataType stringToNumber(const char *string)
{
  returnDataType number = 0;
  for (unsigned long i = *string == '+' || *string == '-'; string[i]; i++)
    if ('0' <= string[i] && string[i] <= '9')
      number = (number * 10) + (string[i] - '0');
    else if (string[i] == '.')
      return number += stringToNumber(string + i + 1);
  return number;
}

template <typename numberDataType = unsigned long long>
requires signedNumber<numberDataType> || unsignedNumber<numberDataType>
void numberToBase(char *outputBuffer, numberDataType number, unsigned char base)
{
  for (unsigned long long c = 0; outputBuffer[c]; outputBuffer[c++] = 0);
  if (2 <= base && base <= 36)
    for (unsigned char bit = 0; bit < sizeof number * 8; bit++) {
      outputBuffer[sizeof number * 8 - bit - 1] = "0123456789abcdefghijklmnopqrstuvwxyz"[number % base];
      number /= base;
    }
}
/*1st overload of numberToBase*/
template <typename numberDataType = unsigned long long,typename sizeDataType = unsigned long long>
requires (signedNumber<numberDataType> || unsignedNumber<numberDataType>) && unsignedNumber<sizeDataType>
void numberToBase(char *outputBuffer, sizeDataType size, numberDataType number, unsigned char base)
{
  for (sizeDataType c = 0; c < size; outputBuffer[c++] = 0);
  if (2 <= base && base <= 36)
    for (unsigned char bit = 0; bit < sizeof number * 8; bit++) {
      outputBuffer[sizeof number * 8 - bit - 1] = "0123456789abcdefghijklmnopqrstuvwxyz"[number % base];
      number /= base;
    }
}

template <typename numberDataType=unsigned long long>
requires signedNumber<numberDataType> || unsignedNumber<numberDataType>
numberDataType grayCode(numberDataType number)
{
  numberDataType resultingCode = 0,
                 Gn = number >> (sizeof number * 8) & 1,
                 Gn1 = 0;
  for (unsigned long bit = sizeof number * 8; --bit;)
  {
    Gn1 ^= (number >> bit & 1);
    resultingCode |= Gn1 << bit;
  }
  Gn1 ^= number & 1;
  return (resultingCode |= Gn1);
}

template <typename numberDataType=unsigned long long>
requires (signedNumber<numberDataType> || unsignedNumber<numberDataType>) &&
rightShiftOverloading<numberDataType, unsigned long>
numberDataType hammingDistance(numberDataType firstNumber, numberDataType secondNumber)
{
  numberDataType result = 0;
  for (unsigned long bit = 0; bit < sizeof firstNumber; bit++)
    result += (firstNumber >> bit & 1) ^ (secondNumber >> bit & 1);
  return result;
}
#endif