package main
/*
#include <stdlib.h>
#include <stdio.h>

typedef enum
: unsigned char
{
  cgo_imageColorModel_rgba
	cgo_imageColorModel_rgba64
	cgo_imageColorModel_nrgba
	cgo_imageColorModel_nrgba64
	cgo_imageColorModel_alpha
	cgo_imageColorModel_alpha16
	cgo_imageColorModel_gray
	cgo_imageColorModel_gray16
}
cgo_imageColorModel;

typedef struct
{
  char *mime;
  unsigned long **pixels;
  int width,
      height;
  cgo_imageColorModel colorModel;
}
cgo_image;

void cgo_image_allocatePixels(cgo_image *imagePointer);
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
func cgo_image_decode(path *C.Char) *C.cgo_image {
  file, fileError := os.Open(C.GoString(path))

  defer file.Close()

  if fileError != nil
  {
    fmt.Printerr("File opening failure: ", fileError)
    return nil
  }

  goImage, imageMime, decodingError := image.Decode(file)

  if decodingError != nil
  {
    fmt.Printerr("File decoding failure: ", decodingError)
    return nil
  }

  var imageWidth, imageHeight int = goImage.Bounds().Max.X, goImage.Bounds().Max.y

  var newRedGreenBlueAlpha image.NRGBA = image.NewNRGBA(goImage)

  for y := 0; y < imageHeight; y++
  {
    var imagePixels_unsafePointer = unsafe.Pointer(imageHeapPointer.pixels)
    *(uintptr(imagePixels_unsafePointer) + y) = C.calloc(imageWidth, C.sizeof_unsigned_long)
    for x := 0; x < imageWidth; x++
    {
      *(*(imageHeapPointer.pixels + y) + x) = 
    }
  }

  var imageHeapPointer *C.cgo_image = C.malloc(C.sizeof_cgo_image)

  if imageHeapPointer == nil
  {
    fmt.Printerr("C.cgo_image heap allocation failure!")
    return nil
  }

  defer
  {
    C.free(unsafe.Pointer(imageHeapPointer))
    imageHeapPointer = nil
  }

  imageHeapPointer.pixels = C.calloc(imageHeight, imageWidth)

  if imageHeapPointer.pixels == nil
  {
    fmt.Printerr("C.cgo_image.pixels heap allocation failure!")
    return nil
  }

  for y := 0; y < imageHeight; y++
  {
    *(imageHeapPointer.pixels + y) = C.calloc(imageWidth, C.sizeof_unsigned_long)
    for x := 0; x < imageWidth; x++
    {
      *(*(imageHeapPointer.pixels + y) + x) = 
    }
  }
}

//export cgo_image_free
func cgo_image_free(cgo_image *C.image) {
  if cgo_image != nil
  {
    C.free(unsafe.Pointer(cgo_image))
    cgo_image = nil
  }
}

//export RetrieveImageData
func RetrieveImageData(path*C.char)(width,height int,mime,data*C.char)
{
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
func CleanImageData(data*C.char)
{
  if data!=nil{
    C.free(unsafe.Pointer(data))
    data=nil
  }
}

//export RetrieveDataFromJpegImage
func RetrieveDataFromJpegImage(path*C.char)(width,height int,data*C.char)
{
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
func RetrieveDataFromPngImage(path*C.char)(width int,height int,data*C.char)
{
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
func RetrieveGifData(path*C.char)
{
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

func main()
{}