#pragma once

#include <cstdint>
#include <string>
using std::string;
#include <memory>
using std::shared_ptr, std::make_shared;

#include <QByteArray>
#include <QObject>
#include <QSerialPort>
#include <QMutex>
#include <QTimer>

#include "vmmTypes.h"
#include "stmCommunication.h"


class SerialPortManager : public QObject {
  Q_OBJECT

public:
  SerialPortManager();
  ~SerialPortManager();

public:
  static QByteArray *constructCommand(VBAU_COMMAND_BYTES command, uint8_t *package, uint8_t size);
  void setSerialPort(string name) { serialPortName = name; }
  void setBaudRate(int baudrate) { serialPortSpeed = baudrate; }

public slots:
  void write(VBAU_COMMAND_BYTES, uint8_t *, uint8_t);
  void read(); // TODO check
  int connectTTY();
  int connectTTYSet(string tty, int baudrate);
  int disconnectTTY();

signals:
  void messageRead(QByteArray, qint64);
  void connectStatus(bool);
  void statusBarMessage(QString message);

private:
  string serialPortName;
  int serialPortSpeed;
  QSerialPort *serial = nullptr;
  QMutex *mutex = nullptr;
  int writeTimeout; // ms
};