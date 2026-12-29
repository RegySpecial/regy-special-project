package main

import "C"
import "image/jpeg"
import "image"
import "fmt"
import "os"

func main() {
  file, fileError := os.Open("/usr/share/backgrounds/echo.jpg")

  defer file.Close()

  if fileError != nil {
    fmt.Println("File opening failure: ", fileError)
    return
  }

  goImage, decodingError := jpeg.Decode(file)

  if decodingError != nil {
    fmt.Println("Jpeg decoding failure: ", decodingError)
    return
  }

  var newRedGreenBlueAlpha *image.NRGBA = image.NewNRGBA(goImage.Bounds())

  for y := 0; y < goImage.Bounds().Dy(); y++ {
    for x := 0; x < goImage.Bounds().Dx(); x++ {
      newRedGreenBlueAlpha.Set(int(x), int(y), goImage.At(int(x), int(y)))
    }
  }

  for i := 0; i < len(newRedGreenBlueAlpha.Pix); i++ {
    fmt.Printf("%v\n", C.uchar(newRedGreenBlueAlpha.Pix[i]));
  }
}
