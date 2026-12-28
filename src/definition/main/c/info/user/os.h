#ifndef osH
#define osH
/*
*@description C header file about the definition of the beep C function
*@author Regy Special
*@date 2026 June 15th Monday, 12:09:12
*@license GNU General Public License to stop private corporation to not share source code
*/
constexpr unsigned char os[] =
#ifdef _WIN32
"OS: Windows (32 o 64 bit)"
#elifdef _WIN64
"OS: Windows 64 bit"
#elifdef __linux__
"OS: Linux Kernel Operating System"
#elifdef __FreeBSD__
"OS: FreeBSD"
#elifdef __OpenBSD__
"OS: OpenBSD"
#elifdef __NetBSD__
"OS: NetBSD"
#elifdef __sun
"OS: Solaris/SunOS"
#elifdef __hpux
"OS: HP-UX"
#elifdef _AIX
"OS: AIX"
#elifdef __HAIKU__
"OS: Haiku OS"
#else
"OS: Unknown"
#endif
;
#endif