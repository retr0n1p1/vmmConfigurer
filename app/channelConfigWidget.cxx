#include "channelConfigWidget.h"

ChannelConfigWidget::ChannelConfigWidget(QWidget *parent) : QWidget(parent) {
  // master widgets
  scMasterL = new QCheckBox(this);
  scMasterR = new QCheckBox(this);
  slMasterL = new QCheckBox(this);
  slMasterR = new QCheckBox(this);
  stMasterL = new QCheckBox(this);
  stMasterR = new QCheckBox(this);
  sthMasterL = new QCheckBox(this);
  sthMasterR = new QCheckBox(this);
  smMasterL = new QCheckBox(this);
  smMasterR = new QCheckBox(this);
  smxMasterL = new QComboBox(this);
  smxMasterR = new QComboBox(this);
  sdMasterL = new QComboBox(this);
  sdMasterR = new QComboBox(this);
  // sz10bMasterL = new QComboBox(this);
  // sz10bMasterR = new QComboBox(this);
  // sz8bMasterL = new QComboBox(this);
  // sz8bMasterR = new QComboBox(this);
  // sz6bMasterL = new QComboBox(this);
  // sz6bMasterR = new QComboBox(this);

  // per-channel widgets
  for (auto i = 0; i < vmmConfig::getNChannels(); i++) {
    sc.push_back(new QCheckBox(this));  // large sensor capacitance mode ([0] <∼200 pF, [1] >∼200 pF )
    sl.push_back(new QCheckBox(this));  // leakage current disable [0=enabled]
    st.push_back(new QCheckBox(this));  // 300 fF test capacitor [1=enabled]
    sth.push_back(new QCheckBox(this)); // multiplies test capacitor by 10
    sm.push_back(new QCheckBox(this));  // mask enable [1=enabled]
    smx.push_back(new QComboBox(this)); // channel monitor mode ( [0] analog output, [1] trimmed threshold))
    sd.push_back(new QComboBox(this));  // trim threshold DAC, 1 mV step ([0:0] trim 0 V, [1:1] trim -29 mV); sd0->sd4
    // sz10b.push_back(new QComboBox(this)); // 10-bit ADC offset subtraction; sz10b0->sz10b4
    // sz8b.push_back(new QComboBox(this));  // 8-bit ADC offset subtraction;
    // sz6b.push_back(new QComboBox(this));  // 6-bit ADC offset subtraction;
  }
  setupUI();

#if QT_VERSION >= QT_VERSION_CHECK(6, 7, 0)
  QObject::connect(scMasterL, &QCheckBox::checkStateChanged, this, &ChannelConfigWidget::setMasterScL);
  QObject::connect(scMasterR, &QCheckBox::checkStateChanged, this, &ChannelConfigWidget::setMasterScR);
  QObject::connect(slMasterL, &QCheckBox::checkStateChanged, this, &ChannelConfigWidget::setMasterSlL);
  QObject::connect(slMasterR, &QCheckBox::checkStateChanged, this, &ChannelConfigWidget::setMasterSlR);
  QObject::connect(stMasterL, &QCheckBox::checkStateChanged, this, &ChannelConfigWidget::setMasterStL);
  QObject::connect(stMasterR, &QCheckBox::checkStateChanged, this, &ChannelConfigWidget::setMasterStR);
  QObject::connect(sthMasterL, &QCheckBox::checkStateChanged, this, &ChannelConfigWidget::setMasterSthL);
  QObject::connect(sthMasterR, &QCheckBox::checkStateChanged, this, &ChannelConfigWidget::setMasterSthR);
  QObject::connect(smMasterL, &QCheckBox::checkStateChanged, this, &ChannelConfigWidget::setMasterSmL);
  QObject::connect(smMasterR, &QCheckBox::checkStateChanged, this, &ChannelConfigWidget::setMasterSmR);
#else
  QObject::connect(scMasterL, &QCheckBox::stateChanged, this, &ChannelConfigWidget::setMasterScL_deprecated);
  QObject::connect(scMasterR, &QCheckBox::stateChanged, this, &ChannelConfigWidget::setMasterScR_deprecated);
  QObject::connect(slMasterL, &QCheckBox::stateChanged, this, &ChannelConfigWidget::setMasterSlL_deprecated);
  QObject::connect(slMasterR, &QCheckBox::stateChanged, this, &ChannelConfigWidget::setMasterSlR_deprecated);
  QObject::connect(stMasterL, &QCheckBox::stateChanged, this, &ChannelConfigWidget::setMasterStL_deprecated);
  QObject::connect(stMasterR, &QCheckBox::stateChanged, this, &ChannelConfigWidget::setMasterStR_deprecated);
  QObject::connect(sthMasterL, &QCheckBox::stateChanged, this, &ChannelConfigWidget::setMasterSthL_deprecated);
  QObject::connect(sthMasterR, &QCheckBox::stateChanged, this, &ChannelConfigWidget::setMasterSthR_deprecated);
  QObject::connect(smMasterL, &QCheckBox::stateChanged, this, &ChannelConfigWidget::setMasterSmL_deprecated);
  QObject::connect(smMasterR, &QCheckBox::stateChanged, this, &ChannelConfigWidget::setMasterSmR_deprecated);
#endif
  QObject::connect(smxMasterL, &QComboBox::currentIndexChanged, this, &ChannelConfigWidget::setMasterSmxL);
  QObject::connect(smxMasterR, &QComboBox::currentIndexChanged, this, &ChannelConfigWidget::setMasterSmxR);
  QObject::connect(sdMasterL, &QComboBox::currentIndexChanged, this, &ChannelConfigWidget::setMasterSdL);
  QObject::connect(sdMasterR, &QComboBox::currentIndexChanged, this, &ChannelConfigWidget::setMasterSdR);
}
ChannelConfigWidget::~ChannelConfigWidget() {
}

void ChannelConfigWidget::setupUI() {
  auto mainLayout = new QGridLayout(this);
  mainLayout->setVerticalSpacing(0);
  
  /*********** Master labels ***********/
  {
    auto channelLabelL1 = new QLabel(this);
    channelLabelL1->setText("channel");
    channelLabelL1->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(channelLabelL1, 0, 0);
    auto scMasterLabelL = new QLabel(this);
    scMasterLabelL->setText("sc");
    scMasterLabelL->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(scMasterLabelL, 0, 1);
    auto slMasterLabelL = new QLabel(this);
    slMasterLabelL->setText("sl");
    slMasterLabelL->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(slMasterLabelL, 0, 2);
    auto stMasterLabelL = new QLabel(this);
    stMasterLabelL->setText("st");
    stMasterLabelL->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(stMasterLabelL, 0, 3);
    auto sthMasterLabelL = new QLabel(this);
    sthMasterLabelL->setText("sth");
    sthMasterLabelL->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(sthMasterLabelL, 0, 4);
    auto smMasterLabelL = new QLabel(this);
    smMasterLabelL->setText("sm");
    smMasterLabelL->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(smMasterLabelL, 0, 5);
    auto smxMasterLabelL = new QLabel(this);
    smxMasterLabelL->setText("smx");
    smxMasterLabelL->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(smxMasterLabelL, 0, 6);
    auto sdMasterLabelL = new QLabel(this);
    sdMasterLabelL->setText("sd");
    sdMasterLabelL->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(sdMasterLabelL, 0, 7);
    auto channelLabelL2 = new QLabel(this);
    channelLabelL2->setText("channel");
    channelLabelL2->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(channelLabelL2, 0, 8);

    auto channelLabelR1 = new QLabel(this);
    channelLabelR1->setText("channel");
    channelLabelR1->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(channelLabelR1, 0, 9);
    auto scMasterLabelR = new QLabel(this);
    scMasterLabelR->setText("sc");
    scMasterLabelR->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(scMasterLabelR, 0, 10);
    auto slMasterLabelR = new QLabel(this);
    slMasterLabelR->setText("sl");
    slMasterLabelR->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(slMasterLabelR, 0, 11);
    auto stMasterLabelR = new QLabel(this);
    stMasterLabelR->setText("st");
    stMasterLabelR->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(stMasterLabelR, 0, 12);
    auto sthMasterLabelR = new QLabel(this);
    sthMasterLabelR->setText("sth");
    sthMasterLabelR->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(sthMasterLabelR, 0, 13);
    auto smMasterLabelR = new QLabel(this);
    smMasterLabelR->setText("sm");
    smMasterLabelR->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(smMasterLabelR, 0, 14);
    auto smxMasterLabelR = new QLabel(this);
    smxMasterLabelR->setText("smx");
    smxMasterLabelR->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(smxMasterLabelR, 0, 15);
    auto sdMasterLabelR = new QLabel(this);
    sdMasterLabelR->setText("sd");
    sdMasterLabelR->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(sdMasterLabelR, 0, 16);
    auto channelLabelR2 = new QLabel(this);
    channelLabelR2->setText("channel");
    channelLabelR2->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(channelLabelR2, 0, 17);

    channelLabelL1->setMaximumWidth(70);
    scMasterLabelL->setMaximumWidth(20);
    slMasterLabelL->setMaximumWidth(20);
    stMasterLabelL->setMaximumWidth(20);
    sthMasterLabelL->setMaximumWidth(20);
    smMasterLabelL->setMaximumWidth(20);
    smxMasterLabelL->setMaximumWidth(110);
    sdMasterLabelL->setMaximumWidth(65);
    channelLabelL2->setMaximumWidth(70);

    channelLabelR1->setMaximumWidth(70);
    scMasterLabelR->setMaximumWidth(20);
    slMasterLabelR->setMaximumWidth(20);
    stMasterLabelR->setMaximumWidth(20);
    sthMasterLabelR->setMaximumWidth(20);
    smMasterLabelR->setMaximumWidth(20);
    smxMasterLabelR->setMaximumWidth(110);
    sdMasterLabelR->setMaximumWidth(65);
    channelLabelR2->setMaximumWidth(70);
  }
  /*********** Master buttons ***********/
  {
    mainLayout->addWidget(scMasterL, 1, 1);
    mainLayout->addWidget(slMasterL, 1, 2);
    mainLayout->addWidget(stMasterL, 1, 3);
    mainLayout->addWidget(sthMasterL, 1, 4);
    mainLayout->addWidget(smMasterL, 1, 5);
    smxMasterL->addItem("analog output", 0);
    smxMasterL->addItem("trimmed threshold", 1);
    smxMasterL->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(smxMasterL, 1, 6);
    for (auto i = 0; i < vmmTypes::getNChannelTrims(); i++)
      sdMasterL->addItem((std::string("-") + std::to_string(i) + string("mV")).c_str(), i);
    sdMasterL->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(sdMasterL, 1, 7);
    mainLayout->addWidget(scMasterR, 1, 10);
    mainLayout->addWidget(slMasterR, 1, 11);
    mainLayout->addWidget(stMasterR, 1, 12);
    mainLayout->addWidget(sthMasterR, 1, 13);
    mainLayout->addWidget(smMasterR, 1, 14);
    smxMasterR->addItem("analog output", 0);
    smxMasterR->addItem("trimmed threshold", 1);
    smxMasterR->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(smxMasterR, 1, 15);
    for (auto i = 0; i < vmmTypes::getNChannelTrims(); i++)
      sdMasterR->addItem((std::string("-") + std::to_string(i) + string("mV")).c_str(), i);
    sdMasterR->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(sdMasterR, 1, 16);

    scMasterL->setMaximumWidth(20);
    slMasterL->setMaximumWidth(20);
    stMasterL->setMaximumWidth(20);
    sthMasterL->setMaximumWidth(20);
    smMasterL->setMaximumWidth(20);
    smxMasterL->setMaximumWidth(110);
    sdMasterL->setMaximumWidth(65);

    scMasterR->setMaximumWidth(20);
    slMasterR->setMaximumWidth(20);
    stMasterR->setMaximumWidth(20);
    sthMasterR->setMaximumWidth(20);
    smMasterR->setMaximumWidth(20);
    smxMasterR->setMaximumWidth(110);
    sdMasterR->setMaximumWidth(65);
  }
  // per-channel
  for (auto ch = 0; ch < vmmConfig::getNChannels(); ch++) {
    int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
    int shift = (ch < nch2) ? 0 : 9;
    auto channelLabel1 = new QLabel(this);
    channelLabel1->setText((std::string("channel ") + std::to_string(ch)).c_str());
    channelLabel1->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(channelLabel1, (ch % nch2) + 2, 0 + shift);
    mainLayout->addWidget(sc.at(ch), (ch % nch2) + 2, 1 + shift);
    mainLayout->addWidget(sl.at(ch), (ch % nch2) + 2, 2 + shift);
    mainLayout->addWidget(st.at(ch), (ch % nch2) + 2, 3 + shift);
    mainLayout->addWidget(sth.at(ch), (ch % nch2) + 2, 4 + shift);
    mainLayout->addWidget(sm.at(ch), (ch % nch2) + 2, 5 + shift);
    smx.at(ch)->addItem("analog output", 0);
    smx.at(ch)->addItem("trimmed threshold", 1);
    smx.at(ch)->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(smx.at(ch), (ch % nch2) + 2, 6 + shift);
    for (auto i = 0; i < vmmTypes::getNChannelTrims(); i++)
      sd.at(ch)->addItem((std::string("-") + std::to_string(i) + string("mV")).c_str(), i);
    sd.at(ch)->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(sd.at(ch), (ch % nch2) + 2, 7 + shift);
    auto channelLabel2 = new QLabel(this);
    channelLabel2->setText((std::string("channel ") + std::to_string(ch)).c_str());
    channelLabel2->setMaximumHeight(maximalLabelHeight);
    mainLayout->addWidget(channelLabel2, (ch % nch2) + 2, 8 + shift);
    channelLabel1->setMaximumWidth(70);
    sc.at(ch)->setMaximumWidth(20);
    sl.at(ch)->setMaximumWidth(20);
    st.at(ch)->setMaximumWidth(20);
    sth.at(ch)->setMaximumWidth(20);
    sm.at(ch)->setMaximumWidth(20);
    smx.at(ch)->setMaximumWidth(110);
    sd.at(ch)->setMaximumWidth(65);
    channelLabel2->setMaximumWidth(70);
  }
}

void ChannelConfigWidget::setMasterScL(Qt::CheckState state) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = 0; ch < nch2; ch++)
    sc.at(ch)->setCheckState(state);
}
void ChannelConfigWidget::setMasterScR(Qt::CheckState state) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = nch2; ch < vmmConfig::getNChannels(); ch++)
    sc.at(ch)->setCheckState(state);
}
void ChannelConfigWidget::setMasterSlL(Qt::CheckState state) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = 0; ch < nch2; ch++)
    sl.at(ch)->setCheckState(state);
}
void ChannelConfigWidget::setMasterSlR(Qt::CheckState state) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = nch2; ch < vmmConfig::getNChannels(); ch++)
    sl.at(ch)->setCheckState(state);
}
void ChannelConfigWidget::setMasterStL(Qt::CheckState state) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = 0; ch < nch2; ch++)
    st.at(ch)->setCheckState(state);
}
void ChannelConfigWidget::setMasterStR(Qt::CheckState state) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = nch2; ch < vmmConfig::getNChannels(); ch++)
    st.at(ch)->setCheckState(state);
}
void ChannelConfigWidget::setMasterSthL(Qt::CheckState state) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = 0; ch < nch2; ch++)
    sth.at(ch)->setCheckState(state);
}
void ChannelConfigWidget::setMasterSthR(Qt::CheckState state) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = nch2; ch < vmmConfig::getNChannels(); ch++)
    sth.at(ch)->setCheckState(state);
}
void ChannelConfigWidget::setMasterSmL(Qt::CheckState state) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = 0; ch < nch2; ch++)
    sm.at(ch)->setCheckState(state);
}
void ChannelConfigWidget::setMasterSmR(Qt::CheckState state) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = nch2; ch < vmmConfig::getNChannels(); ch++)
    sm.at(ch)->setCheckState(state);
}
#if QT_VERSION < QT_VERSION_CHECK(6, 7, 0)
void ChannelConfigWidget::setMasterScL_deprecated(int state) { setMasterScL(static_cast<Qt::CheckState>(state)); };
void ChannelConfigWidget::setMasterScR_deprecated(int state) { setMasterScR(static_cast<Qt::CheckState>(state)); };
void ChannelConfigWidget::setMasterSlL_deprecated(int state) { setMasterSlL(static_cast<Qt::CheckState>(state)); };
void ChannelConfigWidget::setMasterSlR_deprecated(int state) { setMasterSlR(static_cast<Qt::CheckState>(state)); };
void ChannelConfigWidget::setMasterStL_deprecated(int state) { setMasterStL(static_cast<Qt::CheckState>(state)); };
void ChannelConfigWidget::setMasterStR_deprecated(int state) { setMasterStR(static_cast<Qt::CheckState>(state)); };
void ChannelConfigWidget::setMasterSthL_deprecated(int state) { setMasterSthL(static_cast<Qt::CheckState>(state)); };
void ChannelConfigWidget::setMasterSthR_deprecated(int state) { setMasterSthR(static_cast<Qt::CheckState>(state)); };
void ChannelConfigWidget::setMasterSmL_deprecated(int state) { setMasterSmL(static_cast<Qt::CheckState>(state)); };
void ChannelConfigWidget::setMasterSmR_deprecated(int state) { setMasterSmR(static_cast<Qt::CheckState>(state)); };
#endif

void ChannelConfigWidget::setMasterSmxL(int id) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = 0; ch < nch2; ch++)
    smx.at(ch)->setCurrentIndex(id);
}
void ChannelConfigWidget::setMasterSmxR(int id) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = nch2; ch < vmmConfig::getNChannels(); ch++)
    smx.at(ch)->setCurrentIndex(id);
}
void ChannelConfigWidget::setMasterSdL(int id) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = 0; ch < nch2; ch++)
    sd.at(ch)->setCurrentIndex(id);
}
void ChannelConfigWidget::setMasterSdR(int id) {
  int nch2 = std::ceil(vmmConfig::getNChannels() / 2.0); // TODO move to special functions
  for (auto ch = nch2; ch < vmmConfig::getNChannels(); ch++)
    sd.at(ch)->setCurrentIndex(id);
}

void ChannelConfigWidget::readConfig(vmmConfig *const config) {
  for (auto ch = 0; ch < vmmConfig::getNChannels(); ch++) {
    sc.at(ch)->setChecked(config->getValue(vmmTypes::ChannelRegFields::sc, ch));
    sl.at(ch)->setChecked(config->getValue(vmmTypes::ChannelRegFields::sl, ch));
    st.at(ch)->setChecked(config->getValue(vmmTypes::ChannelRegFields::st, ch));
    sth.at(ch)->setChecked(config->getValue(vmmTypes::ChannelRegFields::sth, ch));
    sm.at(ch)->setChecked(config->getValue(vmmTypes::ChannelRegFields::sm, ch));
    smx.at(ch)->setCurrentIndex(smx.at(ch)->findData(config->getValue(vmmTypes::ChannelRegFields::smx, ch)));
    sd.at(ch)->setCurrentIndex(sd.at(ch)->findData(config->getValue(vmmTypes::ChannelRegFields::sd, ch)));
    // sz10b.at(ch)->setCurrentIndex(sz10b.at(ch)->findData(config->getValue(vmmTypes::ChannelRegFields::sz10b, ch)));
    // sz8b.at(ch)->setCurrentIndex(sz8b.at(ch)->findData(config->getValue(vmmTypes::ChannelRegFields::sz8b, ch)));
    // sz6b.at(ch)->setCurrentIndex(sz6b.at(ch)->findData(config->getValue(vmmTypes::ChannelRegFields::sz6b, ch)));
  }
}
void ChannelConfigWidget::writeConfig(vmmConfig *config) const {
  for (auto ch = 0; ch < vmmConfig::getNChannels(); ch++) {
    config->setValue(vmmTypes::ChannelRegFields::sc, ch, sc.at(ch)->isChecked());
    config->setValue(vmmTypes::ChannelRegFields::sl, ch, sl.at(ch)->isChecked());
    config->setValue(vmmTypes::ChannelRegFields::st, ch, st.at(ch)->isChecked());
    config->setValue(vmmTypes::ChannelRegFields::sth, ch, sth.at(ch)->isChecked());
    config->setValue(vmmTypes::ChannelRegFields::sm, ch, sm.at(ch)->isChecked());
    config->setValue(vmmTypes::ChannelRegFields::smx, ch, smx.at(ch)->currentData().toUInt());
    config->setValue(vmmTypes::ChannelRegFields::sd, ch, sd.at(ch)->currentData().toUInt());
    // config->setValue(vmmTypes::ChannelRegFields::sz10b, ch, sz10b.at(ch)->currentData().toUInt());
    // config->setValue(vmmTypes::ChannelRegFields::sz8b, ch, sz8b.at(ch)->currentData().toUInt());
    // config->setValue(vmmTypes::ChannelRegFields::sz6b, ch, sz6b.at(ch)->currentData().toUInt());
  }
}
