#include "vmmConfig.h"
#include <cstring>

vmmConfig::vmmConfig() {
  reset();
}
vmmConfig::vmmConfig(const vmmConfig& in) {
  memcpy(&(this->globalRegs1), &(in.globalRegs1), sizeof(globalRegs1));
  memcpy(&(this->channelRegs), &(in.channelRegs), sizeof(channelRegs));
  memcpy(&(this->globalRegs2), &(in.globalRegs2), sizeof(globalRegs2));
}
vmmConfig::vmmConfig(const vmmConfig* in) {
  memcpy(&(this->globalRegs1), &(in->globalRegs1), sizeof(globalRegs1));
  memcpy(&(this->channelRegs), &(in->channelRegs), sizeof(channelRegs));
  memcpy(&(this->globalRegs2), &(in->globalRegs2), sizeof(globalRegs2));
}
vmmConfig::~vmmConfig() {
}

void vmmConfig::reset(){
  std::memset(&globalRegs1, 0, sizeof(globalRegs1));
  std::memset(&channelRegs, 0, sizeof(channelRegs));
  std::memset(&globalRegs2, 0, sizeof(globalRegs2));
}
void vmmConfig::copy(vmmConfig * const in){
  memcpy(&(this->globalRegs1), &(in->globalRegs1), sizeof(globalRegs1));
  memcpy(&(this->channelRegs), &(in->channelRegs), sizeof(channelRegs));
  memcpy(&(this->globalRegs2), &(in->globalRegs2), sizeof(globalRegs2));
}

int vmmConfig::getPackageSize() const { // number in bytes
  return sizeof(globalRegs1) + sizeof(channelRegs) + sizeof(globalRegs2);
}
///* Construction for 
/** Construction for package to send to VMM
 * 
 * Configuration to VMM sends as "First bit to send is the last bit in configuration",
 * so all bytes saved as LSB-first, and package saved with last configuration byte
 * in the first package byte.
 */
shared_ptr<uint8_t[]> vmmConfig::constructPackage() const {
  auto size = getPackageSize();
  shared_ptr<uint8_t[]> outPackage = shared_ptr<uint8_t[]>(new uint8_t[size]); // In c++-20: make_shared<uint8_t[]>(size), but does not work in compiled Root
  int byte = size-1;
  for (auto i = 0; i < sizeof(globalRegs1); i++, byte--) {
    outPackage[byte] = globalRegs1.w[i];
  }
  for (auto ch = 0; ch < nChannels; ch++)
    for (auto i = 0; i < sizeof(channelRegs[ch]); i++, byte--) {
      outPackage[byte] = channelRegs[ch].w[i];
    }
  for (auto i = 0; i < sizeof(globalRegs2); i++, byte--) {
    outPackage[byte] = globalRegs2.w[i];
  }
  return outPackage;
}
void vmmConfig::printPackageBin(bool reversed) const {
  auto size = getPackageSize();
  auto package = constructPackage();
  string comment = reversed ? " (reversed)" : "";
  string outString = "";
  for(auto i = 0; i < size; i++){
    outString += " ";
    auto v = reversed ? package[size-1-i] : package[i];
    for(auto bit = 0; bit < 8; bit++){
      auto byteUsed = reversed ? bit: 7-bit;
      outString += ((v >> byteUsed) & 0x1) ? string("1") : string("0");
    }
  }
  printf("Package%s:%s\n", comment.c_str(), outString.c_str());
}
void vmmConfig::printPackageHex(bool reversed) const {
  auto size = getPackageSize();
  auto package = constructPackage();
  string comment = reversed ? " (reversed)" : "";
  printf("Package%s:", comment.c_str());
  for(auto i = 0; i < size; i++){
    printf(" 0x%02x", reversed ? converterMSBLSB(package[size-1-i]) : package[i]);
  }
  printf("\n");
}
// void vmmConfig::printPackageBinRev() {
//   auto size = getPackageSize();
//   auto package = constructPackage();
//   string outString = "";
//   for(auto i = size-1; i >= 0; i--){
//     outString += " ";
//     auto v = package[i];
//     for(auto bit = 0; bit < 8; bit++){
//       // IMPORTANT // TODO check
//       outString += ((v>>(bit)) & 0x1) ? string("1") : string("0");
//     }
//   }
//   printf("Package (reversed): %s\n", outString.c_str());
// }
// void vmmConfig::printPackageHexRev() {
//   auto size = getPackageSize();
//   auto package = constructPackage();
//   printf("Package:(reversed)");
//   for(auto i = size - 1; i >= 0; i--){
//     // IMPARTANT! Conversion MSB -> LSB
//     // printf(" 0x%02x", converterMSBLSB(package[i]));
//     printf(" 0x%02x", package[i]);
//   }
//   printf("\n");
// }

void vmmConfig::setGain(GlobalRegGain gain){
  setValue(GlobalRegFirstBankFields::sg, static_cast<uint16_t>(gain));
}
void vmmConfig::setPeakTime(GlobalRegPeakTime peaktime){
  setValue(GlobalRegFirstBankFields::st, static_cast<uint16_t>(peaktime));
}
void vmmConfig::setTacSlope(GlobalRegTacSlope tacslope){
  setValue(GlobalRegFirstBankFields::stc, static_cast<uint16_t>(tacslope));
}
uint16_t vmmConfig::getGain(){
  return getValue(GlobalRegFirstBankFields::sg);
}
uint16_t vmmConfig::getPeakTime(){
  return getValue(GlobalRegFirstBankFields::st);
}
uint16_t vmmConfig::getTacSlope(){
  return getValue(GlobalRegFirstBankFields::stc);
}
double vmmConfig::getGainValue(){
  auto gain = getGain();
  return vmmTypes::getGainValue(static_cast<vmmTypes::GlobalRegGain>(gain));
}

void vmmConfig::setValue(ChannelRegFields varname, uint16_t value){
  for(auto i = 0; i < nChannels; i++)
    setValue(varname, i, value);
}
void vmmConfig::setValue(ChannelRegFields varname, int channel, uint16_t value){
  vmmTypes::setValue(channelRegs[channel], varname, value);
};
void vmmConfig::setValue(GlobalRegFirstBankFields varname, uint16_t value){
  vmmTypes::setValue(globalRegs1, varname, value);
};
void vmmConfig::setValue(GlobalRegSecondBankFields varname, uint16_t value){
  vmmTypes::setValue(globalRegs2, varname, value);
};

vector<uint16_t> vmmConfig::getValue(ChannelRegFields varname) const {
  vector<uint16_t> outV = {};
  for(auto i = 0; i < nChannels; i++)
    outV.push_back(getValue(varname, i));
  return outV;
}
uint16_t vmmConfig::getValue(ChannelRegFields varname, int channel) const {
  return vmmTypes::getValue(channelRegs[channel], varname);
}
uint16_t vmmConfig::getValue(GlobalRegFirstBankFields varname) const {
  return vmmTypes::getValue(globalRegs1, varname);
}
uint16_t vmmConfig::getValue(GlobalRegSecondBankFields varname) const {
  return vmmTypes::getValue(globalRegs2, varname);
}
