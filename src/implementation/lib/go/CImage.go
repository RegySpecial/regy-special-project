package main
/*
#include <stdlib.h>
#include <stdio.h>

#if defined __cplusplus || defined c_plusplus
extern "C"
{
#endif
  typedef enum
  : unsigned char
  {
    cgo_imageColorModel_rgba,
  	cgo_imageColorModel_rgba64,
  	cgo_imageColorModel_nrgba,
  	cgo_imageColorModel_nrgba64,
  	cgo_imageColorModel_alpha,
  	cgo_imageColorModel_alpha16,
  	cgo_imageColorModel_gray,
  	cgo_imageColorModel_gray16
  }
  cgo_imageColorModel;
  
  typedef struct
  {
    char *mime;
    unsigned long *pixels;
    int width,
        height;
    cgo_imageColorModel colorModel;
  }
  cgo_image;
#if defined __cplusplus || defined c_plusplus
}
#endif
*/
import "C"
import "unsafe"
import "image/jpeg"
import "image/png"
import "image/gif"
import "image/color"
import "image"
import "fmt"
import "os"

//export cgo_png_decode
func cgo_png_decode(path *C.char) *C.cgo_image {
  file, fileError := os.Open(C.GoString(path))

  defer file.Close()

  if fileError != nil {
    fmt.Println("File opening failure: ", fileError)
    return nil
  }

  goImage, decodingError := png.Decode(file)

  if decodingError != nil {
    fmt.Println("File decoding failure: ", decodingError)
    return nil
  }

  var imageHeapPointer *C.cgo_image = (*C.cgo_image)(C.malloc(C.sizeof_cgo_image))

  if imageHeapPointer == nil {
    fmt.Println("C.cgo_image heap allocation failure!")
    return nil
  }

  (*imageHeapPointer).width = C.int(goImage.Bounds().Dx())
  (*imageHeapPointer).height = C.int(goImage.Bounds().Dy())

  switch goImage.ColorModel() {
    case color.RGBAModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_rgba
	  case color.RGBA64Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_rgba64
    case color.NRGBAModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_nrgba
	  case color.NRGBA64Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_nrgba64
    case color.AlphaModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_alpha
	  case color.Alpha16Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_alpha16
    case color.GrayModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_gray
	  case color.Gray16Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_gray16
  }

  (*imageHeapPointer).mime = C.CString("image/jpeg")

  if (*imageHeapPointer).mime == nil {
    fmt.Println("C.cgo_image.mime heap allocation failure!")

    C.free(unsafe.Pointer(imageHeapPointer))
    imageHeapPointer = nil

    return nil
  }

  var newRedGreenBlueAlpha *image.NRGBA = image.NewNRGBA(goImage.Bounds())

  var dimensionsAsSize_t C.size_t = C.size_t((*imageHeapPointer).height * (*imageHeapPointer).width)

  (*imageHeapPointer).pixels = (*C.ulong)(C.calloc(dimensionsAsSize_t, C.sizeof_ulong))

  if (*imageHeapPointer).pixels == nil {
    fmt.Println("C.cgo_image.pixels heap allocation failure!")

    C.free(unsafe.Pointer((*imageHeapPointer).mime))
    (*imageHeapPointer).mime = nil

    C.free(unsafe.Pointer(imageHeapPointer))
    imageHeapPointer = nil

    return nil
  }

  for y := C.int(0); y < (*imageHeapPointer).height; y++ {
    for x := C.int(0); x < (*imageHeapPointer).width; x++ {
      newRedGreenBlueAlpha.Set(int(x), int(y), goImage.At(int(x), int(y)))
      var pixels = (*C.uchar)(unsafe.Add(unsafe.Pointer((*imageHeapPointer).pixels), x * (*imageHeapPointer).height))
      var nrgbaPixel uint8 = newRedGreenBlueAlpha.Pix[(int(y) - goImage.Bounds().Min.Y) * newRedGreenBlueAlpha.Stride + (int(x) - goImage.Bounds().Min.X) * 4]
      *pixels = C.uchar(nrgbaPixel)
    }
  }

  return imageHeapPointer
}

//export cgo_jpeg_decode
func cgo_jpeg_decode(path *C.char) *C.cgo_image {
  file, fileError := os.Open(C.GoString(path))

  defer file.Close()

  if fileError != nil {
    fmt.Println("File opening failure: ", fileError)
    return nil
  }

  goImage, decodingError := jpeg.Decode(file)

  if decodingError != nil {
    fmt.Println("File decoding failure: ", decodingError)
    return nil
  }

  var imageHeapPointer *C.cgo_image = (*C.cgo_image)(C.malloc(C.sizeof_cgo_image))

  if imageHeapPointer == nil {
    fmt.Println("C.cgo_image heap allocation failure!")
    return nil
  }

  (*imageHeapPointer).width = C.int(goImage.Bounds().Dx())
  (*imageHeapPointer).height = C.int(goImage.Bounds().Dy())

  switch goImage.ColorModel() {
    case color.RGBAModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_rgba
	  case color.RGBA64Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_rgba64
    case color.NRGBAModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_nrgba
	  case color.NRGBA64Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_nrgba64
    case color.AlphaModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_alpha
	  case color.Alpha16Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_alpha16
    case color.GrayModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_gray
	  case color.Gray16Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_gray16
  }

  (*imageHeapPointer).mime = C.CString("image/jpeg")

  if (*imageHeapPointer).mime == nil {
    fmt.Println("C.cgo_image.mime heap allocation failure!")

    C.free(unsafe.Pointer(imageHeapPointer))
    imageHeapPointer = nil

    return nil
  }

  var newRedGreenBlueAlpha *image.NRGBA = image.NewNRGBA(goImage.Bounds())

  var dimensionsAsSize_t C.size_t = C.size_t((*imageHeapPointer).height * (*imageHeapPointer).width)

  (*imageHeapPointer).pixels = (*C.ulong)(C.calloc(dimensionsAsSize_t, C.sizeof_ulong))

  if (*imageHeapPointer).pixels == nil {
    fmt.Println("C.cgo_image.pixels heap allocation failure!")

    C.free(unsafe.Pointer((*imageHeapPointer).mime))
    (*imageHeapPointer).mime = nil

    C.free(unsafe.Pointer(imageHeapPointer))
    imageHeapPointer = nil

    return nil
  }

  for y := C.int(0); y < (*imageHeapPointer).height; y++ {
    for x := C.int(0); x < (*imageHeapPointer).width; x++ {
      newRedGreenBlueAlpha.Set(int(x), int(y), goImage.At(int(x), int(y)))
      var pixels = (*C.uchar)(unsafe.Add(unsafe.Pointer((*imageHeapPointer).pixels), x * (*imageHeapPointer).height))
      var nrgbaPixel uint8 = newRedGreenBlueAlpha.Pix[(int(y) - goImage.Bounds().Min.Y) * newRedGreenBlueAlpha.Stride + (int(x) - goImage.Bounds().Min.X) * 4]
      *pixels = C.uchar(nrgbaPixel)
    }
  }

  return imageHeapPointer
}

//export cgo_image_decode
func cgo_image_decode(path *C.char) *C.cgo_image {
  file, fileError := os.Open(C.GoString(path))

  defer file.Close()

  if fileError != nil {
    fmt.Println("File opening failure: ", fileError)
    return nil
  }

  goImage, imageMime, decodingError := image.Decode(file)

  if decodingError != nil {
    fmt.Println("File decoding failure: ", decodingError)
    return nil
  }

  var imageHeapPointer *C.cgo_image = (*C.cgo_image)(C.malloc(C.sizeof_cgo_image))

  if imageHeapPointer == nil {
    fmt.Println("C.cgo_image heap allocation failure!")
    return nil
  }

  (*imageHeapPointer).width = C.int(goImage.Bounds().Dx())
  (*imageHeapPointer).height = C.int(goImage.Bounds().Dy())

  switch goImage.ColorModel() {
    case color.RGBAModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_rgba
	  case color.RGBA64Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_rgba64
    case color.NRGBAModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_nrgba
	  case color.NRGBA64Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_nrgba64
    case color.AlphaModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_alpha
	  case color.Alpha16Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_alpha16
    case color.GrayModel:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_gray
	  case color.Gray16Model:
      (*imageHeapPointer).colorModel = C.cgo_imageColorModel_gray16
  }

  (*imageHeapPointer).mime = C.CString(imageMime)

  if (*imageHeapPointer).mime == nil {
    fmt.Println("C.cgo_image.mime heap allocation failure!")

    C.free(unsafe.Pointer(imageHeapPointer))
    imageHeapPointer = nil

    return nil
  }

  var newRedGreenBlueAlpha *image.NRGBA = image.NewNRGBA(goImage.Bounds())

  var dimensionsAsSize_t C.size_t = C.size_t((*imageHeapPointer).height * (*imageHeapPointer).width)

  (*imageHeapPointer).pixels = (*C.ulong)(C.calloc(dimensionsAsSize_t, C.sizeof_ulong))

  if (*imageHeapPointer).pixels == nil {
    fmt.Println("C.cgo_image.pixels heap allocation failure!")

    C.free(unsafe.Pointer((*imageHeapPointer).mime))
    (*imageHeapPointer).mime = nil

    C.free(unsafe.Pointer(imageHeapPointer))
    imageHeapPointer = nil

    return nil
  }

  for y := C.int(0); y < (*imageHeapPointer).height; y++ {
    for x := C.int(0); x < (*imageHeapPointer).width; x++ {
      newRedGreenBlueAlpha.Set(int(x), int(y), goImage.At(int(x), int(y)))
      var pixels = (*C.uchar)(unsafe.Add(unsafe.Pointer((*imageHeapPointer).pixels), x * (*imageHeapPointer).height))
      var nrgbaPixel uint8 = newRedGreenBlueAlpha.Pix[(int(y) - goImage.Bounds().Min.Y) * newRedGreenBlueAlpha.Stride + (int(x) - goImage.Bounds().Min.X) * 4]
      *pixels = C.uchar(nrgbaPixel)
    }
  }

  return imageHeapPointer
}

//export cgo_image_free
func cgo_image_free(imagePointer *C.cgo_image) bool {
  if (*imagePointer).pixels != nil {
    C.free(unsafe.Pointer((*imagePointer).pixels))
    (*imagePointer).pixels = nil
  }

  if (*imagePointer).mime != nil {
    C.free(unsafe.Pointer((*imagePointer).mime))
    (*imagePointer).mime = nil
  }

  if imagePointer != nil {
    C.free(unsafe.Pointer(imagePointer))
    imagePointer = nil
  }

  return (*imagePointer).pixels == nil && (*imagePointer).mime == nil && imagePointer == nil
}

//export RetrieveGifData
func RetrieveGifData(path*C.char) {
  file,err:=os.Open(C.GoString(path))
  if err!=nil{
    fmt.Println("error while loading the file")
  }
  defer file.Close()
  gifFile,errGif:=gif.DecodeAll(file)
  if errGif!=nil{
    fmt.Println("File decoding failed! ",errGif)
    return
  }
  fmt.Print(gifFile)
}

func main() {}