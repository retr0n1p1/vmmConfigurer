#include "vmmTypes.h"
// using namespace vmmTypes;
#include <cstdint>

int vmmTypes::getNChannelTrims() { return 32; }

double vmmTypes::getGainValue(GlobalRegGain gain) {
  switch (gain) {
  case (GlobalRegGain::gain05mvfc):
    return 0.5;
    break;
  case (GlobalRegGain::gain1mvfc):
    return 1.0;
    break;
  case (GlobalRegGain::gain3mvfc):
    return 3.0;
    break;
  case (GlobalRegGain::gain45mvfc):
    return 4.5;
    break;
  case (GlobalRegGain::gain6mvfc):
    return 6.0;
    break;
  case (GlobalRegGain::gain9mvfc):
    return 9.0;
    break;
  case (GlobalRegGain::gain12mvfc):
    return 12.0;
    break;
  case (GlobalRegGain::gain16mvfc):
    return 16.0;
    break;
  };
  return 0;
}

uint8_t converterMSBLSB(uint8_t in) {
  uint8_t out = 0;
  for (auto bit = 0; bit < 8; bit++)
    out |= ((in >> (7 - bit)) & 0x1) << bit;
  return out;
}
uint16_t converterMSBLSB(uint16_t in) {
  uint16_t out = 0;
  for (auto bit = 0; bit < 16; bit++)
    out |= ((in >> (15 - bit)) & 0x1) << bit;
  return out;
}
uint32_t converterMSBLSB(uint32_t in) {
  uint32_t out = 0;
  for (auto bit = 0; bit < 32; bit++)
    out |= ((in >> (31 - bit)) & 0x1) << bit;
  return out;
}
uint64_t converterMSBLSB(uint64_t in) {
  uint64_t out = 0;
  for (auto bit = 0; bit < 64; bit++)
    out |= ((in >> (63 - bit)) & 0x1) << bit;
  return out;
}

namespace vmmTypes {
#define GETNAME(name) #name
void setValue(ChannelReg &reg, ChannelRegFields varname, uint16_t value) {
  switch (varname) {
  case ChannelRegFields::sc:
    reg.f.sc = value;
    break;
  case ChannelRegFields::sl:
    reg.f.sl = value;
    break;
  case ChannelRegFields::st:
    reg.f.st = value;
    break;
  case ChannelRegFields::sth:
    reg.f.sth = value;
    break;
  case ChannelRegFields::sm:
    reg.f.sm = value;
    break;
  case ChannelRegFields::smx:
    reg.f.smx = value;
    break;
  case ChannelRegFields::sd:
    reg.f.sd = value;
    break;
  case ChannelRegFields::sz10b:
    reg.f.sz10b = value;
    break;
  case ChannelRegFields::sz8b:
    reg.f.sz8b = value;
    break;
  case ChannelRegFields::sz6b:
    reg.f.sz6b = value;
    break;
  default:
    fprintf(stderr, "No field %s in channelReg\n", GETNAME(varname));
    return;
    break;
  }
}
void setValue(GlobalRegFirstBank &reg, GlobalRegFirstBankFields varname, uint16_t value) {
  switch (varname) {
  case GlobalRegFirstBankFields::sp:
    reg.f.sp = value;
    break;
  case GlobalRegFirstBankFields::sdp:
    reg.f.sdp = value;
    break;
  case GlobalRegFirstBankFields::sbmx:
    reg.f.sbmx = value;
    break;
  case GlobalRegFirstBankFields::sbft:
    reg.f.sbft = value;
    break;
  case GlobalRegFirstBankFields::sbfp:
    reg.f.sbfp = value;
    break;
  case GlobalRegFirstBankFields::sbfm:
    reg.f.sbfm = value;
    break;
  case GlobalRegFirstBankFields::slg:
    reg.f.slg = value;
    break;
  case GlobalRegFirstBankFields::sm: // WARNING! MSB-first value, 6 bit
    reg.f.sm = converterMSBLSB(value) >> (16 - 6);
    break;
  case GlobalRegFirstBankFields::scmx:
    reg.f.scmx = value;
    break;
  case GlobalRegFirstBankFields::sfa:
    reg.f.sfa = value;
    break;
  case GlobalRegFirstBankFields::sfam:
    reg.f.sfam = value;
    break;
  case GlobalRegFirstBankFields::st: // WARNING! MSB-first value, 2 bit
    reg.f.st = converterMSBLSB(value) >> (16 - 2);
    break;
  case GlobalRegFirstBankFields::sfm:
    reg.f.sfm = value;
    break;
  case GlobalRegFirstBankFields::sg: // WARNING! MSB-first value, 3 bit
    reg.f.sg = converterMSBLSB(value) >> (16 - 3);
    break;
  case GlobalRegFirstBankFields::sng:
    reg.f.sng = value;
    break;
  case GlobalRegFirstBankFields::stot:
    reg.f.stot = value;
    break;
  case GlobalRegFirstBankFields::sttt:
    reg.f.sttt = value;
    break;
  case GlobalRegFirstBankFields::ssh:
    reg.f.ssh = value;
    break;
  case GlobalRegFirstBankFields::stc: // WARNING! MSB-first value, 2 bit
    reg.f.stc = converterMSBLSB(value) >> (16 - 2);
    break;
  case GlobalRegFirstBankFields::sdt: // WARNING! MSB-first value, 10 bit
    reg.f.sdt = converterMSBLSB(value) >> (16 - 10);
    break;
  case GlobalRegFirstBankFields::sdp10: // WARNING! MSB-first value, 10 bit
    reg.f.sdp10 = converterMSBLSB(value) >> (16 - 10);
    break;
  case GlobalRegFirstBankFields::sc10b:
    reg.f.sc10b = value;
    break;
  case GlobalRegFirstBankFields::sc8b:
    reg.f.sc8b = value;
    break;
  case GlobalRegFirstBankFields::sc6b:
    reg.f.sc6b = value;
    break;
  case GlobalRegFirstBankFields::s8b:
    reg.f.s8b = value;
    break;
  case GlobalRegFirstBankFields::s6b:
    reg.f.s6b = value;
    break;
  case GlobalRegFirstBankFields::s10b:
    reg.f.s10b = value;
    break;
  case GlobalRegFirstBankFields::sdcks:
    reg.f.sdcks = value;
    break;
  case GlobalRegFirstBankFields::sdcka:
    reg.f.sdcka = value;
    break;
  case GlobalRegFirstBankFields::sdck6b:
    reg.f.sdck6b = value;
    break;
  case GlobalRegFirstBankFields::sdrv:
    reg.f.sdrv = value;
    break;
  case GlobalRegFirstBankFields::stpp:
    reg.f.stpp = value;
    break;
  case GlobalRegFirstBankFields::slvs:
    reg.f.slvs = value;
    break;
  case GlobalRegFirstBankFields::s32:
    reg.f.s32 = value;
    break;
  case GlobalRegFirstBankFields::stcr:
    reg.f.stcr = value;
    break;
  case GlobalRegFirstBankFields::ssart:
    reg.f.ssart = value;
    break;
  case GlobalRegFirstBankFields::srec:
    reg.f.srec = value;
    break;
  case GlobalRegFirstBankFields::stlc:
    reg.f.stlc = value;
    break;
  case GlobalRegFirstBankFields::sbip:
    reg.f.sbip = value;
    break;
  case GlobalRegFirstBankFields::srat:
    reg.f.srat = value;
    break;
  case GlobalRegFirstBankFields::sfrst:
    reg.f.sfrst = value;
    break;
  case GlobalRegFirstBankFields::slvsbc:
    reg.f.slvsbc = value;
    break;
  case GlobalRegFirstBankFields::slvstp:
    reg.f.slvstp = value;
    break;
  case GlobalRegFirstBankFields::slvstk:
    reg.f.slvstk = value;
    break;
  case GlobalRegFirstBankFields::slvsdt:
    reg.f.slvsdt = value;
    break;
  case GlobalRegFirstBankFields::slvsart:
    reg.f.slvsart = value;
    break;
  case GlobalRegFirstBankFields::slvstki:
    reg.f.slvstki = value;
    break;
  case GlobalRegFirstBankFields::slvsena:
    reg.f.slvsena = value;
    break;
  case GlobalRegFirstBankFields::slvs6b:
    reg.f.slvs6b = value;
    break;
  case GlobalRegFirstBankFields::sL0enaV:
    reg.f.sL0enaV = value;
    break;
  case GlobalRegFirstBankFields::slh:
    reg.f.slh = value;
    break;
  case GlobalRegFirstBankFields::slxh:
    reg.f.slxh = value;
    break;
  case GlobalRegFirstBankFields::stgc:
    reg.f.stgc = value;
    break;
  case GlobalRegFirstBankFields::reset:
    reg.f.reset = value;
    break;
  default:
    fprintf(stderr, "No field %s in GlobalRegFirstBank\n", GETNAME(varname));
    return;
    break;
  }
}
void setValue(GlobalRegSecondBank &reg, GlobalRegSecondBankFields varname, uint16_t value) {
  switch (varname) {

  case GlobalRegSecondBankFields::nskipm_i:
    reg.f.nskipm_i = value;
    break;
  case GlobalRegSecondBankFields::sL0cktest:
    reg.f.sL0cktest = value;
    break;
  case GlobalRegSecondBankFields::sL0dckinv:
    reg.f.sL0dckinv = value;
    break;
  case GlobalRegSecondBankFields::sL0ckinv:
    reg.f.sL0ckinv = value;
    break;
  case GlobalRegSecondBankFields::sL0ena:
    reg.f.sL0ena = value;
    break;
  case GlobalRegSecondBankFields::truncate_i:
    reg.f.truncate_i = value;
    break;
  case GlobalRegSecondBankFields::nskip_i:
    reg.f.nskip_i = value;
    break;
  case GlobalRegSecondBankFields::window_i:
    reg.f.window_i = value;
    break;
  case GlobalRegSecondBankFields::rollover_i:
    reg.f.rollover_i = value;
    break;
  case GlobalRegSecondBankFields::l0offset_i:
    reg.f.l0offset_i = value;
    break;
  case GlobalRegSecondBankFields::offset_i:
    reg.f.offset_i = value;
    break;
  default:
    fprintf(stderr, "No field %s in GlobalRegSecondBank\n", GETNAME(varname));
    return;
    break;
  }
}
uint16_t getValue(const ChannelReg &reg, ChannelRegFields varname) {
  switch (varname) {
  case ChannelRegFields::sc:
    return reg.f.sc;
    break;
  case ChannelRegFields::sl:
    return reg.f.sl;
    break;
  case ChannelRegFields::st:
    return reg.f.st;
    break;
  case ChannelRegFields::sth:
    return reg.f.sth;
    break;
  case ChannelRegFields::sm:
    return reg.f.sm;
    break;
  case ChannelRegFields::smx:
    return reg.f.smx;
    break;
  case ChannelRegFields::sd:
    return reg.f.sd;
    break;
  case ChannelRegFields::sz10b:
    return reg.f.sz10b;
    break;
  case ChannelRegFields::sz8b:
    return reg.f.sz8b;
    break;
  case ChannelRegFields::sz6b:
    return reg.f.sz6b;
    break;
  default:
    fprintf(stderr, "No field %s in channelReg\n", GETNAME(varname));
    return 0;
    break;
  }
}
uint16_t getValue(const GlobalRegFirstBank &reg, GlobalRegFirstBankFields varname) {
  switch (varname) {
  case GlobalRegFirstBankFields::sp:
    return reg.f.sp;
    break;
  case GlobalRegFirstBankFields::sdp:
    return reg.f.sdp;
    break;
  case GlobalRegFirstBankFields::sbmx:
    return reg.f.sbmx;
    break;
  case GlobalRegFirstBankFields::sbft:
    return reg.f.sbft;
    break;
  case GlobalRegFirstBankFields::sbfp:
    return reg.f.sbfp;
    break;
  case GlobalRegFirstBankFields::sbfm:
    return reg.f.sbfm;
    break;
  case GlobalRegFirstBankFields::slg:
    return reg.f.slg;
    break;
  case GlobalRegFirstBankFields::sm: // WARNING! MSB-first value, 6 bit
    return converterMSBLSB(reg.f.sm) >> (16 - 6);
    break;
  case GlobalRegFirstBankFields::scmx:
    return reg.f.scmx;
    break;
  case GlobalRegFirstBankFields::sfa:
    return reg.f.sfa;
    break;
  case GlobalRegFirstBankFields::sfam:
    return reg.f.sfam;
    break;
  case GlobalRegFirstBankFields::st: // WARNING! MSB-first value, 2 bit
    return converterMSBLSB(reg.f.st) >> (16 - 2);
    break;
  case GlobalRegFirstBankFields::sfm:
    return reg.f.sfm;
    break;
  case GlobalRegFirstBankFields::sg: // WARNING! MSB-first value, 3 bit
    return converterMSBLSB(reg.f.sg) >> (16 - 3);
    break;
  case GlobalRegFirstBankFields::sng:
    return reg.f.sng;
    break;
  case GlobalRegFirstBankFields::stot:
    return reg.f.stot;
    break;
  case GlobalRegFirstBankFields::sttt:
    return reg.f.sttt;
    break;
  case GlobalRegFirstBankFields::ssh:
    return reg.f.ssh;
    break;
  case GlobalRegFirstBankFields::stc: // WARNING! MSB-first value, 2 bit
    return converterMSBLSB(reg.f.stc) >> (16 - 2);
    break;
  case GlobalRegFirstBankFields::sdt: // WARNING! MSB-first value, 10 bit
    return converterMSBLSB(reg.f.sdt) >> (16 - 10);
    break;
  case GlobalRegFirstBankFields::sdp10: // WARNING! MSB-first value, 10 bit
    return converterMSBLSB(reg.f.sdp10) >> (16 - 10);
    break;
  case GlobalRegFirstBankFields::sc10b:
    return reg.f.sc10b;
    break;
  case GlobalRegFirstBankFields::sc8b:
    return reg.f.sc8b;
    break;
  case GlobalRegFirstBankFields::sc6b:
    return reg.f.sc6b;
    break;
  case GlobalRegFirstBankFields::s8b:
    return reg.f.s8b;
    break;
  case GlobalRegFirstBankFields::s6b:
    return reg.f.s6b;
    break;
  case GlobalRegFirstBankFields::s10b:
    return reg.f.s10b;
    break;
  case GlobalRegFirstBankFields::sdcks:
    return reg.f.sdcks;
    break;
  case GlobalRegFirstBankFields::sdcka:
    return reg.f.sdcka;
    break;
  case GlobalRegFirstBankFields::sdck6b:
    return reg.f.sdck6b;
    break;
  case GlobalRegFirstBankFields::sdrv:
    return reg.f.sdrv;
    break;
  case GlobalRegFirstBankFields::stpp:
    return reg.f.stpp;
    break;
  case GlobalRegFirstBankFields::slvs:
    return reg.f.slvs;
    break;
  case GlobalRegFirstBankFields::s32:
    return reg.f.s32;
    break;
  case GlobalRegFirstBankFields::stcr:
    return reg.f.stcr;
    break;
  case GlobalRegFirstBankFields::ssart:
    return reg.f.ssart;
    break;
  case GlobalRegFirstBankFields::srec:
    return reg.f.srec;
    break;
  case GlobalRegFirstBankFields::stlc:
    return reg.f.stlc;
    break;
  case GlobalRegFirstBankFields::sbip:
    return reg.f.sbip;
    break;
  case GlobalRegFirstBankFields::srat:
    return reg.f.srat;
    break;
  case GlobalRegFirstBankFields::sfrst:
    return reg.f.sfrst;
    break;
  case GlobalRegFirstBankFields::slvsbc:
    return reg.f.slvsbc;
    break;
  case GlobalRegFirstBankFields::slvstp:
    return reg.f.slvstp;
    break;
  case GlobalRegFirstBankFields::slvstk:
    return reg.f.slvstk;
    break;
  case GlobalRegFirstBankFields::slvsdt:
    return reg.f.slvsdt;
    break;
  case GlobalRegFirstBankFields::slvsart:
    return reg.f.slvsart;
    break;
  case GlobalRegFirstBankFields::slvstki:
    return reg.f.slvstki;
    break;
  case GlobalRegFirstBankFields::slvsena:
    return reg.f.slvsena;
    break;
  case GlobalRegFirstBankFields::slvs6b:
    return reg.f.slvs6b;
    break;
  case GlobalRegFirstBankFields::sL0enaV:
    return reg.f.sL0enaV;
    break;
  case GlobalRegFirstBankFields::slh:
    return reg.f.slh;
    break;
  case GlobalRegFirstBankFields::slxh:
    return reg.f.slxh;
    break;
  case GlobalRegFirstBankFields::stgc:
    return reg.f.stgc;
    break;
  case GlobalRegFirstBankFields::reset:
    return reg.f.reset;
    break;
  default:
    fprintf(stderr, "No field %s in GlobalRegFirstBank\n", GETNAME(varname));
    return 0;
    break;
  }
}
uint16_t getValue(const GlobalRegSecondBank &reg, GlobalRegSecondBankFields varname) {
  switch (varname) {

  case GlobalRegSecondBankFields::nskipm_i:
    return reg.f.nskipm_i;
    break;
  case GlobalRegSecondBankFields::sL0cktest:
    return reg.f.sL0cktest;
    break;
  case GlobalRegSecondBankFields::sL0dckinv:
    return reg.f.sL0dckinv;
    break;
  case GlobalRegSecondBankFields::sL0ckinv:
    return reg.f.sL0ckinv;
    break;
  case GlobalRegSecondBankFields::sL0ena:
    return reg.f.sL0ena;
    break;
  case GlobalRegSecondBankFields::truncate_i:
    return reg.f.truncate_i;
    break;
  case GlobalRegSecondBankFields::nskip_i:
    return reg.f.nskip_i;
    break;
  case GlobalRegSecondBankFields::window_i:
    return reg.f.window_i;
    break;
  case GlobalRegSecondBankFields::rollover_i:
    return reg.f.rollover_i;
    break;
  case GlobalRegSecondBankFields::l0offset_i:
    return reg.f.l0offset_i;
    break;
  case GlobalRegSecondBankFields::offset_i:
    return reg.f.offset_i;
    break;
  default:
    fprintf(stderr, "No field %s in GlobalRegSecondBank\n", GETNAME(varname));
    return 0;
    break;
  }
}

} // namespace vmmTypes