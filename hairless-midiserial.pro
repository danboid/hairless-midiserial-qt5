#-------------------------------------------------
#
# Project created by QtCreator 2011-08-08T17:57:42
#
#-------------------------------------------------

QT       += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = hairless-midiserial
TEMPLATE = app

DEFINES +=APPNAME=\"hairless-midiserial\"

DEFINES += VERSION=\\\"0.4\\\"

# Main Program

SOURCES += \
    src/main.cpp \
    src/Bridge.cpp \
    src/BlinkenLight.cpp \
    src/ui/mainwindow.cpp \
    src/ui/aboutdialog.cpp \
    src/ui/settingsdialog.cpp

HEADERS  += \
    src/Bridge.h \
    src/Settings.h \
    src/BlinkenLight.h \
    src/ui/mainwindow.h \
    src/ui/settingsdialog.h \
    src/ui/aboutdialog.h

FORMS += src/ui/mainwindow.ui \
    src/ui/settingsdialog.ui \
    src/ui/aboutdialog.ui

INCLUDEPATH += src/

# Universal binary for OS X

macx:lessThan(QT_MAJOR_VERSION, 5) {
    CONFIG += ppc x86
}


# Static flags for windows

win32 {
  QMAKE_LFLAGS += -static -static-libgcc
}

# Icon stuff

win32 {
  RC_FILE = "images/icon.rc"
}
macx {
  ICON = "images/icon.icns"
}
# linux has no baked-in icon support, but we load a resource to use as a window icon

# qextserialport (its own .pri file lists the right sources and libraries for each platform)

CONFIG += qesp_linux_udev
include(libraries/qextserialport/src/qextserialport.pri)

# RtMidi

HEADERS +=    libraries/rtmidi/RtMidi.h \
              src/QRtMidiIn.h \

SOURCES +=    libraries/rtmidi/RtMidi.cpp \
              src/QRtMidiIn.cpp

INCLUDEPATH += libraries/rtmidi/

linux-* { # linux doesn't get picked up, not sure what else to use
  DEFINES += __LINUX_ALSA__
  CONFIG += link_pkgconfig x11
  PKGCONFIG += alsa
  LIBS += -lpthread
}
win32 {
  DEFINES += __WINDOWS_MM__
  LIBS += -lwinmm
}
macx {
    DEFINES += __MACOSX_CORE__
    LIBS += -framework \
        CoreMidi \
        -framework \
        CoreAudio \
        -framework \
        CoreFoundation
}

# Custom (non-standard) baud rates, e.g. 31250 for MIDI
HEADERS += src/CustomBaud.h
linux-* {
   SOURCES += src/CustomBaud_linux.cpp
}
win32 {
   SOURCES += src/CustomBaud_win32.cpp
}
macx {
   SOURCES += src/CustomBaud_osx.cpp
}

# PortLatency
SOURCES += src/PortLatency.cpp
HEADERS += src/PortLatency.h
linux-* {
   SOURCES += src/PortLatency_linux.cpp
}
win32 {
   SOURCES += src/PortLatency_win32.cpp
}
macx {
   SOURCES += src/PortLatency_osx.cpp
}

# Resources

RESOURCES += \
    resources.qrc
