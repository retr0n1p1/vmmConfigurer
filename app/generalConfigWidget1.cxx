#include "generalConfigWidget1.h"
#include <QString>

GeneralConfigWidget1::GeneralConfigWidget1(QWidget *parent) : QWidget(parent),
                                                              m_int1024Validator(new QIntValidator(0, 1023, this)) {
  sg = new QComboBox(this);    // gain (0.5, 1, 3, 4.5, 6, 9, 12, 16 mV/fC); see GlobalRegGain; WARNING! MSB-first value
  st = new QComboBox(this);    // peaktime (200, 100, 50, 25 ns ); see GlobalRegPeakTime; WARNING! MSB-first value
  stc = new QComboBox(this);   // TAC slope adjustment (60, 100, 350, 650 ns ); see GlobalRegTacSlope; WARNING! MSB-first value
  sng = new QCheckBox(this);   // neighbor (channel and chip) triggering enable
  ssh = new QCheckBox(this);   // enables sub-hysteresis discrimination
  sdt = new QLineEdit(this);   // coarse threshold DAC; WARNING! MSB-first value
  sdp10 = new QLineEdit(this); // test pulse DAC; WARNING! MSB-first value
  srec = new QCheckBox(this);  // enables fast recovery from high charge
  stlc = new QCheckBox(this);  // enables mild tail cancellation (when enabled, overrides sbip)
  sbip = new QCheckBox(this);  // enables bipolar shape
  srat = new QComboBox(this);  // enables timing ramp at threshold
  sfm = new QCheckBox(this);   // enables dynamic discharge for AC coupling ([1] enable)
  sbmx = new QCheckBox(this);  // routes analog monitor to PDO output
  sbft = new QCheckBox(this);  // analog output buffers, [1] enable (TDO)
  sbfp = new QCheckBox(this);  // analog output buffers, [1] enable (PDO)
  sbfm = new QCheckBox(this);  // analog output buffers, [1] enable (MO)
  slg = new QComboBox(this);   // leakage current disable ([0] enabled)
  sm = new QComboBox(this);    // monitor multiplexing. Also scmx value

  slh = new QCheckBox(this);  //  configurable feedback currents (factor 10x)
  slxh = new QCheckBox(this); // configurable feedback currents (factor 100x respectively)

  setupUI();
}
GeneralConfigWidget1::~GeneralConfigWidget1() {
};

void GeneralConfigWidget1::setupUI() {
  auto mainLayout = new QGridLayout(this);

  // gain
  auto sgLabel = new QLabel(this);
  sgLabel->setText("Gain");
  sgLabel->setMaximumHeight(maximalLabelHeight);
  mainLayout->addWidget(sgLabel, 0, 0);
  sg->addItem("0.5 mV/fC", static_cast<uint16_t>(vmmTypes::GlobalRegGain::gain05mvfc));
  sg->addItem("1.0 mV/fC", static_cast<uint16_t>(vmmTypes::GlobalRegGain::gain1mvfc));
  sg->addItem("3.0 mV/fC", static_cast<uint16_t>(vmmTypes::GlobalRegGain::gain3mvfc));
  sg->addItem("4.5 mV/fC", static_cast<uint16_t>(vmmTypes::GlobalRegGain::gain45mvfc));
  sg->addItem("6.0 mV/fC", static_cast<uint16_t>(vmmTypes::GlobalRegGain::gain6mvfc));
  sg->addItem("9.0 mV/fC", static_cast<uint16_t>(vmmTypes::GlobalRegGain::gain9mvfc));
  sg->addItem("12.0 mV/fC", static_cast<uint16_t>(vmmTypes::GlobalRegGain::gain12mvfc));
  sg->addItem("16.0 mV/fC", static_cast<uint16_t>(vmmTypes::GlobalRegGain::gain16mvfc));
  sg->setMaximumWidth(100);
  mainLayout->addWidget(sg, 0, 1);

  // peaktime
  auto stLabel = new QLabel(this);
  stLabel->setText("Peak time");
  stLabel->setMaximumHeight(maximalLabelHeight);
  mainLayout->addWidget(stLabel, 1, 0);
  st->addItem("200 ns", static_cast<uint16_t>(vmmTypes::GlobalRegPeakTime::peak200ns));
  st->addItem("100 ns", static_cast<uint16_t>(vmmTypes::GlobalRegPeakTime::peak100ns));
  st->addItem("50 ns", static_cast<uint16_t>(vmmTypes::GlobalRegPeakTime::peak50ns));
  st->addItem("25 ns", static_cast<uint16_t>(vmmTypes::GlobalRegPeakTime::peak25ns));
  st->setMaximumWidth(100);
  mainLayout->addWidget(st, 1, 1);

  // tac slope
  auto scLabel = new QLabel(this);
  scLabel->setText("Tac slope");
  scLabel->setMaximumHeight(maximalLabelHeight);
  mainLayout->addWidget(scLabel, 2, 0);
  stc->addItem("60 ns", static_cast<uint16_t>(vmmTypes::GlobalRegTacSlope::tac60ns));
  stc->addItem("100 ns", static_cast<uint16_t>(vmmTypes::GlobalRegTacSlope::tac100ns));
  stc->addItem("350 ns", static_cast<uint16_t>(vmmTypes::GlobalRegTacSlope::tac350ns));
  stc->addItem("650 ns", static_cast<uint16_t>(vmmTypes::GlobalRegTacSlope::tac650ns));
  stc->setMaximumWidth(100);
  mainLayout->addWidget(stc, 2, 1);

  // Threshold DAC
  auto sdtLabel = new QLabel(this);
  sdtLabel->setText("Threshold DAC");
  sdtLabel->setMaximumHeight(maximalLabelHeight);
  mainLayout->addWidget(sdtLabel, 0, 2);
  sdt->setMaximumWidth(100);
  sdt->setValidator(m_int1024Validator);
  mainLayout->addWidget(sdt, 0, 3);

  // Test pulse DAC
  auto sdp10Label = new QLabel(this);
  sdp10Label->setText("Test pulse DAC");
  sdp10Label->setMaximumHeight(maximalLabelHeight);
  mainLayout->addWidget(sdp10Label, 1, 2);
  sdp10->setMaximumWidth(100);
  sdp10->setValidator(m_int1024Validator);
  mainLayout->addWidget(sdp10, 1, 3);

  sng->setMaximumWidth(150);
  sng->setText("Neighbor logic");
  mainLayout->addWidget(sng, 2, 2);

  ssh->setMaximumWidth(200);
  ssh->setText("Sub-hysteresis discrimination"); // enables sub-hysteresis discrimination
  mainLayout->addWidget(ssh, 2, 5);

  srec->setMaximumWidth(100);
  srec->setText("Fast recovery");
  mainLayout->addWidget(srec, 2, 3);

  stlc->setMaximumWidth(200);
  stlc->setText("mild tail cancellation"); // (when enabled, overrides sbip)
  mainLayout->addWidget(stlc, 2, 4);

  sbip->setMaximumWidth(100);
  sbip->setText("bipolar shape");
  mainLayout->addWidget(sbip, 3, 2);

  auto sratLabel = new QLabel(this);
  sratLabel->setText("Time ramp mode");
  sratLabel->setMaximumHeight(maximalLabelHeight);
  mainLayout->addWidget(sratLabel, 0, 4);
  srat->addItem("timing ramp at peak", 0);
  srat->addItem("timing ramp at threshold", 1);
  srat->setMaximumWidth(200);
  mainLayout->addWidget(srat, 0, 5);

  sfm->setMaximumWidth(200);
  sfm->setText("Dynamic discharge");
  mainLayout->addWidget(sfm, 3, 3);

  // leakage current
  auto slgLabel = new QLabel(this);
  slgLabel->setText("Leakage current");
  slgLabel->setMaximumHeight(maximalLabelHeight);
  mainLayout->addWidget(slgLabel, 3, 0);
  slg->addItem("enabled", 0);
  slg->addItem("disabled", 1);
  slg->setMaximumWidth(100);
  mainLayout->addWidget(slg, 3, 1);

  sbmx->setMaximumWidth(200);
  sbmx->setText("Analog monitor to PDO output");
  mainLayout->addWidget(sbmx, 4, 2);

  sbft->setMaximumWidth(200);
  sbft->setText("analog output buffers (TDO)");
  mainLayout->addWidget(sbft, 4, 3);

  sbfp->setMaximumWidth(200);
  sbfp->setText("analog output buffers (PDO)");
  mainLayout->addWidget(sbfp, 4, 4);

  sbfm->setMaximumWidth(200);
  sbfm->setText("analog output buffers (MO)");
  mainLayout->addWidget(sbfm, 4, 5);

  auto smLabel = new QLabel(this);
  smLabel->setText("Monitoring");
  smLabel->setMaximumHeight(maximalLabelHeight);
  mainLayout->addWidget(smLabel, 4, 0);
  sm->addItem("Disabled", 0);
  sm->addItem("pulser DAC", 1);
  sm->addItem("threshold DAC", 2);
  sm->addItem("band-gap reference", 3);
  sm->addItem("temperature sensor", 4);
  for (auto i = 0; i < 64; i++)
    sm->addItem((std::string("channel ") + std::to_string(i)).c_str(),
                i + 64);
  sm->setMaximumWidth(100);
  mainLayout->addWidget(sm, 4, 1);

  //  configurable feedback currents (factor 10x)
  slh->setMaximumWidth(300);
  slh->setText("configurable feedback currents (factor 10x)");
  mainLayout->addWidget(slh, 3, 4);

  // configurable feedback currents (factor 100x respectively)
  slxh->setMaximumWidth(300);
  slxh->setText("configurable feedback currents (factor 100x)");
  mainLayout->addWidget(slxh, 3, 5);
}

void GeneralConfigWidget1::readConfig(vmmConfig *const config) {
  sg->setCurrentIndex(sg->findData(config->getValue(vmmTypes::GlobalRegFirstBankFields::sg)));
  st->setCurrentIndex(st->findData(config->getValue(vmmTypes::GlobalRegFirstBankFields::st)));
  stc->setCurrentIndex(stc->findData(config->getValue(vmmTypes::GlobalRegFirstBankFields::stc)));

  sng->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sng));
  ssh->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::ssh));

  sdt->setText(QString().setNum(config->getValue(vmmTypes::GlobalRegFirstBankFields::sdt)));
  sdp10->setText(QString().setNum(config->getValue(vmmTypes::GlobalRegFirstBankFields::sdp10)));

  srec->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::srec));
  stlc->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::stlc));
  sbip->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sbip));

  srat->setCurrentIndex(srat->findData(config->getValue(vmmTypes::GlobalRegFirstBankFields::srat)));

  sfm->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sfm));
  sbmx->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sbmx));
  sbft->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sbft));
  sbfp->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sbfp));
  sbfm->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sbfm));

  slg->setCurrentIndex(slg->findData(config->getValue(vmmTypes::GlobalRegFirstBankFields::slg)));
  auto smValue = config->getValue(vmmTypes::GlobalRegFirstBankFields::sm);
  auto scmxValue = config->getValue(vmmTypes::GlobalRegFirstBankFields::scmx);
  sm->setCurrentIndex(sm->findData(smValue + scmxValue * 64));

  slh->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::slh));
  slxh->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::slxh));
}
void GeneralConfigWidget1::writeConfig(vmmConfig *config) const {
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sg, sg->currentData().toUInt());   // ulonglong maybe ?
  config->setValue(vmmTypes::GlobalRegFirstBankFields::st, st->currentData().toUInt());   // ulonglong maybe ?
  config->setValue(vmmTypes::GlobalRegFirstBankFields::stc, stc->currentData().toUInt()); // ulonglong maybe ?

  config->setValue(vmmTypes::GlobalRegFirstBankFields::sng, sng->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::ssh, ssh->isChecked());

  config->setValue(vmmTypes::GlobalRegFirstBankFields::sdt, sdt->text().toULong());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sdp10, sdp10->text().toULong());

  config->setValue(vmmTypes::GlobalRegFirstBankFields::srec, srec->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::stlc, stlc->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sbip, sbip->isChecked());

  config->setValue(vmmTypes::GlobalRegFirstBankFields::srat, srat->currentData().toUInt()); // ulonglong maybe ?

  config->setValue(vmmTypes::GlobalRegFirstBankFields::sfm, sfm->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sbmx, sbmx->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sbft, sbft->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sbfp, sbfp->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sbfm, sbfm->isChecked());

  config->setValue(vmmTypes::GlobalRegFirstBankFields::slg, slg->currentData().toUInt());      // ulonglong maybe ?
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sm, sm->currentData().toUInt() % 64);   // ulonglong maybe ?
  config->setValue(vmmTypes::GlobalRegFirstBankFields::scmx, sm->currentData().toUInt() >> 6); // ulonglong maybe ?

  config->setValue(vmmTypes::GlobalRegFirstBankFields::slh, slh->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::slxh, slxh->isChecked());
}
