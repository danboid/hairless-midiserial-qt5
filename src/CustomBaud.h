#ifndef CUSTOMBAUD_H
#define CUSTOMBAUD_H

/*
 * Support for serial baud rates that the platform's standard serial API
 * (and so qextserialport) can't set directly, such as the MIDI rate of 31250.
 *
 * On Linux and macOS, the port is opened by qextserialport at a standard
 * placeholder rate, and then CustomBaud::apply() sets the real rate using a
 * platform-specific ioctl (termios2/BOTHER on Linux, IOSSIOSPEED on macOS).
 *
 * On Windows any rate can be passed straight to the driver, so no rate is
 * custom and apply() is never needed.
 */

#include <QString>

#define BAUD_MIDI 31250

namespace CustomBaud {
    // True if 'baud' can't be set via qextserialport on this platform
    bool isCustom(int baud);

    // Set the port to 'baud'. Call after the port has been opened. On success
    // 'message' describes the rate the driver reports, on failure the error.
    bool apply(const QString &portName, int baud, QString &message);
}

#endif // CUSTOMBAUD_H
