#pragma once
#include <cstdint>
#include <set>
#include <string>

namespace vmmTypes {
enum class GlobalRegPeakTime : uint16_t { peak200ns = 0,
                                          peak100ns = 1,
                                          peak50ns = 2,
                                          peak25ns = 3 };
enum class GlobalRegGain : uint16_t { gain05mvfc = 0,
                                      gain1mvfc = 1,
                                      gain3mvfc = 2,
                                      gain45mvfc = 3,
                                      gain6mvfc = 4,
                                      gain9mvfc = 5,
                                      gain12mvfc = 6,
                                      gain16mvfc = 7 };
double getGainValue(vmmTypes::GlobalRegGain gain);
enum class GlobalRegTacSlope : uint16_t { tac60ns = 0,
                                          tac100ns = 1,
                                          tac350ns = 2,
                                          tac650ns = 3 };
typedef union {
  struct __attribute__((__packed__)) {
    uint16_t sc : 1;    ///< large sensor capacitance mode ([0] <∼200 pF, [1] >∼200 pF )
    uint16_t sl : 1;    ///< leakage current disable [0=enabled]
    uint16_t st : 1;    ///< 300 fF test capacitor [1=enabled]
    uint16_t sth : 1;   ///< multiplies test capacitor by 10
    uint16_t sm : 1;    ///< mask enable [1=enabled]
    uint16_t smx : 1;   ///< channel monitor mode ( [0] analog output, [1] trimmed threshold))
    uint16_t sd : 5;    ///< trim threshold DAC, 1 mV step ([0:0] trim 0 V, [1:1] trim -29 mV); sd0->sd4
    uint16_t sz10b : 5; ///< 10-bit ADC offset subtraction; sz10b0->sz10b4
    uint16_t sz8b : 4;  ///< 8-bit ADC offset subtraction;
    uint16_t sz6b : 3;  ///< 6-bit ADC offset subtraction;
    uint16_t nu : 1;    ///< not used
  } f;
  uint8_t w[3]; // uint32_t w;
} ChannelReg;
enum class ChannelRegFields { sc,
                              sl,
                              st,
                              sth,
                              sm,
                              smx,
                              sd,
                              sz10b,
                              sz8b,
                              sz6b };
void setValue(ChannelReg &reg, ChannelRegFields varname, uint16_t value);
uint16_t getValue(const ChannelReg &reg, ChannelRegFields varname);

typedef union {
  struct __attribute__((__packed__)) {
    uint16_t sp : 1;     ///< input charge polarity ([0] negative, [1] positive)
    uint16_t sdp : 1;    ///< disable-at-peak
    uint16_t sbmx : 1;   ///< routes analog monitor to PDO output
    uint16_t sbft : 1;   ///< analog output buffers, [1] enable (TDO)
    uint16_t sbfp : 1;   ///< analog output buffers, [1] enable (PDO)
    uint16_t sbfm : 1;   ///< analog output buffers, [1] enable (MO)
    uint16_t slg : 1;    ///< leakage current disable ([0] enabled)
    uint16_t sm : 6;     ///< monitor multiplexing. WARNING! MSB-first value
                         ///< * Common monitor: scmx, sm5-sm0 [0 000001 to 000100],
                         ///<   pulser DAC (after pulser switch), threshold DAC, band-
                         ///<   gap reference, temperature sensor)
                         ///< * channel monitor: scmx, sm5-sm0 [1 000000 to 111111],
                         ///<   channels 0 to 63
    uint16_t scmx : 1;   ///< monitor multiplexing
    uint16_t sfa : 1;    ///< ART enable (sfa [1])
    uint16_t sfam : 1;   ///< mode (sfam [0] timing at threshold, [1] timing at peak)
    uint16_t st : 2;     ///< peaktime (200, 100, 50, 25 ns ); see GlobalRegPeakTime; WARNING! MSB-first value
    uint16_t sfm : 1;    ///< enables dynamic discharge for AC coupling ([1] enable)
    uint16_t sg : 3;     ///< gain (0.5, 1, 3, 4.5, 6, 9, 12, 16 mV/fC); see GlobalRegGain; WARNING! MSB-first value
    uint16_t sng : 1;    ///< neighbor (channel and chip) triggering enable
    uint16_t stot : 1;   ///< timing outputs control 1 (s6b must be disabled)
                         ///< * stpp,stot[00,01,10,11]: TtP,ToT,PtP,PtT
                         ///< * TtP: threshold-to-peak
                         ///< * ToT: time-over-threshold
                         ///< * PtP: pulse-at-peak (10ns) (not available with s10b)
                         ///< * PtT: peak-to-threshold (not available with s10b)
    uint16_t sttt : 1;   ///< enables direct-output logic (both timing and s6b)
    uint16_t ssh : 1;    ///< enables sub-hysteresis discrimination
    uint16_t stc : 2;    ///< TAC slope adjustment (60, 100, 350, 650 ns ); see GlobalRegTacSlope; WARNING! MSB-first value
    uint16_t sdt : 10;   ///< coarse threshold DAC; WARNING! MSB-first value
    uint16_t sdp10 : 10; ///< test pulse DAC; WARNING! MSB-first value
    uint16_t sc10b : 2;  ///< 10-bit ADC conv. time (increase subtracts 60 ns); sc10b0 -> sc10b1
    uint16_t sc8b : 2;   ///< 8-bit ADC conv. time (increase subtracts 60 ns) sc8b0 -> sc8b1
    uint16_t sc6b : 3;   ///< 6-bit ADC conv. time sc6b0 -> sc6b2
    uint16_t s8b : 1;    ///< 8-bit ADC conversion mode
    uint16_t s6b : 1;    ///< enables 6-bit ADC (requires sttt enabled)
    uint16_t s10b : 1;   ///< enables high resolution ADCs (10/8-bit ADC enable)
    uint16_t sdcks : 1;  ///< dual clock edge serialized data enable
    uint16_t sdcka : 1;  ///< dual clock edge serialized ART enable
    uint16_t sdck6b : 1; ///< dual clock edge serialized 6-bit enable
    uint16_t sdrv : 1;   ///< tristates analog outputs with token, used in analog mode
    uint16_t stpp : 1;   ///< timing outputs control 2 (s6b must be disabled)
    uint16_t reserved : 5;
    uint16_t slvs : 1;    ///< enables direct output IOs
    uint16_t s32 : 1;     ///< skips channels 16-47 and makes 15 and 48 neighbors
    uint16_t stcr : 1;    ///< enables auto-reset (at the end of the ramp, if no stop occurs)
    uint16_t ssart : 1;   ///< enables ART flag synchronization (trail to next trail)
    uint16_t srec : 1;    ///< enables fast recovery from high charge
    uint16_t stlc : 1;    ///< enables mild tail cancellation (when enabled, overrides sbip)
    uint16_t sbip : 1;    ///< enables bipolar shape
    uint16_t srat : 1;    ///< enables timing ramp at threshold
    uint16_t sfrst : 1;   ///< enables fast reset at 6-b completion
    uint16_t slvsbc : 1;  ///< enable slvs 100 Ω termination on ckbc
    uint16_t slvstp : 1;  ///< enable slvs 100 Ω termination on cktp
    uint16_t slvstk : 1;  ///< enable slvs 100 Ω termination on cktk
    uint16_t slvsdt : 1;  ///< enable slvs 100 Ω termination on ckdt
    uint16_t slvsart : 1; ///< enable slvs 100 Ω termination on ckart
    uint16_t slvstki : 1; ///< enable slvs 100 Ω termination on cktki
    uint16_t slvsena : 1; ///< enable slvs 100 Ω termination on ckena
    uint16_t slvs6b : 1;  ///< enable slvs 100 Ω termination on ck6b
    uint16_t sL0enaV : 1; ///< disable mixed signal functions when L0 enabled
    uint16_t slh : 1;     ///<  configurable feedback currents (factor 10x)
    uint16_t slxh : 1;    ///< configurable feedback currents (factor 100x respectively)
    uint16_t stgc : 1;    ///< extreme charge handling compensation
    uint16_t nu : 5;
    uint16_t reset : 2; ///< Hard reset when both high
  } f;
  uint8_t w[12];
} GlobalRegFirstBank;
enum class GlobalRegFirstBankFields { sp,
                                      sdp,
                                      sbmx,
                                      sbft,
                                      sbfp,
                                      sbfm,
                                      slg,
                                      sm,
                                      scmx,
                                      sfa,
                                      sfam,
                                      st,
                                      sfm,
                                      sg,
                                      sng,
                                      stot,
                                      sttt,
                                      ssh,
                                      stc,
                                      sdt,
                                      sdp10,
                                      sc10b,
                                      sc8b,
                                      sc6b,
                                      s8b,
                                      s6b,
                                      s10b,
                                      sdcks,
                                      sdcka,
                                      sdck6b,
                                      sdrv,
                                      stpp,
                                      slvs,
                                      s32,
                                      stcr,
                                      ssart,
                                      srec,
                                      stlc,
                                      sbip,
                                      srat,
                                      sfrst,
                                      slvsbc,
                                      slvstp,
                                      slvstk,
                                      slvsdt,
                                      slvsart,
                                      slvstki,
                                      slvsena,
                                      slvs6b,
                                      sL0enaV,
                                      slh,
                                      slxh,
                                      stgc,
                                      reset };
void setValue(GlobalRegFirstBank &reg, GlobalRegFirstBankFields varname, uint16_t value);
uint16_t getValue(const GlobalRegFirstBank &reg, GlobalRegFirstBankFields varname);

typedef union {
  struct __attribute__((__packed__)) {
    uint32_t nu0 : 31;
    uint16_t nskipm_i : 1;    ///< magic number on BCID - 0xFE8
    uint16_t sL0cktest : 1;   ///< enable clocks when L0 core disabled (test)
    uint16_t sL0dckinv : 1;   ///< invert BCCLK
    uint16_t sL0ckinv : 1;    ///< invert DCK
    uint16_t sL0ena : 1;      ///< enable L0 core / reset core & gate clk if 0
    uint16_t truncate_i : 6;  ///< Max hits per L0; 0 -> 5
    uint16_t nskip_i : 7;     ///< Number of L0 triggers to skip on overflow; 0 -> 6
    uint16_t window_i : 3;    ///< Size of trigger window; 0 -> 2
    uint16_t rollover_i : 12; ///< Channel tagging BC rollover; 0 -> 11
    uint16_t l0offset_i : 12; ///< L0 BC offset; 0 -> 11
    uint16_t offset_i : 12;   ///< Channel tagging BC offset; 0 -> 11
    uint16_t nu1 : 8;
  } f;
  uint8_t w[12];
} GlobalRegSecondBank;
enum class GlobalRegSecondBankFields { nskipm_i,
                                       sL0cktest,
                                       sL0dckinv,
                                       sL0ckinv,
                                       sL0ena,
                                       truncate_i,
                                       nskip_i,
                                       window_i,
                                       rollover_i,
                                       l0offset_i,
                                       offset_i };
void setValue(GlobalRegSecondBank &reg, GlobalRegSecondBankFields varname, uint16_t value);
uint16_t getValue(const GlobalRegSecondBank &reg, GlobalRegSecondBankFields varname);

int getNChannelTrims();
}; // namespace vmmTypes

// TODO maybe put to separate file
uint8_t converterMSBLSB(uint8_t in);
uint16_t converterMSBLSB(uint16_t in);
uint32_t converterMSBLSB(uint32_t in);
uint64_t converterMSBLSB(uint64_t in);
