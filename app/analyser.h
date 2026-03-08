#pragma once

#include <cstdint>
#include <string>
using std::string;
#include <memory>
using std::shared_ptr, std::make_shared;
#include <vector>
using std::vector;

#include <QByteArray>
#include <QMutex>
#include <QObject>

#include "stmCommunication.h"

class Analyser : public QObject {
  Q_OBJECT

public:
  Analyser();
  ~Analyser();

private:
  void parse();
  void splitToSlices();
  void sendSlice();

  // public:

signals:
  void writeSlice(vector<VmmHit>);
  void writeSlices(vector<vector<VmmHit>>);
  void writeAdc(vector<AdcCount>);
  void statusBarMessage(QString message);

public slots:
  void read(QByteArray, qint64);
  void sendSliceLocked();
  void sendAdcCounts();

private:
  QMutex *mutex = nullptr;
  QByteArray *unparsedData = nullptr;
  qint64 lastReadTime;

  vector<VmmHit> vmmHits;
  vector<VmmHit> currentSlice;
  vector<AdcCount> adcCounts;
};