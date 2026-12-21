# godot-vsrg

Decided to try and start on a Godot vertical scrolling rhythm game written with Godot and C++ so I can learn about how the two work together, and also learn how to work with C++ in a much more complex build system. I learned a lot but the struggle with the build system took so long that I could barely get any features in. There's some basic note parsing and that's it.

This project uses the Godot++ template, which provides a lot of tooling to streamline the process of building and debugging.

# Running

You can download the windows executable inside the releases folder.

# Building

Build the project by running `python tools/compile_release_build.py`. You'll need to have python installed and SCons installed through pip, along with a C++ compiler (from what I understand it uses whatever compiler SCons auto detects so you'll probably have to consult SCons docs if it doesn't work).
