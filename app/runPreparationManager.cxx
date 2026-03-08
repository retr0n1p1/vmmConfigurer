#include "runPreparationManager.h"
#include <optional>
using std::optional, std::nullopt;
#include <tuple>
using std::tuple, std::make_tuple, std::get;
#include "TList.h"

tuple<double, double, double, double> getLinearFit(map<int, pair<double, double>> data) {
  double sumw = 0, sumwx = 0, sumwy = 0, sumwx2 = 0, sumwxy = 0;
  for (auto &d : data) {
    double w = 1.0 / pow(d.second.second, 2);
    sumw += w;
    sumwx += w * d.first;
    sumwy += w * d.second.first;
    sumwx2 = w * pow(d.first, 2);
    sumwxy = w * d.first * d.second.first;
  }
  double delta = sumw * sumwx2 - pow(sumwx, 2);
  double p0 = (sumwx2 * sumwy - sumwx * sumwxy) / delta;
  double p1 = (sumw * sumwxy - sumwx * sumwy) / delta;
  double p0e = sqrt(sumwx2 / delta);
  double p1e = sqrt(sumw / delta);
  return make_tuple(p0, p1, p0e, p1e);
}

double estimateDACforVoltage(map<int, pair<double, double>> data, double requiredVoltage) {
  // Return 0 if no points
  if (!data.size())
    return 0;
  // If only one point, return it
  if (data.size() == 1)
    return data.begin()->first;
  // Convert to vector of pairs
  vector<pair<int, pair<double, double>>> dataV(data.begin(), data.end());
  // Variables: x -- DAC values, y -- voltage
  double x1 = 0, x2 = 0, y1 = 0, y2 = 0;
  // If voltage before the first point
  if (requiredVoltage < dataV.at(0).second.first) {
    y1 = dataV.at(0).second.first;
    y2 = dataV.at(1).second.first;
    x1 = dataV.at(0).first;
    x2 = dataV.at(1).first;
  } else if (requiredVoltage > dataV.at(dataV.size() - 1).second.first) {
    y1 = dataV.at(dataV.size() - 2).second.first;
    y2 = dataV.at(dataV.size() - 1).second.first;
    x1 = dataV.at(dataV.size() - 2).first;
    x2 = dataV.at(dataV.size() - 1).first;
  } else {
    for (auto i = 0; i < dataV.size() - 1; i++) {
      y1 = dataV.at(i).second.first;
      y2 = dataV.at(i + 1).second.first;
      if (y1 <= requiredVoltage && y2 > requiredVoltage) {
        x1 = dataV.at(i).first;
        x2 = dataV.at(i + 1).first;
        break;
      }
    }
  }
  double xReq = x1 + (x2 - x1) * (requiredVoltage - y1) / (y2 - y1);
  return xReq;
}
double estimateVoltageForDAC(map<int, pair<double, double>> data, double requiredDAC) {
  // Return 0 if no points
  if (!data.size())
    return 0;
  // If only one point, return it
  if (data.size() == 1)
    return data.begin()->second.first;
  // Convert to vector of pairs
  vector<pair<int, pair<double, double>>> dataV(data.begin(), data.end());
  // Variables: x -- DAC values, y -- voltage
  double x1 = 0, x2 = 0, y1 = 0, y2 = 0;
  // If voltage before the first point
  if (requiredDAC < dataV.at(0).first) {
    y1 = dataV.at(0).second.first;
    y2 = dataV.at(1).second.first;
    x1 = dataV.at(0).first;
    x2 = dataV.at(1).first;
  } else if (requiredDAC > dataV.at(dataV.size() - 1).first) {
    y1 = dataV.at(dataV.size() - 2).second.first;
    y2 = dataV.at(dataV.size() - 1).second.first;
    x1 = dataV.at(dataV.size() - 2).first;
    x2 = dataV.at(dataV.size() - 1).first;
  } else {
    for (auto i = 0; i < dataV.size() - 1; i++) {
      x1 = dataV.at(i).first;
      x2 = dataV.at(i + 1).first;
      if (x1 <= requiredDAC && x2 > requiredDAC) {
        y1 = dataV.at(i).second.first;
        y2 = dataV.at(i + 1).second.first;
        break;
      }
    }
  }
  double yReq = y1 + (y2 - y1) * (requiredDAC - x1) / (x2 - x1);
  return yReq;
}


RunPreparationManager::RunPreparationManager() {
  unparsedData = new QByteArray();
  nextStepDelayTimer = new QTimer(this);

  vmmHits.clear();
  currentSlice.clear();
  adcCounts.clear();

  vBaselinesADC.clear();
  vPulserDacADC.clear();
  vThrDacADC.clear();
  vTrimsADC.clear();

  connect(nextStepDelayTimer, &QTimer::timeout, this, &RunPreparationManager::nextRunPrepStep);
  nextStepDelayTimer->setSingleShot(true);
  nextStepDelayTimer->setInterval(nextStepDelayMS);
}
RunPreparationManager::~RunPreparationManager() {
  delete unparsedData;
  delete nextStepDelayTimer;
}

bool RunPreparationManager::pulserDacStep(bool justStarted) {
  if (justStarted) {
    // If that step is the first iteration for the current step type, init used values
    runPrepValue = 1;
  } else {
    // Otherwise, save values collected for the previous step
    vPulserDacADC.emplace(runPrepValue, getMeanValue());
    // Construct new runPrep values
    runPrepValue += 100;
  }

  // Move to the next step if the pulser DAC greater then the maximum
  if (runPrepValue >= 1024 - 1)
    return false;

  printf("RunPreparationManager::pulserDacStep, %d\n", runPrepValue);
  emit statusBarMessage(QString("RunPreparationManager::pulserDacStep, %1").arg(runPrepValue));
  vmmConfig newConfig(prevConfig);
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::scmx, 0);
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::sm, 1);
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::sdp10, runPrepValue);
  // set DAC thr to runPrepValue
  emit sendConfig(newConfig); // Send config
  emit startAdcMonitor(true);
  return true;
}
bool RunPreparationManager::thrDacStep(bool justStarted) {
  if (justStarted) {
    // If that step is the first iteration for the current step type, init used values
    runPrepValue = 1;
  } else {
    // Otherwise, save values collected for the previous step
    vThrDacADC.emplace(runPrepValue, getMeanValue());
    // Construct new runPrep values
    if (runPrepValue >= 200 && runPrepValue < 300)
      runPrepValue += 10;
    else
      runPrepValue += 100;
  }

  // Move to the next step if the threshold DAC greater then the maximum
  if (runPrepValue >= 1024 - 1)
    return false;

  printf("RunPreparationManager::thrDacStep, %d\n", runPrepValue);
  emit statusBarMessage(QString("RunPreparationManager::thrDacStep, %1").arg(runPrepValue));
  vmmConfig newConfig(prevConfig);
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::scmx, 0);
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::sm, 2);
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::sdt, runPrepValue);
  // set DAC thr to runPrepValue
  emit sendConfig(newConfig); // Send config
  emit startAdcMonitor(true);
  return true;
}
bool RunPreparationManager::baselineStep(bool justStarted) {
  if (justStarted) {
    // If that step is the first iteration for the current step type, init used values
    runPrepChannel = 0;
  } else {
    // Otherwise, save values collected for the previous step
    vBaselinesADC.emplace(runPrepChannel, getMeanValue());
    // Construct new runPrep values
    runPrepChannel++;
  }

  // Move to the next step if the channel is out of limits
  if (runPrepChannel >= vmmConfig::getNChannels())
    return false;

  printf("RunPreparationManager::baselineStep (%d)\n", runPrepChannel);
  emit statusBarMessage(QString("RunPreparationManager::baselineStep, %1").arg(runPrepChannel));
  vmmConfig newConfig(prevConfig);
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::sdt, defaultThr); // just in case
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::scmx, 1);
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::sm, runPrepChannel);
  newConfig.setValue(vmmTypes::ChannelRegFields::smx, runPrepChannel, 0); // channel monitor mode
  newConfig.setValue(vmmTypes::ChannelRegFields::sd, runPrepChannel, 0);
  newConfig.setValue(vmmTypes::ChannelRegFields::sm, runPrepChannel, 0);
  newConfig.setValue(vmmTypes::ChannelRegFields::st, runPrepChannel, 0);
  // set DAC thr to runPrepValue
  emit sendConfig(newConfig); // Send config
  emit startAdcMonitor(true);
  return true;
}
bool RunPreparationManager::channelTrimStep(bool justStarted) {
  if (justStarted) {
    // If that step is the first iteration for the current step type, init used values
    runPrepChannel = 0;
    runPrepValue = 0;
  } else {
    // Otherwise, save values collected for the previous step
    vTrimsADC.emplace(make_pair(runPrepChannel, runPrepValue), getMeanValue());
    // Construct new runPrep values
    runPrepValue++;
    if (runPrepValue >= vmmTypes::getNChannelTrims()) {
      runPrepChannel++;
      runPrepValue = 0;
    }
  }

  // Move to the next step if the channel is out of limits
  if (runPrepChannel >= vmmConfig::getNChannels())
    return false;

  printf("RunPreparationManager::channelTrimStep (%d), %d\n", runPrepChannel, runPrepValue);
  emit statusBarMessage(QString("RunPreparationManager::channelTrimStep (%1), %2").arg(runPrepChannel).arg(runPrepValue));
  vmmConfig newConfig(prevConfig);
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::sdt, defaultThr); // just in case
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::scmx, 1);
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::sm, runPrepChannel);
  newConfig.setValue(vmmTypes::ChannelRegFields::smx, runPrepChannel, 1);
  newConfig.setValue(vmmTypes::ChannelRegFields::sd, runPrepChannel, runPrepValue);
  newConfig.setValue(vmmTypes::ChannelRegFields::sm, runPrepChannel, 0);
  newConfig.setValue(vmmTypes::ChannelRegFields::st, runPrepChannel, 0);
  // set DAC thr to runPrepValue
  emit sendConfig(newConfig); // Send config
  emit startAdcMonitor(true);
  return true;
}
bool RunPreparationManager::analyseStep() {
  emit writeTrees();
  emit statusBarMessage("RunPreparationManager:: analyse step");
  vector<double> x, xE, y, yE;

  // Analyse baselines
  if (gBaselines) {
    delete gBaselines;
    gBaselines = nullptr;
  }
  {
    x.clear();
    y.clear();
    xE.clear();
    yE.clear();
    for (auto &v : vBaselinesADC) {
      x.push_back(v.first);
      xE.push_back(0);
      y.push_back(v.second.first);
      yE.push_back(v.second.second);
    }
    gBaselines = new TGraphErrors(x.size(), x.data(), y.data(), xE.data(), yE.data());
    gBaselines->SetName("baselines");
    gBaselines->SetTitle("Baselines; channel; mV");
    gBaselines->SetMarkerStyle(20);
  }

  // Analyse pulser dac
  if (gPulserDac) {
    delete gPulserDac;
    gPulserDac = nullptr;
  }
  {
    x.clear();
    y.clear();
    xE.clear();
    yE.clear();
    for (auto &v : vPulserDacADC) {
      x.push_back(v.first);
      xE.push_back(0);
      y.push_back(v.second.first);
      yE.push_back(v.second.second);
    }
    gPulserDac = new TGraphErrors(x.size(), x.data(), y.data(), xE.data(), yE.data());
    gPulserDac->SetName("pulser_dac");
    gPulserDac->SetTitle("Pulser DAC; DAC; mV");
    // gPulserDac->Fit("pol1", "f rob=0.9 q");
    gPulserDac->SetMarkerStyle(22);
  }

  // analyse threshold dac
  if (gThrDac) {
    delete gThrDac;
    gThrDac = nullptr;
  }
  {
    x.clear();
    y.clear();
    xE.clear();
    yE.clear();
    for (auto &v : vThrDacADC) {
      x.push_back(v.first);
      xE.push_back(0);
      y.push_back(v.second.first);
      yE.push_back(v.second.second);
    }
    gThrDac = new TGraphErrors(x.size(), x.data(), y.data(), xE.data(), yE.data());
    gThrDac->SetName("threshold_dac");
    gThrDac->SetTitle("Threshold DAC; DAC; mV");
    // gThrDac->Fit("pol1", "f rob=0.9 q");
    gThrDac->SetMarkerStyle(23);
  }

  // analyse  trims
  if (gTrims.size()) {
    for (auto &g : gTrims)
      delete g.second;
    gTrims.clear();
  }
  for (auto ch = 0; ch < vmmConfig::getNChannels(); ch++) {
    x.clear();
    y.clear();
    xE.clear();
    yE.clear();
    for (auto &v : vTrimsADC) {
      if (v.first.first != ch)
        continue;
      x.push_back(v.first.second);
      xE.push_back(0);
      y.push_back(v.second.first);
      yE.push_back(v.second.second);
    }
    auto gTrimPerCh = new TGraphErrors(x.size(), x.data(), y.data(), xE.data(), yE.data());
    gTrimPerCh->SetName(Form("channel_trim_%d", ch));
    gTrimPerCh->SetTitle(Form("Channel %d trim; trim; mV", ch));
    gTrimPerCh->SetMarkerStyle(33);
    gTrims.emplace(ch, gTrimPerCh);
  }

  // check the baselines and try to find outliers
  vector<double> baselinesValues = {};
  for (auto &bb : vBaselinesADC) {
    baselinesValues.push_back(bb.second.first);
  }
  auto baselinesMean = getMeanValue(baselinesValues).first;
  double baselinesSMD = 0;
  for (auto &bb : vBaselinesADC) {
    baselinesSMD += pow(bb.second.first - baselinesMean, 2);
  }
  baselinesSMD /= vBaselinesADC.size() - 1;
  baselinesSMD = sqrt(baselinesSMD);
  // printf("Baselines info: mean value %g, mean square %g\n",
  //        baselinesMean, baselinesSMD);
  ignoredChannels.clear();
  for (auto &bb : vBaselinesADC) {
    if (fabs(bb.second.first - baselinesMean) > nSigmasToIgnore * baselinesSMD)
      ignoredChannels.emplace(bb.first);
  }
  printf("Ignored channels (out of range %g ± %g mV):", baselinesMean, nSigmasToIgnore * baselinesSMD);
  for (auto &ch : ignoredChannels)
    printf(" %d", ch);
  printf("\n");

  // Calculating trims to baseline distance
  optional<double> minVoltage = nullopt, maxVoltage = nullopt;
  for (auto &v : vTrimsADC) {
    auto channel = v.first.first;
    if (ignoredChannels.count(channel))
      continue;
    if (!vBaselinesADC.count(channel))
      continue;
    auto b = vBaselinesADC.at(channel);
    v.second = make_pair(v.second.first - b.first,
                         v.second.second + b.second);
    if (!minVoltage || minVoltage.value() > v.second.first)
      minVoltage = v.second.first;
    if (!maxVoltage || maxVoltage.value() < v.second.first)
      maxVoltage = v.second.first;
  }
  // Check if there are any adc counts for channels
  if (!minVoltage || !maxVoltage) {
    emit statusBarMessage("Seems, there is no ADC counts for channel collected. Aborting");
    saveAllGraphsToFile();
    return false;
  }

  // Clean x and y vectors to use in rms per threshold graph
  x.clear();
  y.clear();

  // Selection optimal threshold
  double stepSize = 0.01; // mV
  long nSteps = ceil((maxVoltage.value() - minVoltage.value()) / stepSize);
  map<int, int> selectedTrims;
  optional<int> selectedStep;
  double selectedMeanSquare;
  for (auto step = 0; step <= nSteps; step++) {
    auto estimatedVoltage = maxVoltage.value() - step * stepSize;
    map<int, int> trims;
    // Search the best trims for selected voltage
    double rootMeanSquare = 0;
    for (auto channel = 0; channel < vmmConfig::getNChannels(); channel++) {
      if (ignoredChannels.count(channel))
        continue;
      optional<int> bestTrim = nullopt;
      for (auto trim = 0; trim < vmmTypes::getNChannelTrims(); trim++) {
        if (!vTrimsADC.count(make_pair(channel, trim)))
          continue;
        if (!bestTrim || fabs(vTrimsADC.at({channel, bestTrim.value()}).first - estimatedVoltage) > fabs(vTrimsADC.at({channel, trim}).first - estimatedVoltage))
          bestTrim = trim;
      }
      if (bestTrim) {
        trims.emplace(channel, bestTrim.value());
        rootMeanSquare += pow(vTrimsADC.at({channel, bestTrim.value()}).first - estimatedVoltage, 2);
      }
    }
    // Check if any channel exist
    if (!trims.size())
      continue;

    // Calculate mean square
    rootMeanSquare /= trims.size();
    rootMeanSquare = sqrt(rootMeanSquare);

    // Update best selected threshold (best thr step)
    if (!selectedStep || rootMeanSquare < selectedMeanSquare) {
      selectedTrims = trims;
      selectedStep = step;
      selectedMeanSquare = rootMeanSquare;
    }

    x.push_back(estimatedVoltage);
    y.push_back(rootMeanSquare);
  }

  // Constructing RMS-per-threshold graph
  if (gThrRMS) {
    delete gThrRMS;
    gThrRMS = nullptr;
  }
  {
    gThrRMS = new TGraph(x.size(), x.data(), y.data());
    gThrRMS->SetName("thr_rms");
    gThrRMS->SetTitle(Form("RMS per threshold (based on global DAC thr %d); threshold, mV; RMS, mV", defaultThr));
    gThrRMS->SetMarkerStyle(33);
  }

  // Check if any thershold selected at all
  if (!selectedStep) {
    emit statusBarMessage("Not found any usable threshold to equalization. Aborting");
    saveAllGraphsToFile();
    return false;
  }
  // Aquired threshhold (to channel baseline)
  double equalizedVoltage = maxVoltage.value() - selectedStep.value() * stepSize;

  // Save equalized trim ADC to the graph
  if (gThrEuqalized) {
    delete gThrEuqalized;
    gThrEuqalized = nullptr;
  }
  {
    x.clear();
    y.clear();
    xE.clear();
    yE.clear();
    for (auto &t : selectedTrims) {
      x.push_back(t.first);
      xE.push_back(0);
      y.push_back(vTrimsADC.at({t.first, t.second}).first);
      yE.push_back(vTrimsADC.at({t.first, t.second}).second);
    }
    gThrEuqalized = new TGraphErrors(x.size(), x.data(), y.data(), xE.data(), yE.data());
    gThrEuqalized->SetName("thresholds_eq");
    gThrEuqalized->SetTitle(Form("Thresholds (for global DAC thr %d) [equalized thr %g]; channel; mV", defaultThr, equalizedVoltage));
    gThrEuqalized->SetMarkerStyle(21);
  }
  // Save equalized trims to the graph
  if (gTrimsSelected) {
    delete gTrimsSelected;
    gTrimsSelected = nullptr;
  }
  {
    x.clear();
    y.clear();
    for (auto &t : selectedTrims) {
      auto ch = t.first;
      x.push_back(ch);
      y.push_back(t.second);
    }
    gTrimsSelected = new TGraph(x.size(), x.data(), y.data());
    gTrimsSelected->SetName("trims_eq");
    gTrimsSelected->SetTitle(Form("Trims selected (based on global DAC thr %d); channel; trim", defaultThr));
    gTrimsSelected->SetMarkerStyle(21);
  }

  // Here, we found optimal trims to equalisate all channels.
  // Next, we need to estimate the threshold to have <thrfCValue> thresholds
  // Need to have threshold to baseline
  double requiredVoltageToBaseline = prevConfig.getGainValue() * thrfCValue;
  // Need to decreese threshold by value
  double thrDecreaseValue = equalizedVoltage - requiredVoltageToBaseline;
  // General threshold, mV
  double generalThrValueMV = 0;
  if (vThrDacADC.count(defaultThr)) {
    generalThrValueMV = vThrDacADC.at(defaultThr).first;
  } else if (gThrDac->GetListOfFunctions()->GetEntries()) {
    generalThrValueMV = static_cast<TF1 *>(gThrDac->GetListOfFunctions()->At(0))->Eval(defaultThr);
  } else {
    generalThrValueMV = estimateVoltageForDAC(vThrDacADC, defaultThr);
  }
  // So, we need general threshold with voltage
  double requiredVoltage = generalThrValueMV - thrDecreaseValue;
  // Correction from general thr and equalized thr (to baseline)
  double thrDiff = generalThrValueMV - equalizedVoltage;
  // Find the general threshold to have needed per-channel threshold
  int newThrDac = 0;
  double newThrDacD = 0;
  double newThrDacMV = 0;
  if(gThrDac->GetListOfFunctions()->GetEntries()){
    newThrDacD = static_cast<TF1 *>(gThrDac->GetListOfFunctions()->At(0))->GetX(requiredVoltage, 0, 1024);
  } else {
    newThrDacD = estimateDACforVoltage(vThrDacADC, requiredVoltage);
  }
  newThrDac = floor(newThrDacD);
  // And estimate threshold will be for the selected DAC value
  if (vThrDacADC.count(newThrDac)) {
    newThrDacMV = vThrDacADC.at(newThrDac).first;
  } else if (gThrDac->GetListOfFunctions()->GetEntries()) {
    newThrDacMV = static_cast<TF1 *>(gThrDac->GetListOfFunctions()->At(0))->Eval(newThrDac);
  } else {
    newThrDacMV = estimateVoltageForDAC(vThrDacADC, newThrDac);
  }
  printf("New DAC threshold %d is close to have voltage %g (%g mV to baseline)\n",
         newThrDac, newThrDacMV /*requiredVoltage*/, newThrDacMV - thrDiff);

  // Correct configuration
  vmmConfig newConfig(prevConfig);
  // Set general thr
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::sdt, newThrDac);
  // Set per-channel trims
  for (auto &t : selectedTrims)
    newConfig.setValue(vmmTypes::ChannelRegFields::sd, t.first, t.second);
  for (auto &channel : ignoredChannels)
    newConfig.setValue(vmmTypes::ChannelRegFields::sd, channel, 0);
  // Send new configuration back
  emit returnConfigToMain(newConfig);

  // Send graphs to output root file
  saveAllGraphsToFile();
  return true;
}
void RunPreparationManager::saveAllGraphsToFile() {
  if (gPulserDac)
    emit saveRootObjToFile(gPulserDac);
  if (gThrDac)
    emit saveRootObjToFile(gThrDac);
  if (gBaselines)
    emit saveRootObjToFile(gBaselines);
  for (auto &gg : gTrims)
    if (gg.second)
      emit saveRootObjToFile(gg.second);
  if (gThrEuqalized)
    emit saveRootObjToFile(gThrEuqalized);
  if (gTrimsSelected)
    emit saveRootObjToFile(gTrimsSelected);
  if (gThrRMS)
    emit saveRootObjToFile(gThrRMS);
}
void RunPreparationManager::nextRunPrepStep() {
  printf("RunPreparationManager::nextRunPrepStep (%d, %d, %d)\n", runPrepStep, runPrepChannel, runPrepValue);

  bool stepJustStarted = false;
  switch (runPrepStep) {
  case RunPrepStepType::start: // Just started
    stepJustStarted = true;
  case RunPrepStepType::pulserDAC: // pulser DAC
    if (stepJustStarted)
      runPrepStep = RunPrepStepType::pulserDAC;
    if (pulserDacStep(stepJustStarted))
      break;
    else
      stepJustStarted = true;
  case RunPrepStepType::thrDac: // threshold DAC
    if (stepJustStarted)
      runPrepStep = RunPrepStepType::thrDac;
    if (thrDacStep(stepJustStarted))
      break;
    else
      stepJustStarted = true;
  case RunPrepStepType::baselines: // per-channel baseline value
    if (stepJustStarted)
      runPrepStep = RunPrepStepType::baselines;
    if (baselineStep(stepJustStarted))
      break;
    else
      stepJustStarted = true;
  case RunPrepStepType::chanTrim: // per-channel trim daq
    if (stepJustStarted)
      runPrepStep = RunPrepStepType::chanTrim;
    if (channelTrimStep(stepJustStarted))
      break;
    else
      stepJustStarted = true;
  case RunPrepStepType::analysis:
    runPrepStep = RunPrepStepType::analysis;
    analyseStep(); // and send new configuration
    stepJustStarted = true;
  case RunPrepStepType::finish:
  default:
    if (stepJustStarted)
      runPrepStep = RunPrepStepType::finish;
    finishRunPrep();
    runPrepStep = RunPrepStepType::disabled;
    break;
  }
  adcCounts.clear();
}
void RunPreparationManager::updAdcNum(vector<AdcCount> v) {
  if (runPrepStep == RunPrepStepType::disabled)
    return;
  // Adding ADC counts to the list
  adcCounts.insert(adcCounts.end(), v.begin(), v.end());
  printf("nADCCounts: %ld\n", adcCounts.size());
  // If we have enough ADC counts, we need to stop ADC monitoring
  // and wait untill all ADC counts will be collected.
  // After some time nextStepDelayTimer will call the next run preparation step
  if (adcCounts.size() >= nADCCountsRequired && !nextStepDelayTimer->isActive()) {
    emit startAdcMonitor(false);
    nextStepDelayTimer->start();
  }
}
void RunPreparationManager::startRunPrep(int nEvents, vmmConfig config) {
  prevConfig.copy(&config);
  runPrepValue = 1;
  runPrepChannel = 0;
  nADCCountsRequired = nEvents;
  adcCounts.clear();
  // emit prepare signal (open file)
  emit saveADCToFile(true);
  emit openRunPrepFile();
  runPrepStep = RunPrepStepType::start;
  nextRunPrepStep();
}
void RunPreparationManager::finishRunPrep() {
  // emit close file signal
  emit closeRun();
  emit statusBarMessage("RunPreparationManager :: finished");
}

pair<double, double> RunPreparationManager::getMeanValue() const {
  double mean = 0, meanE = 0;
  if (!adcCounts.size())
    return make_pair(mean, meanE);
  if (adcCounts.size() == 1)
    return make_pair(adcCounts.at(0).value, 0);

  for (auto &v : adcCounts) {
    mean += v.value;
  }
  mean /= adcCounts.size();
  for (auto &v : adcCounts) {
    meanE += pow(v.value - mean, 2);
  }
  meanE = sqrt(meanE) / adcCounts.size();
  return make_pair(mean, meanE);
}
pair<double, double> RunPreparationManager::getMeanValue(vector<double> values) {
  double mean = 0, meanE = 0;
  if (!values.size())
    return make_pair(mean, meanE);
  if (values.size() == 1)
    return make_pair(values.at(0), 0);

  for (auto &v : values) {
    mean += v;
  }
  mean /= values.size();
  for (auto &v : values) {
    meanE += pow(v - mean, 2);
  }
  meanE = sqrt(meanE) / values.size();
  return make_pair(mean, meanE);
}