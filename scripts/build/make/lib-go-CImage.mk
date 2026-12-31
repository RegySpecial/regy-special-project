src-implementation-lib-go-CImage = src/implementation/lib/go/CImage.go

ppc64-aix-static-lib-go-CImage = build/lib/static/go/a/elf/aix/ppc64/CImage.a
386-android-static-lib-go-CImage = build/lib/static/go/a/elf/android/386/CImage.a
amd64-android-static-lib-go-CImage = build/lib/static/go/a/elf/android/amd64/CImage.a
arm-android-static-lib-go-CImage = build/lib/static/go/a/elf/android/arm/CImage.a
arm64-android-static-lib-go-CImage = build/lib/static/go/a/elf/android/arm64/CImage.a
amd64-darwin-static-lib-go-CImage = build/lib/static/go/a/elf/darwin/amd64/CImage.a
arm64-darwin-static-lib-go-CImage = build/lib/static/go/a/elf/darwin/arm64/CImage.a
amd64-dragonfly-static-lib-go-CImage = build/lib/static/go/a/elf/dragonfly/amd64/CImage.a
386-freebsd-static-lib-go-CImage = build/lib/static/go/a/elf/freebsd/386/CImage.a
amd64-freebsd-static-lib-go-CImage = build/lib/static/go/a/elf/freebsd/amd64/CImage.a
arm-freebsd-static-lib-go-CImage = build/lib/static/go/a/elf/freebsd/arm/CImage.a
arm64-freebsd-static-lib-go-CImage = build/lib/static/go/a/elf/freebsd/arm64/CImage.a
amd64-illumos-static-lib-go-CImage = build/lib/static/go/a/elf/illumos/amd64/CImage.a
amd64-ios-static-lib-go-CImage = build/lib/static/go/a/elf/ios/amd64/CImage.a
arm64-ios-static-lib-go-CImage = build/lib/static/go/a/elf/ios/arm64/CImage.a
wasm-js-static-lib-go-CImage = build/lib/static/go/a/elf/js/wasm/CImage.a
386-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/386/CImage.a
amd64-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/amd64/CImage.a

build-amd64-linux-static-lib: $(amd64-linux-static-lib-go-CImage) $(src-implementation-lib-go-CImage)
  GOOS=linux GOARCH=amd64 go build -buildmode=c-archive -o $(amd64-linux-static-lib-go-CImage) $(src-implementation-lib-go-CImage)

arm-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/arm/CImage.a
arm64-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/arm64/CImage.a

build-arm64-linux-static-lib: $(arm64-linux-static-lib-go-CImage) $(src-implementation-lib-go-CImage)
  GOOS=linux GOARCH=arm64 go build -buildmode=c-archive -o $(arm64-linux-static-lib-go-CImage) $(src-implementation-lib-go-CImage)

loong64-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/loong64/CImage.a
mips-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/mips/CImage.a
mips64-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/mips64/CImage.a
mips64le-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/mips64le/CImage.a
mipsle-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/mipsle/CImage.a
ppc64-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/ppc64/CImage.a
ppc64le-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/ppc64le/CImage.a
riscv64-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/riscv64/CImage.a

build-riscv64-linux-static-lib: $(amd64-linux-static-lib-go-CImage) $(src-implementation-lib-go-CImage)
  GOOS=linux GOARCH=riscv64 go build -buildmode=c-archive -o $(amd64-linux-static-lib-go-CImage) $(src-implementation-lib-go-CImage)

s390x-linux-static-lib-go-CImage = build/lib/static/go/a/elf/linux/s390x/CImage.a
386-netbsd-static-lib-go-CImage = build/lib/static/go/a/elf/netbsd/386/CImage.a
amd64-netbsd-static-lib-go-CImage = build/lib/static/go/a/elf/netbsd/amd64/CImage.a
arm-netbsd-static-lib-go-CImage = build/lib/static/go/a/elf/netbsd/arm/CImage.a
arm64-netbsd-static-lib-go-CImage = build/lib/static/go/a/elf/netbsd/arm64/CImage.a
386-openbsd-static-lib-go-CImage = build/lib/static/go/a/elf/openbsd/386/CImage.a
amd64-openbsd-static-lib-go-CImage = build/lib/static/go/a/elf/openbsd/amd64/CImage.a
arm-openbsd-static-lib-go-CImage = build/lib/static/go/a/elf/openbsd/arm/CImage.a
arm64-openbsd-static-lib-go-CImage = build/lib/static/go/a/elf/openbsd/arm64/CImage.a
ppc64-openbsd-static-lib-go-CImage = build/lib/static/go/a/elf/openbsd/ppc64/CImage.a
riscv64-openbsd-static-lib-go-CImage = build/lib/static/go/a/elf/openbsd/riscv64/CImage.a
386-plan9-static-lib-go-CImage = build/lib/static/go/a/elf/plan9/386/CImage.a
amd64-plan9-static-lib-go-CImage = build/lib/static/go/a/elf/plan9/amd64/CImage.a
arm-plan9-static-lib-go-CImage = build/lib/static/go/a/elf/plan9/arm/CImage.a
amd64-solaris-static-lib-go-CImage = build/lib/static/go/a/elf/solaris/amd64/CImage.a
wasm-wasip1-static-lib-go-CImage = build/lib/static/go/a/elf/wasip1/wasm/CImage.a
386-windows-static-lib-go-CImage = build/lib/static/go/lib/pe/windows/386/CImage.a
amd64-windows-static-lib-go-CImage = build/lib/static/go/lib/pe/windows/amd64/CImage.a
arm64-windows-static-lib-go-CImage = build/lib/static/go/lib/pe/windows/arm64/CImage.a
