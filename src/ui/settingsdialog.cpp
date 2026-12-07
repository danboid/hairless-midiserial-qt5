#include "settingsdialog.h"
#include "ui_settingsdialog.h"
#include "Settings.h"

static void selectByData(QComboBox *box, int dataValue) {
  for(int i = 0; i < box->count(); i++) {
      if(box->itemData(i) == dataValue) {
          box->setCurrentIndex(i);
          return;
      }
  }
}

static void populateBaudRate(QComboBox *box, int initialValue)
{
#ifdef Q_OS_UNIX
    box->addItem("50", 50);
    box->addItem("75", 75);
#endif
    box->addItem("110", 110);
#ifdef Q_OS_UNIX
    box->addItem("134", 134);
    box->addItem("150", 150);
    box->addItem("200", 200);
#endif
    box->addItem("300", 300);
    box->addItem("600", 600);
    box->addItem("1200", 1200);
#ifdef Q_OS_UNIX
    box->addItem("1800", 1800);
#endif
    box->addItem("2400", 2400);
    box->addItem("4800", 4800);
    box->addItem("9600", 9600);
#ifdef Q_OS_WIN32
    box->addItem("14400", 14400);
#endif
    box->addItem("19200", 19200);
    box->addItem("31250 (MIDI)", 31250);
    box->addItem("38400", 38400);
#ifdef Q_OS_WIN32
    box->addItem("56000", 56000);
#endif
    box->addItem("57600", 57600);
    box->addItem("115200", 115200);
#ifdef Q_OS_WIN32
    box->addItem("128000", 128000);
    box->addItem("256000", 256000);
#endif
    selectByData(box, initialValue);
}

static void populateDataBits(QComboBox *box, QSerialPort::DataBits initialValue)
{
    box->addItem("5", QSerialPort::Data5);
    box->addItem("6", QSerialPort::Data6);
    box->addItem("7", QSerialPort::Data7);
    box->addItem("8", QSerialPort::Data8);
    selectByData(box, initialValue);
}

static void populateParity(QComboBox *box, QSerialPort::Parity initialValue)
{
  box->addItem("None", QSerialPort::NoParity);
  box->addItem("Odd", QSerialPort::OddParity);
  box->addItem("Even", QSerialPort::EvenParity);
#ifdef Q_OS_WIN32
  box->addItem("Mark", QSerialPort::MarkParity);
#endif
  box->addItem("Space", QSerialPort::SpaceParity);
  selectByData(box, initialValue);
}

static void populateStopBits(QComboBox *box, QSerialPort::StopBits initialValue)
{
  box->addItem("1", QSerialPort::OneStop);
#ifdef Q_OS_WIN32
  box->addItem("1 1/2", QSerialPort::OneAndHalfStop);
#endif
  box->addItem("2", QSerialPort::TwoStop);
  selectByData(box, initialValue);
}

static void populateFlowControl(QComboBox *box, QSerialPort::FlowControl initialValue)
{
  box->addItem("None", QSerialPort::NoFlowControl);
  box->addItem("Hardware", QSerialPort::HardwareControl);
  box->addItem("XON/XOFF", QSerialPort::SoftwareControl);
  selectByData(box, initialValue);
}


SettingsDialog::SettingsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettingsDialog)
{
    ui->setupUi(this);
    ui->spn_scrollback->setValue( Settings::getScrollbackSize() );

    SerialSettings port = Settings::getPortSettings();
    populateBaudRate(ui->cmb_baud, port.baudRate);
    populateDataBits(ui->cmb_dataBits, port.dataBits);
    populateParity(ui->cmb_parity, port.parity);
    populateStopBits(ui->cmb_stop, port.stopBits);
    populateFlowControl(ui->cmb_flow, port.flowControl);

    connect(ui->btn_defaults, SIGNAL(clicked()), SLOT(resetSerialPort()));
}

SettingsDialog::~SettingsDialog()
{
    delete ui;
}

static int currentData(QComboBox *box) {
    return box->itemData(box->currentIndex()).toInt();
}

void SettingsDialog::accept()
{
    Settings::setScrollbackSize(ui->spn_scrollback->value());
    SerialSettings port;
    port.baudRate = currentData( ui->cmb_baud );
    port.dataBits = (QSerialPort::DataBits) currentData( ui->cmb_dataBits );
    port.parity = (QSerialPort::Parity) currentData( ui->cmb_parity );
    port.stopBits = (QSerialPort::StopBits) currentData( ui->cmb_stop );
    port.flowControl = (QSerialPort::FlowControl) currentData( ui->cmb_flow );
    Settings::setPortSettings(port);
    QDialog::accept();
}

void SettingsDialog::resetSerialPort()
{
    selectByData(ui->cmb_baud, 115200);
    selectByData(ui->cmb_dataBits, QSerialPort::Data8);
    selectByData(ui->cmb_parity, QSerialPort::NoParity);
    selectByData(ui->cmb_stop, QSerialPort::OneStop);
    selectByData(ui->cmb_flow, QSerialPort::NoFlowControl);
}
