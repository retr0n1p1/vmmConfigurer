#pragma once

#include <cstdint>
#include <string>
using std::string;
#include <memory>
using std::shared_ptr, std::make_shared;
#include <vector>
using std::vector;
#include <map>
using std::map;
#include <utility>
using std::pair, std::make_pair;
#include <set>
using std::set;

#include <QByteArray>
#include <QTimer>
#include <QObject>

#include "stmCommunication.h"
#include "vmmConfig.h"
#include "vmmTypes.h"

#include "TGraph.h"
#include "TGraphErrors.h"
#include "TF1.h"
#include "TH1F.h"

class RunPreparationManager : public QObject {
  Q_OBJECT
private:
  enum RunPrepStepType : int { disabled = -1,
                               start,
                               pulserDAC,
                               thrDac,
                               baselines,
                               chanTrim,
                               analysis,
                               finish };

public:
  RunPreparationManager();
  ~RunPreparationManager();
  void nextRunPrepStep();

private:
  bool pulserDacStep(bool justStarted = true);
  bool thrDacStep(bool justStarted = true);
  bool baselineStep(bool justStarted = true);
  bool channelTrimStep(bool justStarted = true);
  bool analyseStep();
  void finishRunPrep();
  pair<double, double> getMeanValue() const;
  static pair<double, double> getMeanValue(vector<double>);
  void saveAllGraphsToFile(); // Save all existing graph to output file

signals:
  void startAdcMonitor(bool); // TODO
  void sendConfig(vmmConfig); // TODO
  void prepareRun();          // TODO
  void startRun(bool);
  void setRunPrepFile(int, string, bool);
  void saveADCToFile(bool);
  void runPrepFinished();
  bool openRunPrepFile();
  void closeRun();
  void returnConfigToMain(vmmConfig);
  void saveRootObjToFile(TObject *obj);
  void statusBarMessage(QString message);
  void writeTrees();

public slots:
  void startRunPrep(int, vmmConfig);
  void updAdcNum(vector<AdcCount>);

private:
  static constexpr int defaultThr = 300; ///< Global threshold used during baseline & trim steps
  static constexpr double thrfCValue = 3; ///< Default value of fC for the threshold after selection
  static constexpr double nSigmasToIgnore = 3; ///< Ignore channels if its baseline out of this number of sigmas


  QByteArray *unparsedData = nullptr;
  qint64 lastReadTime;
  QTimer *nextStepDelayTimer = nullptr;
  static constexpr qint64 nextStepDelayMS = 1000;

  vector<VmmHit> vmmHits;
  vector<VmmHit> currentSlice;
  vector<AdcCount> adcCounts;

  vmmConfig prevConfig;
  long adcCountRunPrepLimit = 0;

  RunPrepStepType runPrepStep = RunPrepStepType::disabled;
  int runPrepValue = 0;
  int runPrepChannel = 0;
  int nADCCountsRequired = 0;

  /// Channels not used for trim / threshold selection
  set<int> ignoredChannels;

  map<int, pair<double, double>> vBaselinesADC, vPulserDacADC, vThrDacADC;
  map<pair<int, int>, pair<double, double>> vTrimsADC;

  TGraphErrors *gBaselines = nullptr;
  TGraphErrors *gPulserDac = nullptr;
  TGraphErrors *gThrDac = nullptr;
  map<int, TGraphErrors *> gTrims = {};
  TGraphErrors *gThrEuqalized = nullptr;
  TGraph *gTrimsSelected = nullptr;
  TGraph *gThrRMS = nullptr;
};