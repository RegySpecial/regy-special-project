package main
/*
#include <stdlib.h>
#include <stdio.h>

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

static void cgo_image_allocate(cgo_image *imagePointer)
{
  
}
*/
import "C"
import "unsafe"
import "image/jpeg"
import "image/png"
import "image/gif"
import "image"
import "fmt"
import "os"

//export cgo_image_decode
func cgo_image_decode(path *C.char) *C.cgo_image {
  file, fileError := os.Open(C.GoString(path))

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

  (*imageHeapPointer).mime = C.CString(imageMime)

  if (*imageHeapPointer).mime == nil {
    fmt.Println("C.cgo_image.mime heap allocation failure!")
    C.free(unsafe.Pointer(imageHeapPointer))
    imageHeapPointer = nil
    return nil
  }

  if (*imageHeapPointer).pixels == nil {
    fmt.Println("C.cgo_image.pixels heap allocation failure!")
    C.free(unsafe.Pointer((*imageHeapPointer).mime))
    (*imageHeapPointer).mime = nil
    C.free(unsafe.Pointer(imageHeapPointer))
    imageHeapPointer = nil
    return nil
  }

  var newRedGreenBlueAlpha *image.NRGBA = image.NewNRGBA(goImage.Bounds())

  (*imageHeapPointer).pixels = (*C.ulong)(C.calloc((*imageHeapPointer).height * (*imageHeapPointer).width, C.sizeof_ulong))

  if (*imageHeapPointer).pixels == nil {
    fmt.Println("C.cgo_image.pixels heap allocation failure!")
    C.free(unsafe.Pointer(imageHeapPointer))
    imageHeapPointer = nil
    return nil
  }

  for y := C.int(0); y < (*imageHeapPointer).height; y++ {
    for x := C.int(0); x < (*imageHeapPointer).width; x++ {
      newRedGreenBlueAlpha.Set(int(x), int(y), goImage.At(int(x), int(y)))
      var pixels = (*C.ulong)(unsafe.Add(unsafe.Pointer((*imageHeapPointer).pixels), C.sizeof_ulong * x * (*imageHeapPointer).height))
      *pixels = newRedGreenBlueAlpha.Pix[int(y * (*imageHeapPointer).height + x)]
    }
  }

  file.Close()
  file = nil

  return imageHeapPointer
}

//export cgo_image_free
func cgo_image_free(imagePointer *C.cgo_image) {
  if (*imagePointer).pixels != nil {
    C.free(unsafe.Pointer((*imagePointer).pixels))
    (*imagePointer).pixels = nil
  }

  if imagePointer != nil {
    C.free(unsafe.Pointer(imagePointer))
    imagePointer = nil
  }
}

//export RetrieveImageData
func RetrieveImageData(path*C.char)(width,height int,mime,data*C.char) {
  file,err:=os.Open(C.GoString(path))
  if err!=nil{
    fmt.Println("error while loading the file")
    return 0,0,nil,nil
  }
  defer file.Close()
  imgFile,imgType,imgError:=image.Decode(file)
  if imgError != nil{
    fmt.Println("File decoding failed!")
    return 0,0,nil,nil
  }
  var ImageSize int=imgFile.Bounds().Max.X*imgFile.Bounds().Max.Y*4
  ImageData:=C.malloc(C.size_t(ImageSize))
  if ImageData==nil{
    fmt.Println("Heap allocation failed");
    return 0,0,nil,nil
  }
  copyData:=(*[1 << 30]byte)(unsafe.Pointer(ImageData))[:ImageSize:ImageSize]
  nrgba:=image.NewNRGBA(imgFile.Bounds())
  for y:=0;y<imgFile.Bounds().Dy();y++{
    for x:=0;x<imgFile.Bounds().Dx();x++{
      nrgba.Set(x,y,imgFile.At(x,y))
    }
  }
  copy(copyData,nrgba.Pix)
  return imgFile.Bounds().Max.X,imgFile.Bounds().Max.Y,C.CString(imgType),(*C.char)(ImageData)
}

//export CleanImageData
func CleanImageData(data*C.char) {
  if data!=nil{
    C.free(unsafe.Pointer(data))
    data=nil
  }
}

//export RetrieveDataFromJpegImage
func RetrieveDataFromJpegImage(path*C.char)(width,height int,data*C.char) {
  file,err:=os.Open(C.GoString(path))
  if err!=nil{
    fmt.Println("error while loading the file")
    return 0,0,nil
  }
  defer file.Close()

  jpegFile,errJpeg:=jpeg.Decode(file)
  if errJpeg!=nil{
    fmt.Println("File decoding failed! ",errJpeg)
    return 0,0,nil
  }

  var ImageSize int=jpegFile.Bounds().Dx()*jpegFile.Bounds().Dy()*4
  ImageData:=C.malloc(C.size_t(ImageSize))
  if ImageData==nil{
    fmt.Println("Heap allocation failed");
    return 0,0,nil
  }
  copyData:=(*[1<<30]byte)(unsafe.Pointer(ImageData))[:ImageSize:ImageSize]
  nrgba:=image.NewNRGBA(jpegFile.Bounds())
  for y:=0;y<jpegFile.Bounds().Dy();y++{
    for x:=0;x<jpegFile.Bounds().Dx();x++{
      nrgba.Set(x,y,jpegFile.At(x,y))
    }
  }
  copy(copyData,nrgba.Pix)
  return jpegFile.Bounds().Dx(),jpegFile.Bounds().Dy(),(*C.char)(ImageData)
}
//export RetrieveDataFromPngImage
func RetrieveDataFromPngImage(path*C.char)(width int,height int,data*C.char) {
  file,err:=os.Open(C.GoString(path))
  if err!=nil{
    fmt.Println("error while loading the file")
    return 0,0,nil
  }
  defer file.Close()
  
  pngFile,errPng:=png.Decode(file)
  if errPng!=nil{
    fmt.Println("File decoding failed!")
    return 0,0,nil
  }

  var ImageSize int=pngFile.Bounds().Dx()*pngFile.Bounds().Dy()*4
  ImageData:=C.malloc(C.size_t(ImageSize))
  if ImageData==nil{
    fmt.Println("Heap allocation failed");
    return 0,0,nil
  }

  copyData:=(*[1<<30]byte)(unsafe.Pointer(ImageData))[:ImageSize:ImageSize]
  nrgba:=image.NewNRGBA(pngFile.Bounds())
  for y:=0;y<pngFile.Bounds().Dy();y++{
    for x:=0;x<pngFile.Bounds().Dx();x++{
      nrgba.Set(x,y,pngFile.At(x,y))
    }
  }
  copy(copyData,nrgba.Pix)
  return pngFile.Bounds().Max.X-pngFile.Bounds().Min.X,pngFile.Bounds().Max.Y-pngFile.Bounds().Min.Y,(*C.char)(ImageData)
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