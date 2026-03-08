#pragma once

// System headers
#include <cstdio>
#include <vector>
using std::vector;

#include "vmmConfig.h"
#include "vmmTypes.h"

// Qt headers
#include <QCheckBox>
#include <QComboBox>
#include <QGridLayout>
#include <QLabel>
#include <QWidget>
#include <QtGlobal>

class ChannelConfigWidget : public QWidget {
  Q_OBJECT

private:

public:
  explicit ChannelConfigWidget(QWidget *parent = nullptr);
  ~ChannelConfigWidget();
  void readConfig(vmmConfig *const config);
  void writeConfig(vmmConfig *config) const;

private slots:
  void setMasterScL(Qt::CheckState state);
  void setMasterScR(Qt::CheckState state);
  void setMasterSlL(Qt::CheckState state);
  void setMasterSlR(Qt::CheckState state);
  void setMasterStL(Qt::CheckState state);
  void setMasterStR(Qt::CheckState state);
  void setMasterSthL(Qt::CheckState state);
  void setMasterSthR(Qt::CheckState state);
  void setMasterSmL(Qt::CheckState state);
  void setMasterSmR(Qt::CheckState state);
#if QT_VERSION < QT_VERSION_CHECK(6, 7, 0)
  void setMasterScL_deprecated(int state);
  void setMasterScR_deprecated(int state);
  void setMasterSlL_deprecated(int state);
  void setMasterSlR_deprecated(int state);
  void setMasterStL_deprecated(int state);
  void setMasterStR_deprecated(int state);
  void setMasterSthL_deprecated(int state);
  void setMasterSthR_deprecated(int state);
  void setMasterSmL_deprecated(int state);
  void setMasterSmR_deprecated(int state);
#endif

  void setMasterSmxL(int id);
  void setMasterSmxR(int id);
  void setMasterSdL(int id);
  void setMasterSdR(int id);
  // signals:

  // Private functions
private:
  void setupUI();

private:
  int maximalLabelHeight = 17;

  // per-channel
  vector<QCheckBox *> sc;  // large sensor capacitance mode ([0] <∼200 pF, [1] >∼200 pF )
  vector<QCheckBox *> sl;  // leakage current disable [0=enabled]
  vector<QCheckBox *> st;  // 300 fF test capacitor [1=enabled]
  vector<QCheckBox *> sth; // multiplies test capacitor by 10
  vector<QCheckBox *> sm;  // mask enable [1=enabled]
  vector<QComboBox *> smx; // channel monitor mode ( [0] analog output, [1] trimmed threshold))
  vector<QComboBox *> sd;  // trim threshold DAC, 1 mV step ([0:0] trim 0 V, [1:1] trim -29 mV); sd0->sd4
  // vector<QComboBox*> sz10b; // 10-bit ADC offset subtraction; sz10b0->sz10b4
  // vector<QComboBox*> sz8b;  // 8-bit ADC offset subtraction;
  // vector<QComboBox*> sz6b;  // 6-bit ADC offset subtraction;

  // master boxes
  QCheckBox *scMasterL, *scMasterR;
  QCheckBox *slMasterL, *slMasterR;
  QCheckBox *stMasterL, *stMasterR;
  QCheckBox *sthMasterL, *sthMasterR;
  QCheckBox *smMasterL, *smMasterR;
  QComboBox *smxMasterL, *smxMasterR;
  QComboBox *sdMasterL, *sdMasterR;
  // QComboBox *sz10bMasterL, *sz10bMasterR;
  // QComboBox *sz8bMasterL, *sz8bMasterR;
  // QComboBox *sz6bMasterL, *sz6bMasterR;
};