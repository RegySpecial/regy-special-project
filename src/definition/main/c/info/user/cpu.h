#ifndef cpuH
#define cpuH
/*
*@description C header file about the definition of the beep C function
*@author Regy Special
*@date 2026 June 15th Monday, 12:09:12
*@license GNU General Public License to stop private corporation to not share source code
*/
constexpr unsigned char cpu[] =
#if defined __i386__||defined _M_IX86
"CPU: x86 32 bit"
#elif defined __x86_64__||defined _M_X64
"CPU: x86 64 bit"
#elifdef __arm__
"CPU: ARM 32 bit"
#elifdef __aarch64__
"CPU: ARM 64 bit (AArch64)"
#elifdef __mips__
"CPU: MIPS"
#elifdef __mips64
"CPU: MIPS 64 bit"
#elif defined __powerpc__||defined __ppc__
"CPU: PowerPC 32 bit"
#elif defined __powerpc64__||defined __ppc64__
"CPU: PowerPC 64 bit"
#elifdef __sparc__
"CPU: SPARC"
#elifdef __sparc64__
"CPU: SPARC 64 bit"
#elifdef __riscv
"CPU: RISC-V"
#elifdef __s390__
"CPU: IBM S/390"
#elifdef __s390x__
"CPU: IBM z/Architecture 64 bit"
#elifdef __alpha__
#define "CPU: DEC Alpha"
#elif defined __ia64__||defined _M_IA64
#define "CPU: Intel Itanium"
#elifdef __m68k__
"CPU: Motorola 68000"
#else
"CPU: Unknown"
#endif
;
#endif