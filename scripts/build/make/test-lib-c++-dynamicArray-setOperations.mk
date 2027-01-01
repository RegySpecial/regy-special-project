dynamicArray-setOperations = test/src/implementation/lib/c++/dynamicArray-setOperations.cpp
amd64-linux-exec = build/exec/elf/linux/amd64/test-lib-c++-dynamicArray-setOperations

build-amd64-linux-exec: $(dynamicArray-setOperations)
	g++ -std=c++26 -Wall -Wextra -O3 $(dynamicArray-setOperations) -o $(amd64-linux-exec)
