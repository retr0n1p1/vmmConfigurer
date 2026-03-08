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

class GeneralConfigWidget3 : public QWidget {
  Q_OBJECT

public:
  explicit GeneralConfigWidget3(QWidget *parent = nullptr);
  ~GeneralConfigWidget3();
  void readConfig(vmmConfig *const config);
  void writeConfig(vmmConfig *config) const;

  // private slots:
  // signals:

  // Private functions
private:
  void setupUI();

private:
  int maximalLabelHeight = 20;

  QCheckBox *sdp = nullptr;        // disable-at-peak

  QCheckBox *sc10b = nullptr;      // 10-bit ADC conv. time (increase subtracts 60 ns); sc10b0 -> sc10b1
  QCheckBox *sc8b = nullptr;       // 8-bit ADC conv. time (increase subtracts 60 ns) sc8b0 -> sc8b1
  QCheckBox *sc6b = nullptr;       // 6-bit ADC conv. time sc6b0 -> sc6b2
  QCheckBox *sL0enaV = nullptr;    // disable mixed signal functions when L0 enabled
  QCheckBox *nskipm_i = nullptr;   // magic number on BCID - 0xFE8
  QCheckBox *sL0cktest = nullptr;  // enable clocks when L0 core disabled (test)
  QCheckBox *sL0dckinv = nullptr;  // invert BCCLK
  QCheckBox *sL0ckinv = nullptr;   // invert DCK
  QCheckBox *sL0ena = nullptr;     // enable L0 core / reset core & gate clk if 0
  QCheckBox *truncate_i = nullptr; // Max hits per L0; 0 -> 5
  QCheckBox *nskip_i = nullptr;    // Number of L0 triggers to skip on overflow; 0 -> 6
  QCheckBox *window_i = nullptr;   // Size of trigger window; 0 -> 2
  QCheckBox *rollover_i = nullptr; // Channel tagging BC rollover; 0 -> 11
  QCheckBox *l0offset_i = nullptr; // L0 BC offset; 0 -> 11
  QCheckBox *offset_i = nullptr;   // Channel tagging BC offset; 0 -> 11
};
