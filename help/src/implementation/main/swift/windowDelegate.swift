import AppKit

class windowDelegate
:
NSObject,
NSWindowDelegate
{
  public var appDelegate: applicationDelegate?

  public init(_ appDelegate: applicationDelegate)
  {
    self.appDelegate = appDelegate
  }
  
  func windowWillClose(_ a: Notification)
  {
    NSApp.terminate(nil)
  }
}
