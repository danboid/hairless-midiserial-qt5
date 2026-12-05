/*
 * Windows: the driver accepts any baud rate directly (via the DCB that
 * qextserialport fills in), so no rate needs special handling.
 */
#include "CustomBaud.h"

bool CustomBaud::isCustom(int)
{
    return false;
}

bool CustomBaud::apply(const QString &, int baud, QString &message)
{
    message = QString("%1 baud is set directly by the driver").arg(baud);
    return true;
}
