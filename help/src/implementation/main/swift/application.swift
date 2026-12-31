import AppKit
import AVKit

class application
{
  private var argc: Int32
  private var argv: UnsafeMutablePointer<UnsafeMutablePointer<Int8>?>
  private var nsapp: NSApplication!
  public var screen: NSScreen?

  public init(_ argc: Int32, _ argv: UnsafeMutablePointer<UnsafeMutablePointer<Int8>?>)
  {
    self.argc = argc
    self.argv = argv
    self.nsapp = NSApplication.shared
    self.screen = NSScreen.main
    self.nsapp.delegate = applicationDelegate(self)
    self.nsapp.setActivationPolicy(.regular)
    self.nsapp.applicationIconImage = NSImage(contentsOfFile: "bin/blob/image/icons/RegySpecial.ico")
    if self.nsapp.applicationIconImage == nil
    {
      print("Application image is \(self.nsapp.applicationIconImage): Not Found!")
      self.nsapp.terminate(nil)
    }
    let soundSource = URL(fileURLWithPath: "bin/blob/audio/music/co.ag/Still_so_much_Rage_-_Dark_Ambient_Music.mp3")
    let avplayer: AVPlayer = AVPlayer(url: soundSource)
    if let Error = avplayer.error
    {
      print("Failed to play AVPlayer: \(Error)")
      self.nsapp.terminate(nil)
    }
    avplayer.play()
    self.nsapp.run()
  }
}
