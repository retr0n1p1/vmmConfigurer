#include "rootFileManager.h"

#include <QDir>
#include <QFileInfo>

RootFileManager::RootFileManager() : filenum(0) {
  lastSentConfig = new vmmConfig();
  nullifyPointers();
}
RootFileManager::~RootFileManager() {
  closeFile();
  nullifyPointers();
}

QString RootFileManager::constructFileName(QString startWith) {
  QDir directory(folder.c_str());
  auto filename = startWith + "_";
  filename += QString::number(filenum).rightJustified(nSymbolsRunName, '0');
  filename += extension.c_str();
  auto fullpath = directory.absoluteFilePath(filename);
  return fullpath;
}
bool RootFileManager::findAvailableFileNum(QString startWith) {
  QDir directory(folder.c_str());
  directory.setFilter(QDir::Files | QDir::NoDotAndDotDot);

  // construct name filter
  QString namefilter = startWith;
  namefilter += "_";
  for (auto i = 0; i < nSymbolsRunName; i++)
    namefilter += "[0-9]";
  namefilter += extension.c_str();

  // Search for maximal run number previous data files
  directory.setNameFilters(QStringList(namefilter));
  auto filelist = directory.entryInfoList();

  long long maximalRunNumber = -1;
  for (auto &f : filelist) {
    // Construct string with run number only from
    QString fileNumStr = f.fileName();
    fileNumStr.remove(0, startWith.size() + 1);
    fileNumStr.remove(nSymbolsRunName, extension.size());

    // convert to number
    bool status;
    int num = fileNumStr.toInt(&status);
    if (!status)
      continue;
    if (num > maximalRunNumber)
      maximalRunNumber = num;
  }
  if (maximalRunNumber >= int(pow(10, nSymbolsRunName)) - 1) {
    fprintf(stderr, "Found run number with maximal accepted run number (basename \"%s\")! Please, find another directory.\n", startWith.toStdString().c_str());
    emit statusBarMessage(QString("Found run number with maximal accepted run number (basename \"%1\")! Please, find another directory").arg(startWith));
    return false;
  } else {
    filenum = maximalRunNumber + 1;
  }

  return true;
}
bool RootFileManager::openFile(QString basename, bool saveHits) {
  if (outFile)
    closeFile();

  if (!override) {
    auto found = findAvailableFileNum(basename);
    if (!found) {
      fprintf(stderr, "Cannot find free run number for basename \"%s\"\n", basename.toStdString().c_str());
      emit statusBarMessage(QString("Cannot find free run number for basename \"%1\"").arg(basename));
      return false;
    } else {
      emit updFileNum(filenum);
    }
  }

  auto fullpath = constructFileName(basename);
  emit statusBarMessage(QString("Output run name %1 (file \"%2\")").arg(filenum).arg(fullpath));

  outFile = TFile::Open(fullpath.toStdString().c_str(), "recreate");
  if (!outFile) {
    fprintf(stderr, "Cannot create output file \"%s\"\n", fullpath.toStdString().c_str());
    emit statusBarMessage(QString("Cannot create output file \"%1\"\n").arg(fullpath));
    return false;
  }

  // Tree for configuration
  configTree = new TTree("config", "");
  configTree->SetDirectory(outFile);
  createConfigTree();
  fillConfigTree();

  // Tree for hit tree
  if (saveHits) {
    hitTree = new TTree("stm_vmm", "");
    hitTree->SetDirectory(outFile);
    hitTreeTimestamp = 0;
    hitTreeBoardIDV = new vector<uint16_t>;
    hitTreeChannelIDV = new vector<uint16_t>;
    hitTreeEventFlagV = new vector<bool>;
    hitTreeThrCrossedV = new vector<bool>;
    hitTreeSliceV = new vector<uint16_t>;
    hitTreePdoV = new vector<uint16_t>;
    hitTreeTdoV = new vector<uint16_t>;
    hitTreeBcidV = new vector<uint32_t>;
    hitTreePdoMVV = new vector<double>;
    hitTreeTdoMVV = new vector<double>;
    hitTreeTimestampBranch = hitTree->Branch("timestamp", &hitTreeTimestamp);
    hitTreeBoardIDBranch = hitTree->Branch("board", hitTreeBoardIDV);
    hitTreeChannelIDBranch = hitTree->Branch("channel", hitTreeChannelIDV);
    hitTreeEventFlagBranch = hitTree->Branch("eventFlag", hitTreeEventFlagV);
    hitTreeThrCrossedBranch = hitTree->Branch("thrCrossed", hitTreeThrCrossedV);
    hitTreeSliceBranch = hitTree->Branch("slice", hitTreeSliceV);
    hitTreePdoBranch = hitTree->Branch("pdo", hitTreePdoV);
    hitTreeTdoBranch = hitTree->Branch("tdo", hitTreeTdoV);
    hitTreePdoMVBranch = hitTree->Branch("pdoMV", hitTreePdoMVV);
    hitTreeTdoMVBranch = hitTree->Branch("tdoMV", hitTreeTdoMVV);
    hitTreeBcidBranch = hitTree->Branch("bcid", hitTreeBcidV);
  }

  // Tree for ADC counts
  if (saveADC) {
    adcTree = new TTree("adc", "");
    adcTreeTimestamp = 0;
    adcTreeCount = 0;
    adcTreeValue = 0;
    adcTreeTimestampBranch = adcTree->Branch("timestamp", &adcTreeTimestamp);
    adcTreeCountBranch = adcTree->Branch("count", &adcTreeCount);
    adcTreeValueBranch = adcTree->Branch("value", &adcTreeValue);
  }

  return true;
}
void RootFileManager::writeTrees() {
  if (configTree)
    configTree->Write();
  if (hitTree)
    hitTree->Write();
  if (adcTree)
    adcTree->Write();
}
bool RootFileManager::closeFile() {
  if (!outFile || !outFile->IsOpen())
    return true;
  writeTrees();
  outFile->Close();
  if (outFile->IsOpen())
    return false;
  nullifyPointers();
  return true;
}
bool RootFileManager::openRunPrepFile() {
  return openFile("runprep", false);
}

void RootFileManager::nullifyPointers() {
  if (outFile && outFile->IsOpen())
    outFile->Close();
  outFile = nullptr;

  // Tree for configuration
  configTree = nullptr;
  // if (configTree)
  //   delete configTree;

  // Tree for hit tree
  // if (hitTree)
  //   delete hitTree;
  hitTree = nullptr;
  hitTreeTimestampBranch = nullptr;
  hitTreeBoardIDBranch = nullptr;
  hitTreeChannelIDBranch = nullptr;
  hitTreeEventFlagBranch = nullptr;
  hitTreeThrCrossedBranch = nullptr;
  hitTreeSliceBranch = nullptr;
  hitTreePdoBranch = nullptr;
  hitTreeTdoBranch = nullptr;
  hitTreePdoMVBranch = nullptr;
  hitTreeTdoMVBranch = nullptr;
  hitTreeBcidBranch = nullptr;
  hitTreeTimestamp = 0;
  if (hitTreeBoardIDV)
    delete hitTreeBoardIDV;
  if (hitTreeChannelIDV)
    delete hitTreeChannelIDV;
  if (hitTreeEventFlagV)
    delete hitTreeEventFlagV;
  if (hitTreeThrCrossedV)
    delete hitTreeThrCrossedV;
  if (hitTreeSliceV)
    delete hitTreeSliceV;
  if (hitTreePdoV)
    delete hitTreePdoV;
  if (hitTreeTdoV)
    delete hitTreeTdoV;
  if (hitTreePdoMVV)
    delete hitTreePdoMVV;
  if (hitTreeTdoMVV)
    delete hitTreeTdoMVV;
  if (hitTreeBcidV)
    delete hitTreeBcidV;
  hitTreeBoardIDV = nullptr;
  hitTreeChannelIDV = nullptr;
  hitTreeEventFlagV = nullptr;
  hitTreeThrCrossedV = nullptr;
  hitTreeSliceV = nullptr;
  hitTreePdoV = nullptr;
  hitTreeTdoV = nullptr;
  hitTreePdoMVV = nullptr;
  hitTreeTdoMVV = nullptr;
  hitTreeBcidV = nullptr;

  // Tree for ADC counts
  // if (adcTree)
  //   delete adcTree;
  adcTree = nullptr;
  adcTreeTimestampBranch = nullptr;
  adcTreeCountBranch = nullptr;
  adcTreeValueBranch = nullptr;
  adcTreeTimestamp = 0;
  adcTreeCount = 0;
  adcTreeValue = 0;

  // For configuration saving
  if (conf_channel_reg_sc)
    delete conf_channel_reg_sc;
  if (conf_channel_reg_sl)
    delete conf_channel_reg_sl;
  if (conf_channel_reg_st)
    delete conf_channel_reg_st;
  if (conf_channel_reg_sth)
    delete conf_channel_reg_sth;
  if (conf_channel_reg_sm)
    delete conf_channel_reg_sm;
  if (conf_channel_reg_smx)
    delete conf_channel_reg_smx;
  if (conf_channel_reg_sd)
    delete conf_channel_reg_sd;
  if (conf_channel_reg_sz10b)
    delete conf_channel_reg_sz10b;
  if (conf_channel_reg_sz8b)
    delete conf_channel_reg_sz8b;
  if (conf_channel_reg_sz6b)
    delete conf_channel_reg_sz6b;
  conf_channel_reg_sc = nullptr;
  conf_channel_reg_sl = nullptr;
  conf_channel_reg_st = nullptr;
  conf_channel_reg_sth = nullptr;
  conf_channel_reg_sm = nullptr;
  conf_channel_reg_smx = nullptr;
  conf_channel_reg_sd = nullptr;
  conf_channel_reg_sz10b = nullptr;
  conf_channel_reg_sz8b = nullptr;
  conf_channel_reg_sz6b = nullptr;
}
void RootFileManager::prepareRun() {
  auto fileOpened = openFile();
  if (fileOpened)
    emit runPrepared(true);
}
void RootFileManager::closeRun() {
  emit sendAllData(); // Need to wait untill that will finish
  closeFile();
  emit runFinished(true);
  filenum++;
  emit updFileNum(filenum);
}
void RootFileManager::writeSlice(vector<VmmHit> slice) {
  if (!slice.size())
    return;
  if (!outFile)
    return;
  if (!hitTree)
    return;

  hitTreeTimestamp = slice.back().timestamp;
  hitTreeBoardIDV->clear();
  hitTreeChannelIDV->clear();
  hitTreeEventFlagV->clear();
  hitTreeThrCrossedV->clear();
  hitTreeSliceV->clear();
  hitTreePdoV->clear();
  hitTreeTdoV->clear();
  hitTreePdoMVV->clear();
  hitTreeTdoMVV->clear();
  hitTreeBcidV->clear();
  for (auto &h : slice) {
    hitTreeBoardIDV->push_back(h.boardID);
    hitTreeChannelIDV->push_back(h.channelID);
    hitTreeEventFlagV->push_back(h.eventFlag);
    hitTreeThrCrossedV->push_back(h.thrCrossedFlag);
    hitTreeSliceV->push_back(h.slice);
    hitTreePdoV->push_back(h.pdo);
    hitTreeTdoV->push_back(h.tdo);
    hitTreePdoMVV->push_back(h.pdoMV);
    hitTreeTdoMVV->push_back(h.tdoMV);
    hitTreeBcidV->push_back(h.bcid);
  }
  hitTree->Fill();
}
void RootFileManager::writeSlices(vector<vector<VmmHit>> slices) {
  if (!slices.size())
    return;
  if (!outFile)
    return;
  if (!hitTree)
    return;
  for (auto &s : slices)
    writeSlice(s);
}
void RootFileManager::writeAdc(vector<AdcCount> data) {
  if (!saveADC)
    return;
  if (!data.size())
    return;
  if (!outFile)
    return;
  if (!adcTree)
    return;
  for (auto &d : data) {
    adcTreeTimestamp = d.timestamp;
    adcTreeCount = d.count;
    adcTreeValue = d.value;
    adcTree->Fill();
  }
}

void RootFileManager::fillConfigTree() {
  if (!configTree)
    return;

  conf_channel_reg_sc->clear();
  conf_channel_reg_sl->clear();
  conf_channel_reg_st->clear();
  conf_channel_reg_sth->clear();
  conf_channel_reg_sm->clear();
  conf_channel_reg_smx->clear();
  conf_channel_reg_sd->clear();
  conf_channel_reg_sz10b->clear();
  conf_channel_reg_sz8b->clear();
  conf_channel_reg_sz6b->clear();

  conf_project_version = PROJECT_VERSION;
  conf_git_hash = GIT_HASH;
  conf_previous_hit_entry = (hitTree) ? hitTree->GetEntriesFast() : 0;
  conf_previous_adc_entry = (adcTree) ? adcTree->GetEntriesFast() : 0;

  conf_global_reg_sp = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sp);
  conf_global_reg_sdp = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sdp);
  conf_global_reg_sbmx = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sbmx);
  conf_global_reg_sbft = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sbft);
  conf_global_reg_sbfp = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sbfp);
  conf_global_reg_sbfm = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sbfm);
  conf_global_reg_slg = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slg);
  conf_global_reg_sm = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sm);
  conf_global_reg_scmx = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::scmx);
  conf_global_reg_sfa = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sfa);
  conf_global_reg_sfam = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sfam);
  conf_global_reg_st = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::st);
  conf_global_reg_sfm = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sfm);
  conf_global_reg_sg = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sg);
  conf_global_reg_sng = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sng);
  conf_global_reg_stot = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::stot);
  conf_global_reg_sttt = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sttt);
  conf_global_reg_ssh = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::ssh);
  conf_global_reg_stc = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::stc);
  conf_global_reg_sdt = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sdt);
  conf_global_reg_sdp10 = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sdp10);
  conf_global_reg_sc10b = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sc10b);
  conf_global_reg_sc8b = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sc8b);
  conf_global_reg_sc6b = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sc6b);
  conf_global_reg_s8b = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::s8b);
  conf_global_reg_s6b = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::s6b);
  conf_global_reg_s10b = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::s10b);
  conf_global_reg_sdcks = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sdcks);
  conf_global_reg_sdcka = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sdcka);
  conf_global_reg_sdck6b = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sdck6b);
  conf_global_reg_sdrv = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sdrv);
  conf_global_reg_stpp = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::stpp);
  conf_global_reg_slvs = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slvs);
  conf_global_reg_s32 = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::s32);
  conf_global_reg_stcr = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::stcr);
  conf_global_reg_ssart = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::ssart);
  conf_global_reg_srec = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::srec);
  conf_global_reg_stlc = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::stlc);
  conf_global_reg_sbip = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sbip);
  conf_global_reg_srat = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::srat);
  conf_global_reg_sfrst = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sfrst);
  conf_global_reg_slvsbc = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slvsbc);
  conf_global_reg_slvstp = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slvstp);
  conf_global_reg_slvstk = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slvstk);
  conf_global_reg_slvsdt = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slvsdt);
  conf_global_reg_slvsart = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slvsart);
  conf_global_reg_slvstki = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slvstki);
  conf_global_reg_slvsena = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slvsena);
  conf_global_reg_slvs6b = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slvs6b);
  conf_global_reg_sL0enaV = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::sL0enaV);
  conf_global_reg_slh = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slh);
  conf_global_reg_slxh = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::slxh);
  conf_global_reg_stgc = lastSentConfig->getValue(vmmTypes::GlobalRegFirstBankFields::stgc);
  conf_global_reg_nskipm_i = lastSentConfig->getValue(vmmTypes::GlobalRegSecondBankFields::nskipm_i);
  conf_global_reg_sL0cktest = lastSentConfig->getValue(vmmTypes::GlobalRegSecondBankFields::sL0cktest);
  conf_global_reg_sL0dckinv = lastSentConfig->getValue(vmmTypes::GlobalRegSecondBankFields::sL0dckinv);
  conf_global_reg_sL0ckinv = lastSentConfig->getValue(vmmTypes::GlobalRegSecondBankFields::sL0ckinv);
  conf_global_reg_sL0ena = lastSentConfig->getValue(vmmTypes::GlobalRegSecondBankFields::sL0ena);
  conf_global_reg_truncate_i = lastSentConfig->getValue(vmmTypes::GlobalRegSecondBankFields::truncate_i);
  conf_global_reg_nskip_i = lastSentConfig->getValue(vmmTypes::GlobalRegSecondBankFields::nskip_i);
  conf_global_reg_window_i = lastSentConfig->getValue(vmmTypes::GlobalRegSecondBankFields::window_i);
  conf_global_reg_rollover_i = lastSentConfig->getValue(vmmTypes::GlobalRegSecondBankFields::rollover_i);
  conf_global_reg_l0offset_i = lastSentConfig->getValue(vmmTypes::GlobalRegSecondBankFields::l0offset_i);
  conf_global_reg_offset_i = lastSentConfig->getValue(vmmTypes::GlobalRegSecondBankFields::offset_i);

  for (auto i = 0; i < lastSentConfig->getNChannels(); i++) {
    conf_channel_reg_sc->push_back(lastSentConfig->getValue(vmmTypes::ChannelRegFields::sc, i));
    conf_channel_reg_sl->push_back(lastSentConfig->getValue(vmmTypes::ChannelRegFields::sl, i));
    conf_channel_reg_st->push_back(lastSentConfig->getValue(vmmTypes::ChannelRegFields::st, i));
    conf_channel_reg_sth->push_back(lastSentConfig->getValue(vmmTypes::ChannelRegFields::sth, i));
    conf_channel_reg_sm->push_back(lastSentConfig->getValue(vmmTypes::ChannelRegFields::sm, i));
    conf_channel_reg_smx->push_back(lastSentConfig->getValue(vmmTypes::ChannelRegFields::smx, i));
    conf_channel_reg_sd->push_back(lastSentConfig->getValue(vmmTypes::ChannelRegFields::sd, i));
    conf_channel_reg_sz10b->push_back(lastSentConfig->getValue(vmmTypes::ChannelRegFields::sz10b, i));
    conf_channel_reg_sz8b->push_back(lastSentConfig->getValue(vmmTypes::ChannelRegFields::sz8b, i));
    conf_channel_reg_sz6b->push_back(lastSentConfig->getValue(vmmTypes::ChannelRegFields::sz6b, i));
  }

  configTree->Fill();
}

void RootFileManager::createConfigTree() {
  if (!configTree)
    return;

  configTree->Branch("project_version", &conf_project_version);
  configTree->Branch("git_hash", &conf_git_hash);
  configTree->Branch("prev_hit", &conf_previous_hit_entry);
  configTree->Branch("prev_adc", &conf_previous_adc_entry);

  configTree->Branch("global_sp", &conf_global_reg_sp);
  configTree->Branch("global_sdp", &conf_global_reg_sdp);
  configTree->Branch("global_sbmx", &conf_global_reg_sbmx);
  configTree->Branch("global_sbft", &conf_global_reg_sbft);
  configTree->Branch("global_sbfp", &conf_global_reg_sbfp);
  configTree->Branch("global_sbfm", &conf_global_reg_sbfm);
  configTree->Branch("global_slg", &conf_global_reg_slg);
  configTree->Branch("global_sm", &conf_global_reg_sm);
  configTree->Branch("global_scmx", &conf_global_reg_scmx);
  configTree->Branch("global_sfa", &conf_global_reg_sfa);
  configTree->Branch("global_sfam", &conf_global_reg_sfam);
  configTree->Branch("global_st", &conf_global_reg_st);
  configTree->Branch("global_sfm", &conf_global_reg_sfm);
  configTree->Branch("global_sg", &conf_global_reg_sg);
  configTree->Branch("global_sng", &conf_global_reg_sng);
  configTree->Branch("global_stot", &conf_global_reg_stot);
  configTree->Branch("global_sttt", &conf_global_reg_sttt);
  configTree->Branch("global_ssh", &conf_global_reg_ssh);
  configTree->Branch("global_stc", &conf_global_reg_stc);
  configTree->Branch("global_sdt", &conf_global_reg_sdt);
  configTree->Branch("global_sdp10", &conf_global_reg_sdp10);
  configTree->Branch("global_sc10b", &conf_global_reg_sc10b);
  configTree->Branch("global_sc8b", &conf_global_reg_sc8b);
  configTree->Branch("global_sc6b", &conf_global_reg_sc6b);
  configTree->Branch("global_s8b", &conf_global_reg_s8b);
  configTree->Branch("global_s6b", &conf_global_reg_s6b);
  configTree->Branch("global_s10b", &conf_global_reg_s10b);
  configTree->Branch("global_sdcks", &conf_global_reg_sdcks);
  configTree->Branch("global_sdcka", &conf_global_reg_sdcka);
  configTree->Branch("global_sdck6b", &conf_global_reg_sdck6b);
  configTree->Branch("global_sdrv", &conf_global_reg_sdrv);
  configTree->Branch("global_stpp", &conf_global_reg_stpp);
  configTree->Branch("global_slvs", &conf_global_reg_slvs);
  configTree->Branch("global_s32", &conf_global_reg_s32);
  configTree->Branch("global_stcr", &conf_global_reg_stcr);
  configTree->Branch("global_ssart", &conf_global_reg_ssart);
  configTree->Branch("global_srec", &conf_global_reg_srec);
  configTree->Branch("global_stlc", &conf_global_reg_stlc);
  configTree->Branch("global_sbip", &conf_global_reg_sbip);
  configTree->Branch("global_srat", &conf_global_reg_srat);
  configTree->Branch("global_sfrst", &conf_global_reg_sfrst);
  configTree->Branch("global_slvsbc", &conf_global_reg_slvsbc);
  configTree->Branch("global_slvstp", &conf_global_reg_slvstp);
  configTree->Branch("global_slvstk", &conf_global_reg_slvstk);
  configTree->Branch("global_slvsdt", &conf_global_reg_slvsdt);
  configTree->Branch("global_slvsart", &conf_global_reg_slvsart);
  configTree->Branch("global_slvstki", &conf_global_reg_slvstki);
  configTree->Branch("global_slvsena", &conf_global_reg_slvsena);
  configTree->Branch("global_slvs6b", &conf_global_reg_slvs6b);
  configTree->Branch("global_sL0enaV", &conf_global_reg_sL0enaV);
  configTree->Branch("global_slh", &conf_global_reg_slh);
  configTree->Branch("global_slxh", &conf_global_reg_slxh);
  configTree->Branch("global_stgc", &conf_global_reg_stgc);
  configTree->Branch("global_nskipm_i", &conf_global_reg_nskipm_i);
  configTree->Branch("global_sL0cktest", &conf_global_reg_sL0cktest);
  configTree->Branch("global_sL0dckinv", &conf_global_reg_sL0dckinv);
  configTree->Branch("global_sL0ckinv", &conf_global_reg_sL0ckinv);
  configTree->Branch("global_sL0ena", &conf_global_reg_sL0ena);
  configTree->Branch("global_truncate_i", &conf_global_reg_truncate_i);
  configTree->Branch("global_nskip_i", &conf_global_reg_nskip_i);
  configTree->Branch("global_window_i", &conf_global_reg_window_i);
  configTree->Branch("global_rollover_i", &conf_global_reg_rollover_i);
  configTree->Branch("global_l0offset_i", &conf_global_reg_l0offset_i);
  configTree->Branch("global_offset_i", &conf_global_reg_offset_i);

  conf_channel_reg_sc = new vector<uint16_t>();
  conf_channel_reg_sl = new vector<uint16_t>();
  conf_channel_reg_st = new vector<uint16_t>();
  conf_channel_reg_sth = new vector<uint16_t>();
  conf_channel_reg_sm = new vector<uint16_t>();
  conf_channel_reg_smx = new vector<uint16_t>();
  conf_channel_reg_sd = new vector<uint16_t>();
  conf_channel_reg_sz10b = new vector<uint16_t>();
  conf_channel_reg_sz8b = new vector<uint16_t>();
  conf_channel_reg_sz6b = new vector<uint16_t>();
  configTree->Branch("channel_sc", conf_channel_reg_sc);
  configTree->Branch("channel_sl", conf_channel_reg_sl);
  configTree->Branch("channel_st", conf_channel_reg_st);
  configTree->Branch("channel_sth", conf_channel_reg_sth);
  configTree->Branch("channel_sm", conf_channel_reg_sm);
  configTree->Branch("channel_smx", conf_channel_reg_smx);
  configTree->Branch("channel_sd", conf_channel_reg_sd);
  configTree->Branch("channel_sz10b", conf_channel_reg_sz10b);
  configTree->Branch("channel_sz8b", conf_channel_reg_sz8b);
  configTree->Branch("channel_sz6b", conf_channel_reg_sz6b);
}
void RootFileManager::saveToFile(TObject *obj) {
  if (!outFile || !outFile->IsOpen())
    return;
  if (obj == nullptr)
    return;
  outFile->Add(obj);
  obj->Write();
}

void RootFileManager::receiveConfig(vmmConfig c) {
  lastSentConfig->copy(&c);
  fillConfigTree();
}