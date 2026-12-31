#include "../../../../../src/definition/lib/go/CImage.h"

int main(int argumentCount, char *argumentVector[])
{
  if (argumentCount != 2)
  {
    perror("Image missing!\n");
    return 1;
  }

  cgo_image *image = cgo_image_decode(argumentVector[1]);

  cgo_image *jpeg = cgo_jpeg_decode(argumentVector[1]);

  if (!image)
  {
    perror("image failure!");
    return 1;
  }

  if (!jpeg)
  {
    perror("jpg failure!");
    return 1;
  }

  printf("image MIME: %s\n", image->mime);

  for (int i = 0; i < image->height * image->width * 4; i++)
    printf("%u%c", ((unsigned char *)(image->pixels))[i], i < jpeg->height * jpeg->width * 4 - 1 ? ' ' : '\n');

  printf("jpeg MIME: %s\n", jpeg->mime);

  for (int i = 0; i < jpeg->height * jpeg->width * 4; i++)
    printf("%u%c", ((unsigned char *)(jpeg->pixels))[i], i < jpeg->height * jpeg->width * 4 - 1 ? ' ' : '\n');

  cgo_image_free(jpeg);
  cgo_image_free(image);
  return 0;
}