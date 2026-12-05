/*
 * Linux: set arbitrary baud rates with the termios2 struct and BOTHER flag.
 *
 * This file deliberately doesn't include <termios.h> (directly or via Qt
 * serial headers), because glibc's struct termios clashes with the kernel's
 * definitions in <asm/termbits.h>.
 */
#include "CustomBaud.h"

#include <asm/termbits.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

bool CustomBaud::isCustom(int baud)
{
    switch(baud) {
    case 50: case 75: case 110: case 134: case 150: case 200: case 300:
    case 600: case 1200: case 1800: case 2400: case 4800: case 9600:
    case 19200: case 38400: case 57600: case 115200: case 230400:
    case 460800: case 500000: case 576000: case 921600: case 1000000:
    case 1152000: case 1500000: case 2000000: case 2500000: case 3000000:
    case 3500000: case 4000000:
        return false;
    default:
        return true;
    }
}

bool CustomBaud::apply(const QString &portName, int baud, QString &message)
{
#if defined(TCGETS2) && defined(BOTHER)
    QString path = portName.startsWith('/') ? portName : "/dev/" + portName;
    int fd = open(path.toLocal8Bit().constData(), O_RDWR | O_NOCTTY | O_NONBLOCK);
    if(fd < 0) {
        message = QString("Failed to open %1 to set %2 baud: %3").arg(path).arg(baud).arg(strerror(errno));
        return false;
    }

    struct termios2 tio;
    if(ioctl(fd, TCGETS2, &tio) < 0) {
        message = QString("Failed to read settings of %1: %2").arg(path).arg(strerror(errno));
        close(fd);
        return false;
    }
    tio.c_cflag &= ~(CBAUD | (CBAUD << IBSHIFT));
    tio.c_cflag |= BOTHER | (BOTHER << IBSHIFT);
    tio.c_ispeed = baud;
    tio.c_ospeed = baud;
    if(ioctl(fd, TCSETS2, &tio) < 0) {
        message = QString("Failed to set %1 to %2 baud: %3").arg(path).arg(baud).arg(strerror(errno));
        close(fd);
        return false;
    }

    // Read back what the driver actually chose (it may round to the nearest rate it supports)
    if(ioctl(fd, TCGETS2, &tio) == 0 && tio.c_ospeed != (unsigned)baud) {
        message = QString("Set %1 to %2 baud (driver reports %3 baud)").arg(path).arg(baud).arg(tio.c_ospeed);
    } else {
        message = QString("Set %1 to %2 baud").arg(path).arg(baud);
    }
    close(fd); // settings belong to the device, so they stay while the port is open elsewhere
    return true;
#else
    Q_UNUSED(portName);
    message = QString("%1 baud is not supported on this platform").arg(baud);
    return false;
#endif
}
