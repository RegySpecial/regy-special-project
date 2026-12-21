#include "../../../definition/lib/c/CImageCore.h"

void cgo_image_allocatePixels(cgo_image *imagePointer)
{
  for (unsigned long y = 0; y < imagePointer->height; y++)
  {
    imagePointer->pixels[y] = calloc(imagePointer->width, sizeof **imagePointer->pixels);
    for (unsigned long x = 0; x < imagePointer->width; x++)
    {
      imagePointer->pixels[y][x] = 0;
    }
  }
}