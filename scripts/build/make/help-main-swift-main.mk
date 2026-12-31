#@description makefile to automate the various steps of compilation for the videogame
#@author Regy Special
#@date 2026 December 31th Thursday, 21:11:03
#@license GNU General Public License to stop private corporation to not share source code

application = help/src/implementation/main/swift/application.swift
applicationDelegate = help/src/implementation/main/swift/applicationDelegate.swift
main = help/src/implementation/main/swift/main.swift
windowDelegate = help/src/implementation/main/swift/windowDelegate.swift

help-main-swift-main = build/exec/mach-o/darwin/amd64/help-main-swift-main

build-amd64-darwin-exec: $(application) $(applicationDelegate) $(main) $(windowDelegate)
	swiftc -O $(application) $(applicationDelegate) $(main) $(windowDelegate) -framework AppKit -framework AVKit -o $(help-main-swift-main)

.PHONY:
	build-amd64-darwin-exec
