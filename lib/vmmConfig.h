#pragma once
#include "vmmTypes.h"
#include <cstdint>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>
using namespace vmmTypes;
using std::shared_ptr, std::make_shared;
using std::string;
using std::vector;

constexpr int nChannels = 64;
class vmmConfig {
private:
  GlobalRegFirstBank globalRegs1;
  GlobalRegSecondBank globalRegs2;
  ChannelReg channelRegs[nChannels];

public:
  // Temporary ?
  static int getNChannels() { return nChannels; };
  // GlobalRegFirstBank* getGlobalRegFirstBank() { return &globalRegs1; };
  // ChannelReg* getChannelReg() { return &channelRegs[0]; };
  // ChannelReg* getChannelReg(int ch) { return &channelRegs[ch]; };
  // GlobalRegSecondBank* getGlobalRegSecondBank() { return &globalRegs2; };
  void setValue(ChannelRegFields varname, uint16_t value);
  void setValue(ChannelRegFields varname, int channel, uint16_t value);
  void setValue(GlobalRegFirstBankFields varname, uint16_t value);
  void setValue(GlobalRegSecondBankFields varname, uint16_t value);
  vector<uint16_t> getValue(ChannelRegFields varname) const;
  uint16_t getValue(ChannelRegFields varname, int channel) const;
  uint16_t getValue(GlobalRegFirstBankFields varname) const;
  uint16_t getValue(GlobalRegSecondBankFields varname) const;


public:
  vmmConfig();
  vmmConfig(const vmmConfig&);
  vmmConfig(const vmmConfig*);
  ~vmmConfig();
  void reset();
  void copy(vmmConfig * const);

  int getPackageSize() const; // number in bytes
  shared_ptr<uint8_t[]> constructPackage() const;
  void printPackageBin(bool reversed = false) const;
  void printPackageHex(bool reversed = false) const;

  void setGain(GlobalRegGain);
  void setPeakTime(GlobalRegPeakTime);
  void setTacSlope(GlobalRegTacSlope);
  uint16_t getGain();
  uint16_t getPeakTime();
  uint16_t getTacSlope();

  double getGainValue();
};
