#pragma once

#include <cstdint>
#include <string>
using std::string;

#include <QByteArray>
#include <QMutex>
#include <QObject>

#include "stmCommunication.h"
#include "vmmConfig.h"
#include "vmmTypes.h"
#include "configurationJson.h"

class ConfigurationManager : public QObject {
  Q_OBJECT

public:
  ConfigurationManager();
  ~ConfigurationManager();

public:
  vmmConfig *getConfig() const { return config; }
  void constructDefaultConfig();

signals:
  void writeToSerial(VBAU_COMMAND_BYTES, uint8_t *, uint8_t) const;
  void sendConfig(vmmConfig);
  void statusBarMessage(QString message);

public slots:
  void writeConfigToSerial(vmmConfig);
  void resendLastConfig();
  void resendHardReset() const;
  void returnConfig();
  void controlRun(bool start = false) const;
  void controlPulser(uint32_t period = 0) const;
  void controlStressTest(bool start = false) const;
  void controlAdcMonitor(bool start = false) const;
  void saveToJson(string filename, vmmConfig config) const;
  void loadFromJson(string filename);

private:
  vmmConfig *config = nullptr;
  QMutex *mutex = nullptr;
};