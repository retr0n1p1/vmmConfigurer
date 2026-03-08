#pragma once

#include <array>
#include <cstdint>
#include <deque>
#include <string>
#include <vector>

#include <QObject>

#include "TFile.h"
#include "TTree.h"
#include "stmCommunication.h"

class MultiBoardRunCoordinator : public QObject {
  Q_OBJECT

public:
  explicit MultiBoardRunCoordinator(QObject *parent = nullptr);
  ~MultiBoardRunCoordinator();

signals:
  void requestSetRunState(int boardIndex, bool running);
  void requestUiSetRunState(int boardIndex, bool running);
  void statusBarMessageForBoard(int boardIndex, QString message);

public slots:
  void startRun(int runNum, QString directory, bool fileOverride, bool saveAdc);
  void stopRun();
  void receiveSlice(int boardIndex, std::vector<VmmHit> slice);

private:
  struct BoardSliceData {
    uint64_t timestamp = 0;
    std::vector<uint16_t> board;
    std::vector<uint16_t> channel;
    std::vector<bool> eventFlag;
    std::vector<bool> thrCrossed;
    std::vector<uint16_t> slice;
    std::vector<uint16_t> pdo;
    std::vector<uint16_t> tdo;
    std::vector<double> pdoMV;
    std::vector<double> tdoMV;
    std::vector<uint32_t> bcid;
  };

  bool openFile();
  void closeFile();
  QString constructFileName() const;
  bool findAvailableFileNum();
  void createTree();
  BoardSliceData convertSlice(const std::vector<VmmHit> &slice) const;
  void tryBuildCoincidentEvents();
  uint64_t getSliceTimestamp(const std::vector<VmmHit> &slice) const;
  void clearQueues();

private:
  static constexpr int kBoardCount = 3;
  static constexpr qint64 kDefaultCoincidenceWindowUs = 1000; // 1 ms for tests

  std::array<std::deque<std::vector<VmmHit>>, kBoardCount> m_sliceQueues;

  bool m_running = false;
  bool m_override = false;
  bool m_saveAdc = false;
  int m_runNum = 0;
  QString m_folder;

  qint64 m_coincidenceWindowUs = kDefaultCoincidenceWindowUs;
  uint64_t m_eventCounter = 0;

  TFile *m_outFile = nullptr;
  TTree *m_hitTree = nullptr;

  uint64_t m_eventId = 0;

  BoardSliceData m_x;
  BoardSliceData m_y;
  BoardSliceData m_z;
};
