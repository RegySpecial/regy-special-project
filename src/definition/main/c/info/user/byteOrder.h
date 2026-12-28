#ifndef byteOrderH
#define byteOrderH
/*
*@description C header file about the definition of the beep C function
*@author Regy Special
*@date 2026 June 15th Monday, 12:09:12
*@license GNU General Public License to stop private corporation to not share source code
*/
constexpr unsigned char byteOrder[] =
#ifdef __LITTLE_ENDIAN__
"Byte order: Little endian"
#elifdef __BIG_ENDIAN__
"Byte order: Big Endian"
#else
"Byte order: Unknown"
#endif
;
#endif