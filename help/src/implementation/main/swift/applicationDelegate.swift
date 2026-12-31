import AppKit

class applicationDelegate
:
NSObject,
NSApplicationDelegate
{
  public var app: application?
  var win: NSWindow!
  var winDelegate: windowDelegate!

  public init(_ app: application)
  {
    self.app = app
  }

  public func applicationDidFinishLaunching(_ a: Notification)
  {
    if let screen = self.app?.screen
    {
      self.win = NSWindow(
        contentRect: CGRect(x: 0, y: 0, width: screen.frame.width, height: screen.frame.height),
        styleMask: [.titled, .closable, .miniaturizable, .resizable],
        backing: .buffered,
        defer: true,
        screen: screen
      )

      self.win.title = "Vaffanculo"
      self.win.setIsVisible(true)
      self.win.makeKeyAndOrderFront(nil)
      self.winDelegate = windowDelegate(self)
      self.win.delegate = self.winDelegate
      self.win.backgroundColor = NSColor(red: 0, green: 0, blue: 0, alpha: 1)
      
      if let imageToDraw = NSImage(contentsOfFile: "res/blob/image/backgrounds/author-4745750_1280.jpg")
      {
        print(screen.frame.width, " ", screen.frame.height)
        self.win.miniwindowImage = imageToDraw
        let imageView: NSImageView = NSImageView(image: imageToDraw)
        imageView.frame = self.win.frame
        imageView.imageAlignment = NSImageAlignment.alignCenter
        imageView.imageScaling = NSImageScaling.scaleProportionallyUpOrDown
        self.win.contentView?.addSubview(imageView)
      }
      else
      {
        print("Failed to load background image!")
        NSApp.terminate(nil)
      }

      let button: NSButton = NSButton(title: "Mortebianca", target: nil, action: nil)
      button.isBordered = true
      button.bezelColor = NSColor(red: 1, green: 0, blue: 0, alpha: 1)

      let buttonCell = NSButtonCell(textCell: "Mortebianca")
      button.cell = buttonCell
      buttonCell.backgroundColor = NSColor(red: 0, green: 0, blue: 1, alpha: 1)
      
      button.alignment = .center
      button.font = NSFont(name: "phosphate", size: 10)
      button.setButtonType(.onOff)

      self.win.contentView?.addSubview(button)
    }
    else
    {
      print("Failed to get screen")
      NSApp.terminate(nil)
    }
  }
}
