-include lib-go-CImage.mk

build-amd64-linux-exec: $(amd-linux-static-lib-go-CImage)
  gcc -std=c23 -Wall -Wextra -O3 $(amd-static-lib-go-CImage) -o $(result)
