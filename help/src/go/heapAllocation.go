package main
/*
#include <stdlib.h>
*/
import "C"
import "unsafe"
import "fmt"

func main() {
  var heap = C.calloc(30, C.sizeof_ulong)

  if heap == nil
  {
    fmt.Println("Fuck!")
    return
  }
  
  defer C.free(unsafe.Pointer(heap))

  for i := 0; i < 30; i++ {
    var unsafePointer = (*C.ulong)(unsafe.Pointer(uintptr(heap) + uintptr(i) * C.sizeof_ulong))
	  *unsafePointer = C.ulong(i)
  }

  for i := 0; i < 30; i++ {
    var unsafePointer = (*C.ulong)(unsafe.Pointer(uintptr(heap) + uintptr(i) * C.sizeof_ulong))
	  fmt.Println(*unsafePointer)
  }
}