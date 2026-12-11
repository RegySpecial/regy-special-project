#### legend:
```mermaid
flowchart
  standardLibrary{standard library}
  customLibrary[custom library]
  programmingLanguage((programming language))
```
```mermaid
---
title: Include structure
fontSize: 100
---
flowchart
  C((C))
  Cpp((C++))
  Go((Go))
  Swift((Swift))

  stdlibH{stdlib.h}
  stdioH{stdlib.h}
  unistdH{unistd.h}
  sysWaitH{sys/wait.h}
  X11XlibH{X11/Xlib.h}
  X11XutilH{X11/Xutil.h}

  lib_cpp_bitOperation[include/C++/bitOperations.hpp]
  consoleH[include/C/console.h]
  audioBeepH[include/C/audio/beep.h]
  manageArgumentsH[include/C/manageArguments.h]

  bitOperations[lib/c++/bitOperations.cpp]
  consoleH[lib/c/console.c]
  audioBeepH[lib/c/audio/beep.c]
  manageArguments[lib/c/manageArguments.c]

  CImage[lib/cgo/CImage.go]
  
  C-->|is the programming language of|stdlibH
  C-->|is the programming language of|stdioH
  C-->|is the programming language of|unistdH
  C-->|is the programming language of|sysWaitH
  C-->|is the programming language of|consoleH
  C-->|is the programming language of|audioBeepH
  C-->|is the programming language of|X11XlibH
  C-->|is the programming language of|X11XutilH

  Cpp-->|is the programming language of|lib_cpp_bitOperation
  C-->|is the programming language of|consoleH
  C-->|is the programming language of|audioBeepH
  C-->|is the programming language of|manageArgumentsH

  Cpp-->|is the progrmamming language of|bitOperations
  C-->|is the programming language of|consoleH
  C-->|is the programming language of|audioBeepH
  C-->|is the programming language of|manageArguments

  Go-->|is the programming language of|CImage

  stdlibH-->|is included in|manageArguments
  stdioH-->|is included in|console
  unistdH-->|is included in|audioBeep
  sysWaitH-->|is included in|manageArguments
  consoleH-->|is included in|audioBeep
  audioBeepH-->|is included in|manageArguments
  lib_cpp_bitOperation-->|is included in|console

  lib_cpp_bitOperation-->|define the source code of|bitOperations
  consoleH-->|define the source code of|console
  audioBeepH-->|define the source code of|audioBeep
  manageArgumentsH-->|define the source code of|manageArgumants
```