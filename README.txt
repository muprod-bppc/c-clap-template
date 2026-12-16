c-clap-template
===============
Mini C template using GNU Make and CLAP headers to easily
make new audio plugins using CLAP (CLever Audio Plugin).

Building
--------
To build in debug mode use:

        make

To build in release mode (enables optimizations):

        MODE=release make


Installation
------------
For Linux, CLAP plugins are installed in `~/.clap'.

In MacOS, this directory would be `~/Library/Audio/Plug-Ins/CLAP' and would
require `config.mk' to be edited.
