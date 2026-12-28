#ifndef compilerH
#define compilerH
/*
*@description C header file about the definition of the beep C function
*@author Regy Special
*@date 2026 June 15th Monday, 12:09:12
*@license GNU General Public License to stop private corporation to not share source code
*/
constexpr unsigned char compiler[] =
#ifdef __GNUC__
"compiler: GNU C Compiler (versione major)"
#elifdef __GNUC_MINOR__
"compiler: GNU C Compiler (versione minor)"
#elifdef __GNUC_PATCHLEVEL__
"compiler: GNU C Compiler (livello patch)"
#elifdef __clang__
#ifdef __clang_major__
"compiler: Low Level Virtual Machine Clang Compiler (versione major)"
#elifdef __clang_minor__
"compiler: Low Level Virtual Machine Clang Compiler (versione minor)"
#endif
#elifdef _MSC_VER
"compiler: Microsoft Visual Studio C++ Compiler"
#elifdef _MSC_FULL_VER
"compiler: Microsoft Visual Studio Compiler (complete version)"
#elifdef __INTEL_COMPILER
"compiler: Intel C++ Compiler (ICC)"
#elifdef __INTEL_LLVM_COMPILER
"compiler: Intel oneAPI DPC++/C++ Compiler"
#elifdef __BORLANDC__
"compiler: Borland / Embarcadero C++ Compiler"
#elifdef __TURBOC__ 
"compiler: Turbo C Compiler"
#elifdef __WATCOMC__ 
"compiler: Watcom C"
#elifdef __TINYC__
"compiler: Tiny C Compiler (TCC)" |
#elifdef __PGI
"compiler: PGI / NVIDIA HPC Compiler"
#elifdef __NVCC__
"compiler: NVIDIA CUDA Compiler"
#elifdef __ARMCC_VERSION
"compiler: ARM Compiler (armcc)"
#elifdef __CC_ARM
"compiler: ARM Compiler legacy"
#endif
;
#endif