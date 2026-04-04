#include "multiBoardRunCoordinator.h"

#include <algorithm>
#include <cmath>

#include <QDir>

MultiBoardRunCoordinator::MultiBoardRunCoordinator(QObject *parent) : QObject(parent) {}

MultiBoardRunCoordinator::~MultiBoardRunCoordinator() { closeFile(); }

void MultiBoardRunCoordinator::startRun(int runNum, QString directory, bool fileOverride, bool saveAdc) {
  if (m_running)
    return;

  m_runNum = runNum;
  m_folder = directory;
  m_override = fileOverride;
  m_saveAdc = saveAdc;
  m_eventCounter = 0;

  clearQueues();

  if (!openFile()) {
    emit statusBarMessageForBoard(-1, "Cannot open output ROOT file for synchronized run");
    return;
  }

  m_running = true;
  for (int i = 0; i < kBoardCount; ++i) {
    emit requestSetRunState(i, true);
    emit requestUiSetRunState(i, true);
  }
}

void MultiBoardRunCoordinator::stopRun() {
  if (!m_running)
    return;

  for (int i = 0; i < kBoardCount; ++i) {
    emit requestSetRunState(i, false);
    emit requestUiSetRunState(i, false);
  }

  closeFile();
  clearQueues();
  m_running = false;
}

void MultiBoardRunCoordinator::receiveSlice(int boardIndex, std::vector<VmmHit> slice) {
  if (!m_running)
    return;
  if (boardIndex < 0 || boardIndex >= kBoardCount)
    return;
  if (slice.empty())
    return;

  m_sliceQueues[boardIndex].push_back(std::move(slice));
  tryBuildCoincidentEvents();
}

void MultiBoardRunCoordinator::tryBuildCoincidentEvents() {
  const auto windowMs = static_cast<uint64_t>(std::llround(std::max<qint64>(1, m_coincidenceWindowUs) / 1000.0));

  enum class SecondaryMatchState {
    matched,
    missed,
    waiting
  };

  auto tryMatchWithPrimary = [&](int secondaryIdx,
                                 uint64_t primaryTs,
                                 std::vector<VmmHit> &matchedSlice) -> SecondaryMatchState {
    auto &q = m_sliceQueues[secondaryIdx];

    while (!q.empty()) {
      const auto ts = getSliceTimestamp(q.front());
      if (ts + windowMs < primaryTs) {
        q.pop_front();
        continue;
      }
      break;
    }

    if (q.empty())
      return SecondaryMatchState::waiting;

    const auto ts = getSliceTimestamp(q.front());
    if (ts > primaryTs + windowMs)
      return SecondaryMatchState::missed;

    const auto dt = (ts > primaryTs) ? (ts - primaryTs) : (primaryTs - ts);
    if (dt <= windowMs) {
      matchedSlice = std::move(q.front());
      q.pop_front();
      return SecondaryMatchState::matched;
    }

    return SecondaryMatchState::waiting;
  };

  while (!m_sliceQueues[0].empty()) {
    const auto &primarySlice = m_sliceQueues[0].front();
    const uint64_t primaryTs = getSliceTimestamp(primarySlice);

    std::vector<VmmHit> matchedSecondSlice;
    std::vector<VmmHit> matchedThirdSlice;

    const auto secondState = tryMatchWithPrimary(1, primaryTs, matchedSecondSlice);
    const auto thirdState = tryMatchWithPrimary(2, primaryTs, matchedThirdSlice);

    const auto primaryData = convertSlice(primarySlice);
    const BoardSliceData emptyData;

    bool emitted = false;
    if (secondState == SecondaryMatchState::matched) {
      m_x = primaryData;
      m_y = convertSlice(matchedSecondSlice);
      m_z = emptyData;
      m_eventId = m_eventCounter++;
      if (m_hitTree)
        m_hitTree->Fill();
      emitted = true;
    }

    if (thirdState == SecondaryMatchState::matched) {
      m_x = primaryData;
      m_y = emptyData;
      m_z = convertSlice(matchedThirdSlice);
      m_eventId = m_eventCounter++;
      if (m_hitTree)
        m_hitTree->Fill();
      emitted = true;
    }

    if (emitted ||
        (secondState == SecondaryMatchState::missed && thirdState == SecondaryMatchState::missed)) {
      m_sliceQueues[0].pop_front();
      continue;
    }

    break;
  }
}

uint64_t MultiBoardRunCoordinator::getSliceTimestamp(const std::vector<VmmHit> &slice) const {
  if (slice.empty())
    return 0;
  return slice.back().timestamp;
}

MultiBoardRunCoordinator::BoardSliceData MultiBoardRunCoordinator::convertSlice(const std::vector<VmmHit> &slice) const {
  BoardSliceData out;
  if (slice.empty())
    return out;

  out.timestamp = slice.back().timestamp;
  out.board.reserve(slice.size());
  out.channel.reserve(slice.size());
  out.eventFlag.reserve(slice.size());
  out.thrCrossed.reserve(slice.size());
  out.slice.reserve(slice.size());
  out.pdo.reserve(slice.size());
  out.tdo.reserve(slice.size());
  out.pdoMV.reserve(slice.size());
  out.tdoMV.reserve(slice.size());
  out.bcid.reserve(slice.size());

  for (const auto &h : slice) {
    out.board.push_back(h.boardID);
    out.channel.push_back(h.channelID);
    out.eventFlag.push_back(h.eventFlag);
    out.thrCrossed.push_back(h.thrCrossedFlag);
    out.slice.push_back(h.slice);
    out.pdo.push_back(h.pdo);
    out.tdo.push_back(h.tdo);
    out.pdoMV.push_back(h.pdoMV);
    out.tdoMV.push_back(h.tdoMV);
    out.bcid.push_back(h.bcid);
  }

  return out;
}

bool MultiBoardRunCoordinator::findAvailableFileNum() {
  QDir directory(m_folder);
  directory.setFilter(QDir::Files | QDir::NoDotAndDotDot);
  directory.setNameFilters(QStringList("run_[0-9][0-9][0-9][0-9][0-9][0-9].root"));

  auto filelist = directory.entryInfoList();
  int maximalRunNumber = -1;
  for (const auto &f : filelist) {
    QString fileNumStr = f.fileName();
    fileNumStr.remove(0, QString("run_").size());
    fileNumStr.remove(6, QString(".root").size());
    bool status = false;
    int num = fileNumStr.toInt(&status);
    if (status && num > maximalRunNumber)
      maximalRunNumber = num;
  }

  m_runNum = maximalRunNumber + 1;
  return true;
}

QString MultiBoardRunCoordinator::constructFileName() const {
  QDir directory(m_folder);
  auto filename = QString("run_") + QString::number(m_runNum).rightJustified(6, '0') + ".root";
  return directory.absoluteFilePath(filename);
}

bool MultiBoardRunCoordinator::openFile() {
  if (m_outFile)
    closeFile();

  if (!m_override)
    findAvailableFileNum();

  auto fullpath = constructFileName();
  m_outFile = TFile::Open(fullpath.toStdString().c_str(), "recreate");
  if (!m_outFile)
    return false;

  createTree();
  emit statusBarMessageForBoard(-1, QString("Synchronized output: %1").arg(fullpath));
  return true;
}

void MultiBoardRunCoordinator::createTree() {
  if (!m_outFile)
    return;

  m_hitTree = new TTree("stm_vmm_sync", "");
  m_hitTree->SetDirectory(m_outFile);

  m_hitTree->Branch("spill", &m_eventId);

  m_hitTree->Branch("timestampx", &m_x.timestamp);
  m_hitTree->Branch("boardx", &m_x.board);
  m_hitTree->Branch("channelx", &m_x.channel);
  m_hitTree->Branch("eventFlagx", &m_x.eventFlag);
  m_hitTree->Branch("thrCrossedx", &m_x.thrCrossed);
  m_hitTree->Branch("slicex", &m_x.slice);
  m_hitTree->Branch("pdox", &m_x.pdo);
  m_hitTree->Branch("tdox", &m_x.tdo);
  m_hitTree->Branch("pdoMVx", &m_x.pdoMV);
  m_hitTree->Branch("tdoMVx", &m_x.tdoMV);
  m_hitTree->Branch("bcidx", &m_x.bcid);

  m_hitTree->Branch("timestampy", &m_y.timestamp);
  m_hitTree->Branch("boardy", &m_y.board);
  m_hitTree->Branch("channely", &m_y.channel);
  m_hitTree->Branch("eventFlagy", &m_y.eventFlag);
  m_hitTree->Branch("thrCrossedy", &m_y.thrCrossed);
  m_hitTree->Branch("slicey", &m_y.slice);
  m_hitTree->Branch("pdoy", &m_y.pdo);
  m_hitTree->Branch("tdoy", &m_y.tdo);
  m_hitTree->Branch("pdoMVy", &m_y.pdoMV);
  m_hitTree->Branch("tdoMVy", &m_y.tdoMV);
  m_hitTree->Branch("bcidy", &m_y.bcid);

  m_hitTree->Branch("timestampz", &m_z.timestamp);
  m_hitTree->Branch("boardz", &m_z.board);
  m_hitTree->Branch("channelz", &m_z.channel);
  m_hitTree->Branch("eventFlagz", &m_z.eventFlag);
  m_hitTree->Branch("thrCrossedz", &m_z.thrCrossed);
  m_hitTree->Branch("slicez", &m_z.slice);
  m_hitTree->Branch("pdoz", &m_z.pdo);
  m_hitTree->Branch("tdoz", &m_z.tdo);
  m_hitTree->Branch("pdoMVz", &m_z.pdoMV);
  m_hitTree->Branch("tdoMVz", &m_z.tdoMV);
  m_hitTree->Branch("bcidz", &m_z.bcid);
}

void MultiBoardRunCoordinator::closeFile() {
  if (!m_outFile)
    return;
  if (m_hitTree)
    m_hitTree->Write();
  m_outFile->Close();
  m_outFile = nullptr;
  m_hitTree = nullptr;
}

void MultiBoardRunCoordinator::clearQueues() {
  for (auto &q : m_sliceQueues)
    q.clear();
}
