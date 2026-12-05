/*
 * macOS: set arbitrary baud rates with the IOSSIOSPEED ioctl.
 */
#include "CustomBaud.h"

#include <IOKit/serial/ioss.h>
#include <sys/ioctl.h>
#include <termios.h>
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
        return false;
    default:
        return true;
    }
}

bool CustomBaud::apply(const QString &portName, int baud, QString &message)
{
    QString path = portName.startsWith('/') ? portName : "/dev/" + portName;
    int fd = open(path.toLocal8Bit().constData(), O_RDWR | O_NOCTTY | O_NONBLOCK);
    if(fd < 0) {
        message = QString("Failed to open %1 to set %2 baud: %3").arg(path).arg(baud).arg(strerror(errno));
        return false;
    }
    speed_t speed = baud;
    if(ioctl(fd, IOSSIOSPEED, &speed) < 0) {
        message = QString("Failed to set %1 to %2 baud: %3").arg(path).arg(baud).arg(strerror(errno));
        close(fd);
        return false;
    }
    message = QString("Set %1 to %2 baud").arg(path).arg(baud);
    close(fd);
    return true;
}
