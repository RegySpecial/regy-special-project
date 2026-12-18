cConsole =   src/implementation/lib/c/console.c
cAudioBeepLibrary = src/implementation/lib/c/audio/beep.c
cManageArguments =  src/implementation/main/c/manageArguments.c

testManageArguments = test/manageArguments.cpp

amd64-testManageArguments = /home/regyspecial/Scrivania/testManageArguments

build-amd64-testManageArguments: $(cManageArguments) $(cConsole) $(testManageArguments)
	c++ -std=c++26 -Wall -Wextra -O $(cManageArguments) $(cConsole) $(testManageArguments) -o $(amd64-testManageArguments)

goImageLibrary = src/implementation/lib/go/CImage.go

386-a-goImageLibrary = bin/lib/static/a/go/elf/openbsd/386/CImage.a

build-386-a-goImageLibrary: $(goImageLibrary)
	GOOS=openbsd GOARCH=386 go build -buildmode=c-archive -o $(goImageLibrary) $(386-a-goImageLibrary)
	mv bin/lib/static/a/elf/openbsd/386/Cimage.h src/definition/lib/go

amd64-a-goImageLibrary = bin/lib/static/a/go/elf/openbsd/amd64/CImage.a

build-amd64-a-goImageLibrary: $(goImageLibrary)
	GOOS=openbsd GOARCH=amd64 go build -buildmode=c-archive -o $(goImageLibrary) $(amd64-a-goImageLibrary)
	mv bin/lib/static/a/elf/openbsd/amd64/Cimage.h src/definition/lib/go

arm-a-goImageLibrary = bin/lib/static/a/go/elf/openbsd/arm/CImage.a

build-arm-a-goImageLibrary: $(goImageLibrary)
	GOOS=openbsd GOARCH=arm go build -buildmode=c-archive -o $(goImageLibrary) $(arm-a-goImageLibrary)
	mv bin/lib/static/a/elf/openbsd/arm/Cimage.h src/definition/lib/go

arm64-a-goImageLibrary = bin/lib/static/a/go/elf/openbsd/arm64/CImage.a

build-arm64-a-goImageLibrary: $(goImageLibrary)
	GOOS=openbsd GOARCH=arm64 go build -buildmode=c-archive -o $(goImageLibrary) $(arm64-a-goImageLibrary)
	mv bin/lib/static/a/elf/openbsd/arm64/Cimage.h src/definition/lib/go

ppc64-a-goImageLibrary = bin/lib/static/a/go/elf/openbsd/ppc64/CImage.a

build-ppc64-a-goImageLibrary: $(goImageLibrary)
	GOOS=openbsd GOARCH=ppc64 go build -buildmode=c-archive -o $(goImageLibrary) $(ppc64-a-goImageLibrary)
	mv bin/lib/static/a/elf/openbsd/ppc64/Cimage.h src/definition/lib/go

riscv64-a-goImageLibrary = bin/lib/static/a/go/elf/openbsd/riscv64/CImage.a

build-riscv64-a-goImageLibrary: $(goImageLibrary)
	GOOS=openbsd GOARCH=riscv64 go build -buildmode=c-archive -o $(goImageLibrary) $(riscv64-a-goImageLibrary)
	mv bin/lib/static/a/elf/openbsd/riscv64/Cimage.h src/definition/lib/go

mainWindow =        src/implementation/main/c++/mainWindow.cpp
mainScreenButtons = src/implementation/main/c++/mainScreenButtons.cpp
mainDialogs =       src/implementation/main/c++/mainDialogs.cpp
gameModeButtons =   src/implementation/main/c++/gameModeButtons.cpp
form =              src/implementation/main/c++/form.cpp
formTextBox =       src/implementation/main/c++/formTextBox.cpp

build-amd64-testVideoGame: $(mainWindow) $(mainScreenButtons) $(mainDialogs) $(gameModeButtons) $(form) $(formTextBox)
	c++ -std=c++26 -Wall -Wextra -O $(cManageArguments) $(cConsole) $(testManageArguments) -o $(amd64-testManageArguments)

main = src/implementation/main/c++/main.cpp

amd64-regyspecial =  bin/exec/elf/openbsd/amd64/RegySpecial
arm-regyspecial =  bin/exec/elf/openbsd/arm/RegySpecial
riscv-regyspecial =  bin/exec/elf/openbsd/riscv/RegySpecial

build-amd64-linux-elf:$(cAudioBeepLibrary) $(cConsole) $(mainFile) $(cppbitOperationsLibrary) $(goImageLibraryArchive)
	c++ -std=c++26 -Wall -Wextra -O \
	$(cConsole) \
	$(mainFile) \
	$(bitOperationsLibrary) \
	$(goImageLibraryArchive) \
	$(beepLibrary) \
	-o $(amd64-elf) \
	-lX11 -lodbc -lGL

debug-amd64-linux-elf:$(cAudioBeepLibrary) $(cConsole) $(mainFile) $(cppbitOperationsLibrary) $(goImageLibraryArchive)
	c++ -std=c++26 -Wall -Wextra -g \
	$(cConsole) \
	$(mainFile) \
	$(bitOperationsLibrary) \
	$(goImageLibraryArchive) \
	$(beepLibrary) \
	-o $(amd64-elf) \
	-lX11 -lodbc -lGL

sanitize-amd64-linux-elf:$(cAudioBeepLibrary) $(cConsole) $(mainFile) $(cppbitOperationsLibrary) $(goImageLibraryArchive)
	c++ -std=c++26 -Wall -Wextra -g -fsanitize=address \
	$(cConsole) \
	$(mainFile) \
	$(bitOperationsLibrary) \
	$(goImageLibraryArchive) \
	$(beepLibrary) \
	-o $(amd64-elf) \
	-lX11 -lodbc -lGL

build-amd64-save-temps: 
	c++ -std=c++26 -Wall -Wextra -O \
	$(cConsole) \
	$(mainFile) \
	$(bitOperationsLibrary) \
	$(goImageLibraryArchive) \
	$(beepLibrary) \
	-o $(amd64-elf) \
	-lX11 -lodbc -lGL -save-temps

debug-amd64-save-temps:$(cAudioBeepLibrary) $(cConsole) $(mainFile) $(cppbitOperationsLibrary) $(goImageLibraryArchive)
	c++ -std=c++26 -Wall -Wextra -g \
	$(cConsole) \
	$(mainFile) \
	$(bitOperationsLibrary) \
	$(goImageLibraryArchive) \
	$(beepLibrary) \
	-o $(amd64-elf) \
	-lX11 -lodbc -lGL -save-temps

sanitize-amd64-save-temps:$(cAudioBeepLibrary) $(cConsole) $(mainFile) $(cppbitOperationsLibrary) $(goImageLibraryArchive)
	c++ -std=c++26 -Wall -Wextra -g \
	$(cConsole) \
	$(mainFile) \
	$(bitOperationsLibrary) \
	$(goImageLibraryArchive) \
	$(beepLibrary) \
	-o $(amd64-elf) \
	-lX11 -lodbc -lGL -save-temps