Hairless MIDI<->Serial Bridge is the easiest way to connect serial devices (like Arduinos) to send and receive MIDI signals.

The project home page is http://projectgus.github.com/hairless-midiserial/

Please see that page for information on running and using Hairless Midiserial, and downloadable compiled versions for Windows, OS X and Linux.

# Building Hairless Bridge from source

(Note again, prebuilt versions *are available for download* at the above URL.)

Hairless uses a git submodule for the RtMidi library, so you should use `git clone --recursive URL` when cloning from Github. Alternatively, you can run `git submodule update --init` in order to fetch the submodule to an already-cloned directory.

Hairless Midiserial Bridge release 0.4 was built with Qt 4.7.3. The current code builds with Qt 6 or Qt 5 (Qt 5.6 or newer), and uses the Qt Serial Port module. It has been tested with Qt 6.4 and Qt 5.15.

On Debian/Ubuntu, the build dependencies can be installed with:

    # Qt 6
    sudo apt install qt6-base-dev qt6-base-dev-tools qt6-serialport-dev libasound2-dev libudev-dev
    # or Qt 5
    sudo apt install qtbase5-dev qtbase5-dev-tools libqt5serialport5-dev libasound2-dev libudev-dev

Then build with:

    git submodule update --init
    qmake6 hairless-midiserial.pro    # or "qmake" for Qt 5
    make

## MIDI baud rate (31250)

The serial settings include 31250 baud, the standard MIDI rate, for devices whose MIDI input is
wired to a UART at that speed (for example a USB serial adapter connected to an AVR's UART).
Most USB serial adapters (FTDI, CH340, CP210x, PL2303) support it. Qt Serial Port sets it on
Linux, macOS and Windows.

The Qt package should contain all dependencies, the graphical IDE "Qt Creator" or the program "qmake" can be used to compile the project hairless-midiserial.pro.

On Windows I recommend building with the [MingGW compiler](http://www.mingw.org/), Visual Studio has not been tested. Neither the MinGW site nor Qt's new owners Digia still distribute older MinGW builds, and MinGW 4.7 is too new for precompiled Qt 4.7.x, so it can be a bit hard to find a prebuilt combination that work. Recently I downloaded `mingw-static-4.4.5-all.7z` from [this Google Code project](https://code.google.com/p/qp-gcc/downloads/list), and can confirm that works.

(For the Windows release builds I actually [cross-build under Linux using wine, as described here](http://projectgus.com/2011/09/developing-qt-apps-for-windows-using-linux-wine/).)

# Libraries

* Serial ports are handled by Qt's own [Qt Serial Port](https://doc.qt.io/qt-6/qtserialport-index.html) module. (Earlier versions used qextserialport.)

* [The RtMidi library](https://github.com/thestk/rtmidi) is hosted on Github and is linked into the source tree as a git submodule.

RtMidi is small, so it is compiled as source files directly into Hairless Bridge, not linked as a library.

# Release builds

The official releases are static linked, so they've actually been built against Qt versions that were compiled from source, configured with `-static` for static linking.
