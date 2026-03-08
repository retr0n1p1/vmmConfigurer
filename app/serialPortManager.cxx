#include "serialPortManager.h"
#include <QDateTime>
#include <chrono>

// TODO remove
void printBool(uint8_t byte) {
  printf(" ");
  for (auto bit = 0; bit < 8; bit++) {
    printf("%d", ((byte >> 7 - bit) & 0x1) ? 1 : 0);
  }
}

SerialPortManager::SerialPortManager() : writeTimeout(100),
                                         serial(new QSerialPort(this)),
                                         mutex(new QMutex()){
  serialPortName = "/dev/ttyUSB0";
  serialPortSpeed = 4000000;
  QObject::connect(serial, &QSerialPort::readyRead, this, &SerialPortManager::read);
}
SerialPortManager::~SerialPortManager() {
  disconnect();
}

QByteArray *SerialPortManager::constructCommand(VBAU_COMMAND_BYTES command, uint8_t *package, uint8_t size) {
  constexpr int sendSize = 220; // bytes //TODO move to variable ?
  auto outMessage = new QByteArray();
  outMessage->append(VBAU_COMMAND_BYTES::start_package_serial);
  outMessage->append(command);
  outMessage->append(reinterpret_cast<char *>(package), size);
  for (auto i = 0; i < sendSize - size - 3; i++)
    outMessage->append(char(0));
  outMessage->append(VBAU_COMMAND_BYTES::end_package_serial);
  return outMessage;
}

int SerialPortManager::connectTTY() {
  // Disconnect, just to be sure
  if (serial->isOpen())
    serial->close();

  serial->setPortName(serialPortName.c_str());
  serial->setBaudRate(serialPortSpeed);
  serial->setDataBits(QSerialPort::Data8);
  serial->open(QIODevice::ReadWrite);

  if (!serial->isOpen())
    fprintf(stderr, "Port not open...\n");

  emit connectStatus(serial->isOpen());
  return serial->isOpen();
}
int SerialPortManager::disconnectTTY() {
  if (serial->isOpen())
    serial->close();
  if (serial->isOpen())
    fprintf(stderr, "Port not closed...\n");

  emit connectStatus(serial->isOpen());
  return !serial->isOpen();
}
int SerialPortManager::connectTTYSet(std::string tty, int baudrate) {
  setSerialPort(tty);
  setBaudRate(baudrate);
  return connectTTY();
}

void SerialPortManager::write(VBAU_COMMAND_BYTES command, uint8_t *dataIn, uint8_t size) {
  if (!serial->isOpen()) {
    fprintf(stderr, "Cannot write to closed port...\n");
    return;
  }
  // not mutex->lock(), since unlock by timer cannot be passed since timer works in the same thread
  mutex->try_lock_for(std::chrono::milliseconds(1000));
  auto package = constructCommand(command, dataIn, size);
#if 1
  printf("To send %d bytes:", package->size());
  for (auto i = 0; i < package->size(); i++)
    printf(" 0x%02x", static_cast<uint8_t>(package->at(i)));
  // printf(" %c", static_cast<uint8_t>(package->at(i)));
  // printf(" %d", static_cast<uint8_t>(package->at(i)));
  // printBool(static_cast<uint8_t>(package->at(i)));
  printf("\n");
#endif
  auto nWritten = serial->write(*package);
  if (nWritten != package->size()) {
    printf("Not full package written to the port...\n");
    auto fullSize = package->size();
    while (nWritten != fullSize) {
      package->erase(package->begin(), package->begin() + nWritten);
      nWritten += serial->write(*package);
    }
  }
  // printf("Bytes written %d / to write %d\n", nWritten, serial->bytesToWrite());
  serial->flush();
}

void SerialPortManager::read() {
  auto responseData = serial->readAll();
  auto currTime = QDateTime::currentMSecsSinceEpoch();

  emit messageRead(responseData, currTime);
}