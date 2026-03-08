#pragma once

// System headers
#include <cstdio>
#include <vector>
using std::vector;

// Qt headers
#include <QCheckBox>
#include <QComboBox>
#include <QGridLayout>
#include <QLabel>
#include <QWidget>

#include "vmmConfig.h"
#include "vmmTypes.h"

class GeneralConfigWidget2 : public QWidget {
  Q_OBJECT

public:
  explicit GeneralConfigWidget2(QWidget *parent = nullptr);
  ~GeneralConfigWidget2();
  void readConfig(vmmConfig *const config);
  void writeConfig(vmmConfig *config) const;

  // private slots:
  // signals:

  // Private functions
private:
  void setupUI();

private:
  int maximalLabelHeight = 20;
  QComboBox *sp = nullptr;      // input charge polarity ([0] negative, [1] positive)
  QCheckBox *s32 = nullptr;     // skips channels 16-47 and makes 15 and 48 neighbors
  QCheckBox *sfa = nullptr;     // ART enable (sfa [1])
  QCheckBox *s8b = nullptr;     // 8-bit ADC conversion mode
  QCheckBox *s10b = nullptr;    // enables high resolution ADCs (10/8-bit ADC enable)
  QCheckBox *sdcks = nullptr;   // dual clock edge serialized data enable
  QCheckBox *sdcka = nullptr;   // dual clock edge serialized ART enable
  QCheckBox *sdck6b = nullptr;  // dual clock edge serialized 6-bit enable
  QCheckBox *sdrv = nullptr;    // tristates analog outputs with token, used in analog mode
  QCheckBox *slvs = nullptr;    // enables direct output IOs
  QCheckBox *stcr = nullptr;    // enables auto-reset (at the end of the ramp, if no stop occurs)
  QCheckBox *ssart = nullptr;   // enables ART flag synchronization (trail to next trail)
  QCheckBox *sfrst = nullptr;   // enables fast reset at 6-b completion
  QCheckBox *slvsbc = nullptr;  // enable slvs 100 Ω termination on ckbc
  QCheckBox *slvstp = nullptr;  // enable slvs 100 Ω termination on cktp
  QCheckBox *slvstk = nullptr;  // enable slvs 100 Ω termination on cktk
  QCheckBox *slvsdt = nullptr;  // enable slvs 100 Ω termination on ckdt
  QCheckBox *slvsart = nullptr; // enable slvs 100 Ω termination on ckart
  QCheckBox *slvstki = nullptr; // enable slvs 100 Ω termination on cktki
  QCheckBox *slvsena = nullptr; // enable slvs 100 Ω termination on ckena
  QCheckBox *slvs6b = nullptr;  // enable slvs 100 Ω termination on ck6b
  QCheckBox *stgc = nullptr;    // extreme charge handling compensation
  QComboBox *sfam = nullptr;    // ART mode (sfam [0] timing at threshold, [1] timing at peak)

  // TODO check s6b during work
  QComboBox *stot = nullptr; // Works for both stot and stpp (s6b must be disabled)
  //                     // * stpp,stot[00,01,10,11]: TtP,ToT,PtP,PtT
  //                     // * TtP: threshold-to-peak
  //                     // * ToT: time-over-threshold
  //                     // * PtP: pulse-at-peak (10ns) (not available with s10b)
  //                     // * PtT: peak-to-threshold (not available with s10b)
  QCheckBox *sttt = nullptr; // enables direct-output logic (both timing and s6b)
  QCheckBox *s6b = nullptr;  // enables 6-bit ADC (requires sttt enabled)
};
