#ifndef SETTINGS_H
#define SETTINGS_H

#include <QSettings>
#include <QSerialPort>

// Serial port settings, stored with QSettings
struct SerialSettings {
    qint32 baudRate;
    QSerialPort::DataBits dataBits;
    QSerialPort::Parity parity;
    QSerialPort::StopBits stopBits;
    QSerialPort::FlowControl flowControl;
};

// Note that main.cpp sets QCoreApplication::applicationName and such, allowing us to use a
// plain QSettings() constructor

class Settings {
public:
    static QString getLastSerialPort() { return QSettings().value("lastSerialPort", "").toString(); }
    static void setLastSerialPort(QString port) { QSettings().setValue("lastSerialPort", port); }

    static QString getLastMidiIn() { return QSettings().value("lastMidiIn", "").toString(); }
    static void setLastMidiIn(QString port) { QSettings().setValue("lastMidiIn", port); }

    static QString getLastMidiOut() { return QSettings().value("lastMidiOut", "").toString(); }
    static void setLastMidiOut(QString port) { QSettings().setValue("lastMidiOut", port); }

    static int getScrollbackSize() { return QSettings().value("scrollbackSize", 75).toInt(); }
    static void setScrollbackSize(int newSize) { QSettings().setValue("scrollbackSize", newSize); }

    static bool getDebug() { return QSettings().value("debug", false).toBool(); }
    static void setDebug(bool debug) { QSettings().setValue("debug", debug); }

    static SerialSettings getPortSettings() {
        SerialSettings result;
        QSettings settings;
        // Baud rate, data bits and flow control are stored as the same numbers that
        // qextserialport (used by earlier versions) stored, so old settings carry over.
        result.baudRate = settings.value("baudRate", 115200).toInt();
        result.dataBits = (QSerialPort::DataBits) settings.value("dataBits", (int)QSerialPort::Data8).toInt();
        result.flowControl = (QSerialPort::FlowControl) settings.value("flowControl", (int)QSerialPort::NoFlowControl).toInt();

        // Parity and stop bits were numbered differently by qextserialport (and differently
        // per platform), so they use new keys, converting any old setting the first time.
        if(settings.contains("serialParity")) {
            result.parity = (QSerialPort::Parity) settings.value("serialParity").toInt();
        } else {
            result.parity = parityFromQext(settings.value("parity", 0).toInt());
        }
        if(settings.contains("serialStopBits")) {
            result.stopBits = (QSerialPort::StopBits) settings.value("serialStopBits").toInt();
        } else {
            result.stopBits = stopBitsFromQext(settings.value("stopBits", 0).toInt());
        }
        return result;
    }

    static void setPortSettings(const SerialSettings &newSettings) {
        QSettings settings;
        settings.setValue("baudRate", (int)newSettings.baudRate);
        settings.setValue("dataBits", (int)newSettings.dataBits);
        settings.setValue("flowControl", (int)newSettings.flowControl);
        settings.setValue("serialParity", (int)newSettings.parity);
        settings.setValue("serialStopBits", (int)newSettings.stopBits);
    }

private:
    static QSerialPort::Parity parityFromQext(int value) {
        switch(value) {
        case 1: return QSerialPort::OddParity;
        case 2: return QSerialPort::EvenParity;
#ifdef Q_OS_WIN
        case 3: return QSerialPort::MarkParity;
        case 4: return QSerialPort::SpaceParity;
#else
        case 3: return QSerialPort::SpaceParity;
#endif
        default: return QSerialPort::NoParity;
        }
    }

    static QSerialPort::StopBits stopBitsFromQext(int value) {
#ifdef Q_OS_WIN
        if(value == 1) return QSerialPort::OneAndHalfStop;
        if(value == 2) return QSerialPort::TwoStop;
#else
        if(value == 1) return QSerialPort::TwoStop;
#endif
        return QSerialPort::OneStop;
    }
};


#endif // SETTINGS_H
