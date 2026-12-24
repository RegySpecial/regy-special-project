package main
/*
#include <stdlib.h>
typedef struct
{
  int id;
  unsigned long *data;
  unsigned long size;
}
user;
*/
import "C"
import "unsafe"
import "fmt"

func main() {
  var user *C.user = (*C.user)(C.malloc(C.sizeof_user))

  (*user).id = 0

  (*user).size = 30

  (*user).data = (*C.ulong)(C.calloc((*user).size, C.sizeof_ulong))

  var userData = unsafe.Pointer((*user).data)

  if (*user).data == nil {
    fmt.Println("Fuck!")
    return
  }

  for i := 0; i < 30; i++ {
    var unsafePointer = (*C.ulong)(unsafe.Add(userData, i * C.sizeof_ulong))
	  *unsafePointer = C.ulong(i)
  }

  for i := 0; i < 30; i++ {
    var unsafePointer = (*C.ulong)(unsafe.Add(userData, i * C.sizeof_ulong))
	  fmt.Println(*unsafePointer)
  }

  C.free(unsafe.Pointer((*user).data))
  (*user).data = nil

  C.free(unsafe.Pointer(user))
  user = nil
}