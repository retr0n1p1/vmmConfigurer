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
#include <QLineEdit>
#include <QWidget>

#include "vmmConfig.h"
#include "vmmTypes.h"

class GeneralConfigWidget1 : public QWidget {
  Q_OBJECT

public:
  explicit GeneralConfigWidget1(QWidget *parent = nullptr);
  ~GeneralConfigWidget1();
  void readConfig(vmmConfig *const config);
  void writeConfig(vmmConfig *config) const;

  // private slots:
  // signals:

  // Private functions
private:
  void setupUI();

private:
  QIntValidator *m_int1024Validator = nullptr;
  int maximalLabelHeight = 20;
  QComboBox *sg = nullptr;    // gain (0.5, 1, 3, 4.5, 6, 9, 12, 16 mV/fC); see GlobalRegGain; WARNING! MSB-first value
  QComboBox *st = nullptr;    // peaktime (200, 100, 50, 25 ns ); see GlobalRegPeakTime; WARNING! MSB-first value
  QComboBox *stc = nullptr;   // TAC slope adjustment (60, 100, 350, 650 ns ); see GlobalRegTacSlope; WARNING! MSB-first value
  QCheckBox *sng = nullptr;   // neighbor (channel and chip) triggering enable
  QCheckBox *ssh = nullptr;   // enables sub-hysteresis discrimination
  QLineEdit *sdt = nullptr;   // coarse threshold DAC; WARNING! MSB-first value
  QLineEdit *sdp10 = nullptr; // test pulse DAC; WARNING! MSB-first value
  QCheckBox *srec = nullptr;  // enables fast recovery from high charge
  QCheckBox *stlc = nullptr;  // enables mild tail cancellation (when enabled, overrides sbip)
  QCheckBox *sbip = nullptr;  // enables bipolar shape
  QComboBox *srat = nullptr;  // enables timing ramp at threshold
  QCheckBox *sfm = nullptr;   // enables dynamic discharge for AC coupling ([1] enable)
  QCheckBox *sbmx = nullptr;  // routes analog monitor to PDO output
  QCheckBox *sbft = nullptr;  // analog output buffers, [1] enable (TDO)
  QCheckBox *sbfp = nullptr;  // analog output buffers, [1] enable (PDO)
  QCheckBox *sbfm = nullptr;  // analog output buffers, [1] enable (MO)
  QComboBox *slg = nullptr;   // leakage current disable ([0] enabled)
  QComboBox *sm = nullptr;    // monitor multiplexing. IMPORTANT! Also scmx value
  QCheckBox *slh = nullptr;   //  configurable feedback currents (factor 10x)
  QCheckBox *slxh = nullptr;  // configurable feedback currents (factor 100x respectively)
};
