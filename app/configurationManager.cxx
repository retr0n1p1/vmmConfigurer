#include "configurationManager.h"
#include "vector"
#include <QFile>
#include <QJsonDocument>

ConfigurationManager::ConfigurationManager() {
  config = new vmmConfig();
  mutex = new QMutex();
  constructDefaultConfig();
}
ConfigurationManager::~ConfigurationManager() {
  delete mutex;
  delete config;
}
void ConfigurationManager::returnConfig() {
  auto prevConfig = vmmConfig(config);
  emit sendConfig(prevConfig);
};

void ConfigurationManager::constructDefaultConfig() {
  config->reset();
  // Peaking time
  config->setPeakTime(vmmTypes::GlobalRegPeakTime::peak25ns);
  // Gain
  config->setGain(vmmTypes::GlobalRegGain::gain3mvfc);
  // TAC Slope
  config->setTacSlope(vmmTypes::GlobalRegTacSlope::tac350ns);
  // Threshold
  config->setValue(GlobalRegFirstBankFields::sdt, 270); // # 0x1FE == 510
  // Pulser
  config->setValue(GlobalRegFirstBankFields::sdp10, 900);
  // other
  config->setValue(GlobalRegFirstBankFields::sbft, 1);    //
  config->setValue(GlobalRegFirstBankFields::sbfp, 1);    //
  config->setValue(GlobalRegFirstBankFields::sbfm, 1);    //
  config->setValue(GlobalRegFirstBankFields::sm, 0);      //
  config->setValue(GlobalRegFirstBankFields::scmx, 0);    //
  config->setValue(GlobalRegFirstBankFields::sfm, 1);     //
  config->setValue(GlobalRegFirstBankFields::stpp, 0);    //
  config->setValue(GlobalRegFirstBankFields::stot, 0);    //
  config->setValue(GlobalRegFirstBankFields::sttt, 0);    //
  config->setValue(GlobalRegFirstBankFields::s6b, 0);     //
  config->setValue(GlobalRegFirstBankFields::s8b, 0);     //
  config->setValue(GlobalRegFirstBankFields::s10b, 0);    //
  config->setValue(GlobalRegFirstBankFields::stlc, 1);    //
  config->setValue(GlobalRegFirstBankFields::sbip, 1);    //
  config->setValue(GlobalRegFirstBankFields::slvs, 0);    //
  config->setValue(GlobalRegFirstBankFields::slvsbc, 1);  //
  config->setValue(GlobalRegFirstBankFields::slvstp, 1);  //
  config->setValue(GlobalRegFirstBankFields::slvstk, 1);  //
  config->setValue(GlobalRegFirstBankFields::slvsdt, 1);  //
  config->setValue(GlobalRegFirstBankFields::slvsart, 1); //
  config->setValue(GlobalRegFirstBankFields::slvstki, 1); //
  config->setValue(GlobalRegFirstBankFields::slvsena, 1); //
  config->setValue(GlobalRegFirstBankFields::slvs6b, 1);  //
  config->setValue(GlobalRegFirstBankFields::slh, 1);     //
  config->setValue(GlobalRegFirstBankFields::slxh, 0);    //
  config->setValue(GlobalRegFirstBankFields::srat, 1);    //

  std::vector<int> ncChannel = {3, 6, 7, 10, 11, 12, 15, 16, 17, 20,
                                21, 22, 25, 27, 31, 32, 35, 36, 37, 40,
                                41, 44, 45, 48, 49, 52, 53, 56, 57, 61};
  for (auto &ch : ncChannel)
    config->setValue(vmmTypes::ChannelRegFields::sm, ch, 1);
}

void ConfigurationManager::writeConfigToSerial(vmmConfig config) {
  emit writeToSerial(VBAU_COMMAND_BYTES::configure,
             config.constructPackage().get(),
             config.getPackageSize());
  mutex->lock();
  this->config->copy(&config);
  mutex->unlock();
}
void ConfigurationManager::resendLastConfig() {
  emit writeToSerial(VBAU_COMMAND_BYTES::configure,
             config->constructPackage().get(),
             config->getPackageSize());
}
void ConfigurationManager::resendHardReset() const {
  auto newConfig = vmmConfig();
  newConfig.setValue(vmmTypes::GlobalRegFirstBankFields::reset, 3);
  emit writeToSerial(VBAU_COMMAND_BYTES::configure,
             newConfig.constructPackage().get(),
             newConfig.getPackageSize());
}

void ConfigurationManager::controlRun(bool start) const {
  uint8_t payload = static_cast<int>(start);
  emit writeToSerial(VBAU_COMMAND_BYTES::run, &payload, 1);
}
void ConfigurationManager::controlPulser(uint32_t period) const {
  emit writeToSerial(VBAU_COMMAND_BYTES::pulser, reinterpret_cast<uint8_t*>(&period), 4);
  // todo check
}
void ConfigurationManager::controlAdcMonitor(bool start) const {
  uint8_t payload = static_cast<int>(start);
  printf("controlAdcMonitor: %d\n", payload);
  emit writeToSerial(VBAU_COMMAND_BYTES::adc_monitor, &payload, 1);
}
void ConfigurationManager::controlStressTest(bool start) const {
  uint8_t payload = static_cast<int>(start);
  emit writeToSerial(VBAU_COMMAND_BYTES::stress_test, &payload, 1);
}

void ConfigurationManager::saveToJson(string filename, vmmConfig config) const{
  QFile saveFile(filename.c_str());
  if (!saveFile.open(QIODevice::WriteOnly)) {
    qWarning("Couldn't open save file.");
    return;
  }
  auto configData = QJsonDocument(vmmConfigToJson(config));
  saveFile.write( configData.toJson(QJsonDocument::Indented));
  saveFile.close();
}
void ConfigurationManager::loadFromJson(string filename){
  QFile loadFile(filename.c_str());
  if (!loadFile.open(QIODevice::ReadOnly)) {
    qWarning("Couldn't read save file.");
    return;
  }
  auto configData = QJsonDocument::fromJson(loadFile.readAll());
  auto newConfig = vmmConfigFromJson(configData.object());
  // config->copy(&newConfig); // TODO maybe save
  emit sendConfig(newConfig);  
}
