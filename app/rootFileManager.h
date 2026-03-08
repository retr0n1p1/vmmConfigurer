#pragma once

#include <cstdint>
#include <string>
using std::string;
#include <memory>
using std::shared_ptr, std::make_shared;
#include <vector>
using std::vector;

#include "TBranch.h"
#include "TFile.h"
#include "TTree.h"

#include <QDir>
#include <QMutex>
#include <QObject>

#include "stmCommunication.h"
#include "vmmConfig.h"
#include "vmmTypes.h"
#include "version.h"

class RootFileManager : public QObject {
  Q_OBJECT

public:
  RootFileManager();
  ~RootFileManager();

private:
  bool openFile(QString basename = "run", bool saveHits = true);
  bool closeFile();
  void nullifyPointers();
  bool findAvailableFileNum(QString startWith = "run");
  QString constructFileName(QString startWith = "run");
  void createConfigTree();
  void fillConfigTree();

  // public:

signals:
  void runPrepared(bool);
  void runFinished(bool);
  void sendAllData();
  void updFileNum(int);
  void statusBarMessage(QString message);

public slots:
  void setOutFile(int num, string directory, bool fileOverride) {
    this->filenum = num;
    this->folder = directory;
    this->override = fileOverride;
  }
  void saveADCToFile(bool doSave = false) { saveADC = doSave; }
  void prepareRun();
  void closeRun();
  void writeTrees();
  void writeSlice(vector<VmmHit>);
  void writeSlices(vector<vector<VmmHit>>);
  void writeAdc(vector<AdcCount>);
  void receiveConfig(vmmConfig);
  void saveToFile(TObject *obj);
  bool openRunPrepFile();

private:
  // Number of digits in output file name
  const int nSymbolsRunName = 6;
  // Add extension as global parameter
  const string extension = ".root";

  QMutex *mutex = nullptr;

  int filenum;
  string folder;
  bool override;
  vmmConfig *lastSentConfig = nullptr;
  
  TFile *outFile = nullptr;
  
  // Tree for configuration
  TTree *configTree = nullptr;

  // Tree for hit tree
  TTree *hitTree = nullptr;
  TBranch *hitTreeTimestampBranch = nullptr;
  TBranch *hitTreeBoardIDBranch = nullptr;
  TBranch *hitTreeChannelIDBranch = nullptr;
  TBranch *hitTreeEventFlagBranch = nullptr;
  TBranch *hitTreeThrCrossedBranch = nullptr;
  TBranch *hitTreeSliceBranch = nullptr;
  TBranch *hitTreePdoBranch = nullptr;
  TBranch *hitTreeTdoBranch = nullptr;
  TBranch *hitTreePdoMVBranch = nullptr;
  TBranch *hitTreeTdoMVBranch = nullptr;
  TBranch *hitTreeBcidBranch = nullptr;
  uint64_t hitTreeTimestamp;
  vector<uint16_t> *hitTreeBoardIDV = nullptr;
  vector<uint16_t> *hitTreeChannelIDV = nullptr;
  vector<bool> *hitTreeEventFlagV = nullptr;
  vector<bool> *hitTreeThrCrossedV = nullptr;
  vector<uint16_t> *hitTreeSliceV = nullptr;
  vector<uint16_t> *hitTreePdoV = nullptr;
  vector<uint16_t> *hitTreeTdoV = nullptr;
  vector<double> *hitTreePdoMVV = nullptr;
  vector<double> *hitTreeTdoMVV = nullptr;
  vector<uint32_t> *hitTreeBcidV = nullptr;

  // Tree for ADC counts
  bool saveADC;
  TTree *adcTree = nullptr;
  TBranch *adcTreeTimestampBranch = nullptr;
  TBranch *adcTreeCountBranch = nullptr;
  TBranch *adcTreeValueBranch = nullptr;
  uint64_t adcTreeTimestamp;
  uint16_t adcTreeCount;
  double adcTreeValue;

  // Configuration
  uint64_t conf_previous_hit_entry;
  uint64_t conf_previous_adc_entry;
  uint16_t conf_global_reg_sp;
  uint16_t conf_global_reg_sdp;
  uint16_t conf_global_reg_sbmx;
  uint16_t conf_global_reg_sbft;
  uint16_t conf_global_reg_sbfp;
  uint16_t conf_global_reg_sbfm;
  uint16_t conf_global_reg_slg;
  uint16_t conf_global_reg_sm;
  uint16_t conf_global_reg_scmx;
  uint16_t conf_global_reg_sfa;
  uint16_t conf_global_reg_sfam;
  uint16_t conf_global_reg_st;
  uint16_t conf_global_reg_sfm;
  uint16_t conf_global_reg_sg;
  uint16_t conf_global_reg_sng;
  uint16_t conf_global_reg_stot;
  uint16_t conf_global_reg_sttt;
  uint16_t conf_global_reg_ssh;
  uint16_t conf_global_reg_stc;
  uint16_t conf_global_reg_sdt;
  uint16_t conf_global_reg_sdp10;
  uint16_t conf_global_reg_sc10b;
  uint16_t conf_global_reg_sc8b;
  uint16_t conf_global_reg_sc6b;
  uint16_t conf_global_reg_s8b;
  uint16_t conf_global_reg_s6b;
  uint16_t conf_global_reg_s10b;
  uint16_t conf_global_reg_sdcks;
  uint16_t conf_global_reg_sdcka;
  uint16_t conf_global_reg_sdck6b;
  uint16_t conf_global_reg_sdrv;
  uint16_t conf_global_reg_stpp;
  uint16_t conf_global_reg_reserved;
  uint16_t conf_global_reg_slvs;
  uint16_t conf_global_reg_s32;
  uint16_t conf_global_reg_stcr;
  uint16_t conf_global_reg_ssart;
  uint16_t conf_global_reg_srec;
  uint16_t conf_global_reg_stlc;
  uint16_t conf_global_reg_sbip;
  uint16_t conf_global_reg_srat;
  uint16_t conf_global_reg_sfrst;
  uint16_t conf_global_reg_slvsbc;
  uint16_t conf_global_reg_slvstp;
  uint16_t conf_global_reg_slvstk;
  uint16_t conf_global_reg_slvsdt;
  uint16_t conf_global_reg_slvsart;
  uint16_t conf_global_reg_slvstki;
  uint16_t conf_global_reg_slvsena;
  uint16_t conf_global_reg_slvs6b;
  uint16_t conf_global_reg_sL0enaV;
  uint16_t conf_global_reg_slh;
  uint16_t conf_global_reg_slxh;
  uint16_t conf_global_reg_stgc;
  uint16_t conf_global_reg_nskipm_i;
  uint16_t conf_global_reg_sL0cktest;
  uint16_t conf_global_reg_sL0dckinv;
  uint16_t conf_global_reg_sL0ckinv;
  uint16_t conf_global_reg_sL0ena;
  uint16_t conf_global_reg_truncate_i;
  uint16_t conf_global_reg_nskip_i;
  uint16_t conf_global_reg_window_i;
  uint16_t conf_global_reg_rollover_i;
  uint16_t conf_global_reg_l0offset_i;
  uint16_t conf_global_reg_offset_i;
  vector<uint16_t> *conf_channel_reg_sc = nullptr;
  vector<uint16_t> *conf_channel_reg_sl = nullptr;
  vector<uint16_t> *conf_channel_reg_st = nullptr;
  vector<uint16_t> *conf_channel_reg_sth = nullptr;
  vector<uint16_t> *conf_channel_reg_sm = nullptr;
  vector<uint16_t> *conf_channel_reg_smx = nullptr;
  vector<uint16_t> *conf_channel_reg_sd = nullptr;
  vector<uint16_t> *conf_channel_reg_sz10b = nullptr;
  vector<uint16_t> *conf_channel_reg_sz8b = nullptr;
  vector<uint16_t> *conf_channel_reg_sz6b = nullptr;

  string conf_project_version;
  string conf_git_hash;
};