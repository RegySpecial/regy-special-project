cConsole =   src/implementation/main/c/console.c
cAudioBeepLibrary = src/implementation/lib/c/audio/beep.c
cColorsLibrary =    src/implementation/lib/c/colors.c
cManageArguments =  src/implementation/main/c/manageArguments.c

testManageArguments = test/src/implementation/main/c++/manageArguments.cpp
testBitOperations = test/src/implementation/lib/c++/bitOperations.cpp

goImageLibrary = src/implementation/lib/go/CImage.go

amd64-testManageArguments = /home/regyspecial/Scrivania/amd64-testManageArguments
amd64-testVideoGame =       /home/regyspecial/Scrivania/amd64-testVideoGame
amd64-testBitOperations =   test/bin/exec/elf/linux/amd64/bitOperations

test-amd64-manageArguments: $(cManageArguments) $(cColorsLibrary) $(cConsole) $(testManageArguments)
	g++ -std=c++26 -Wall -Wextra -O $(cManageArguments) $(cColorsLibrary) $(cConsole) $(testManageArguments) -o $(amd64-testManageArguments)

testCppDynamicArray =        test/src/lib/c++/dynamicArray.cpp
amd64-testDynamicArray = /home/regyspecial/Scrivania/amd64-testDynamicArray

test-amd64-dynamicArray: $(testCppDynamicArray) $(cConsole)
	g++ -std=c++26 -Wall -Wextra -O3 $(testCppDynamicArray) $(cConsole) -o $(amd64-testDynamicArray)

386-a-goImageLibrary = bin/lib/static/a/go/elf/linux/386/CImage.a

amd64-a-goImageLibrary = bin/lib/static/a/go/elf/linux/amd64/CImage.a

arm-a-goImageLibrary = bin/lib/static/a/go/elf/linux/arm/CImage.a

arm64-a-goImageLibrary = bin/lib/static/a/go/elf/linux/arm64/CImage.a

loong64-a-goImageLibrary = bin/lib/static/a/go/elf/linux/loong64/CImage.a

mips-a-goImageLibrary = bin/lib/static/a/go/elf/linux/mips/CImage.a

mips64-a-goImageLibrary = bin/lib/static/a/go/elf/linux/mips64/CImage.a

mips64le-a-goImageLibrary = bin/lib/static/a/go/elf/linux/mips64le/CImage.a

mipsle-a-goImageLibrary = bin/lib/static/a/go/elf/linux/mipsle/CImage.a

ppc64-a-goImageLibrary = bin/lib/static/a/go/elf/linux/ppc64/CImage.a

ppc64le-a-goImageLibrary = bin/lib/static/a/go/elf/linux/ppc64le/CImage.a

riscv64-a-goImageLibrary = bin/lib/static/a/go/elf/linux/riscv64/CImage.a

s390x-a-goImageLibrary = bin/lib/static/a/go/elf/linux/s390x/CImage.a

mainWindow =        src/implementation/lib/c++/graphic/widgets/window.cpp
mainScreenButtons = src/implementation/lib/c++/graphic/widgets/mainScreenButtons.cpp
mainDialogs =       src/implementation/lib/c++/graphic/widgets/dialog.cpp
gameModeButtons =   src/implementation/lib/c++/graphic/widgets/gameModeButtons.cpp
form =              src/implementation/lib/c++/graphic/widgets/form.cpp
formTextBox =       src/implementation/lib/c++/graphic/widgets/formTextBox.cpp
testVideoGame =     test/src/c++/videoGame.cpp

main = src/implementation/main/c++/main.cpp

testBeep = test/src/c/beep.c

test-amd64-beep-and-console: $(testBeep) $(cConsole) $(cAudioBeepLibrary)
	gcc -std=c23 -Wall -Wextra -O3 $(testBeep) $(cConsole) $(cAudioBeepLibrary) -o /home/regyspecial/Scrivania/test-beep

test-amd64-videoGame:

test-amd64-bitOperations: $(testBitOperations)
	g++ -Wall -Wextra -O3 -std=c++26 $(testBitOperations) -o $(amd64-testBitOperations)

operatingSystem := $(shell uname -o)
