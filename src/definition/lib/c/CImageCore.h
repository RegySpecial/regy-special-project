#ifndef lib_c_CImageCoreH 
#define lib_c_CImageCoreH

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
    unsigned long **pixels;
    int width,
        height;
    cgo_imageColorModel colorModel;
  }
  cgo_image;
  
  void cgo_image_allocatePixels(cgo_image *imagePointer);
#if defined __cplusplus || defined c_plusplus
}
#endif
#endif