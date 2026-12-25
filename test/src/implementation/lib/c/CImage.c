#include "../../../../../src/definition/lib/go/CImage.h"

int main()
{
  cgo_image *image = cgo_image_decode("/usr/share/backgrounds/echo.jpg");

  if (!image)
  {
    perror("image failure!");
    return 1;
  }

  printf("image MIME: %s\n", image->mime);

  for (int i = 0; i < image->height * image->width; i++)
    printf("%ld%c", image->pixels[i], i < image->height * image->width - 1 ? ' ' : '\n');

  cgo_image_free(image);
  return 0;
}