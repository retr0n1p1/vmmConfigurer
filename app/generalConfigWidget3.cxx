#include "generalConfigWidget3.h"

GeneralConfigWidget3::GeneralConfigWidget3(QWidget *parent) : QWidget(parent) {
  sdp = new QCheckBox(this); // disable-at-peak

  sc10b = new QCheckBox(this);   // 10-bit ADC conv. time (increase subtracts 60 ns); sc10b0 -> sc10b1
  sc8b = new QCheckBox(this);    // 8-bit ADC conv. time (increase subtracts 60 ns) sc8b0 -> sc8b1
  sc6b = new QCheckBox(this);    // 6-bit ADC conv. time sc6b0 -> sc6b2
  sL0enaV = new QCheckBox(this); // disable mixed signal functions when L0 enabled

  nskipm_i = new QCheckBox(this);   // magic number on BCID - 0xFE8
  sL0cktest = new QCheckBox(this);  // enable clocks when L0 core disabled (test)
  sL0dckinv = new QCheckBox(this);  // invert BCCLK
  sL0ckinv = new QCheckBox(this);   // invert DCK
  sL0ena = new QCheckBox(this);     // enable L0 core / reset core & gate clk if 0
  truncate_i = new QCheckBox(this); // Max hits per L0; 0 -> 5
  nskip_i = new QCheckBox(this);    // Number of L0 triggers to skip on overflow; 0 -> 6
  window_i = new QCheckBox(this);   // Size of trigger window; 0 -> 2
  rollover_i = new QCheckBox(this); // Channel tagging BC rollover; 0 -> 11
  l0offset_i = new QCheckBox(this); // L0 BC offset; 0 -> 11
  offset_i = new QCheckBox(this);   // Channel tagging BC offset; 0 -> 11

  setupUI();
}
GeneralConfigWidget3::~GeneralConfigWidget3() {
}

void GeneralConfigWidget3::setupUI() {
  auto mainLayout = new QGridLayout(this);

  sdp->setMaximumWidth(150);
  sdp->setText("Disable at peak");
  mainLayout->addWidget(sdp, 0, 0);

  // 10-bit ADC conv. time (increase subtracts 60 ns); sc10b0 -> sc10b1
  sc10b->setMaximumWidth(300);
  sc10b->setText("10-bit ADC conv. time");
  mainLayout->addWidget(sc10b, 0, 1);

  // 8-bit ADC conv. time (increase subtracts 60 ns) sc8b0 -> sc8b1
  sc8b->setMaximumWidth(300);
  sc8b->setText("8-bit ADC conv. time");
  mainLayout->addWidget(sc8b, 0, 2);

  // 6-bit ADC conv. time sc6b0 -> sc6b2
  sc6b->setMaximumWidth(300);
  sc6b->setText("6-bit ADC conv. time");
  mainLayout->addWidget(sc6b, 0, 3);

  // disable mixed signal functions when L0 enabled
  sL0enaV->setMaximumWidth(300);
  sL0enaV->setText("disable mixed signal functions when L0 enabled");
  mainLayout->addWidget(sL0enaV, 1, 0);

  // magic number on BCID - 0xFE8
  nskipm_i->setMaximumWidth(300);
  nskipm_i->setText("magic number on BCID - 0xFE8");
  mainLayout->addWidget(nskipm_i, 1, 1);

  // enable clocks when L0 core disabled (test)
  sL0cktest->setMaximumWidth(300);
  sL0cktest->setText("enable clocks when L0 core disabled (test)");
  mainLayout->addWidget(sL0cktest, 2, 0);

  // invert BCCLK
  sL0dckinv->setMaximumWidth(300);
  sL0dckinv->setText("invert BCCLK");
  mainLayout->addWidget(sL0dckinv, 1, 2);

  // invert DCK
  sL0ckinv->setMaximumWidth(300);
  sL0ckinv->setText("invert DCK");
  mainLayout->addWidget(sL0ckinv, 1, 3);

  // enable L0 core / reset core & gate clk if 0
  sL0ena->setMaximumWidth(300);
  sL0ena->setText("enable L0 core / reset core & gate clk if 0");
  mainLayout->addWidget(sL0ena, 2, 1);

  // Max hits per L0; 0 -> 5
  truncate_i->setMaximumWidth(300);
  truncate_i->setText("Max hits per L0; 0 -> 5");
  mainLayout->addWidget(truncate_i, 2, 2);

  // Number of L0 triggers to skip on overflow; 0 -> 6
  nskip_i->setMaximumWidth(300);
  nskip_i->setText("Number of L0 triggers to skip on overflow; 0 -> 6");
  mainLayout->addWidget(nskip_i, 3, 0);

  // Size of trigger window; 0 -> 2
  window_i->setMaximumWidth(300);
  window_i->setText("Size of trigger window; 0 -> 2");
  mainLayout->addWidget(window_i, 2, 3);

  // Channel tagging BC rollover; 0 -> 11
  rollover_i->setMaximumWidth(300);
  rollover_i->setText("Channel tagging BC rollover; 0 -> 11");
  mainLayout->addWidget(rollover_i, 3, 1);

  // L0 BC offset; 0 -> 11
  l0offset_i->setMaximumWidth(300);
  l0offset_i->setText("L0 BC offset; 0 -> 11");
  mainLayout->addWidget(l0offset_i, 3, 2);

  // Channel tagging BC offset; 0 -> 11
  offset_i->setMaximumWidth(300);
  offset_i->setText("Channel tagging BC offset; 0 -> 11");
  mainLayout->addWidget(offset_i, 3, 3);
}

void GeneralConfigWidget3::readConfig(vmmConfig *const config) {
  sdp->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sdp));

  sc10b->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sc10b));
  sc8b->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sc8b));
  sc6b->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sc6b));
  sL0enaV->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sL0enaV));

  nskipm_i->setChecked(config->getValue(vmmTypes::GlobalRegSecondBankFields::nskipm_i));
  sL0cktest->setChecked(config->getValue(vmmTypes::GlobalRegSecondBankFields::sL0cktest));
  sL0dckinv->setChecked(config->getValue(vmmTypes::GlobalRegSecondBankFields::sL0dckinv));
  sL0ckinv->setChecked(config->getValue(vmmTypes::GlobalRegSecondBankFields::sL0ckinv));
  sL0ena->setChecked(config->getValue(vmmTypes::GlobalRegSecondBankFields::sL0ena));
  truncate_i->setChecked(config->getValue(vmmTypes::GlobalRegSecondBankFields::truncate_i));
  nskip_i->setChecked(config->getValue(vmmTypes::GlobalRegSecondBankFields::nskip_i));
  window_i->setChecked(config->getValue(vmmTypes::GlobalRegSecondBankFields::window_i));
  rollover_i->setChecked(config->getValue(vmmTypes::GlobalRegSecondBankFields::rollover_i));
  l0offset_i->setChecked(config->getValue(vmmTypes::GlobalRegSecondBankFields::l0offset_i));
  offset_i->setChecked(config->getValue(vmmTypes::GlobalRegSecondBankFields::offset_i));
}
void GeneralConfigWidget3::writeConfig(vmmConfig *config) const {
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sdp, sdp->isChecked());

  config->setValue(vmmTypes::GlobalRegFirstBankFields::sc10b, sc10b->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sc8b, sc8b->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sc6b, sc6b->isChecked());

  config->setValue(vmmTypes::GlobalRegFirstBankFields::sL0enaV, sL0enaV->isChecked());

  config->setValue(vmmTypes::GlobalRegSecondBankFields::nskipm_i, nskipm_i->isChecked());
  config->setValue(vmmTypes::GlobalRegSecondBankFields::sL0cktest, sL0cktest->isChecked());
  config->setValue(vmmTypes::GlobalRegSecondBankFields::sL0dckinv, sL0dckinv->isChecked());
  config->setValue(vmmTypes::GlobalRegSecondBankFields::sL0ckinv, sL0ckinv->isChecked());
  config->setValue(vmmTypes::GlobalRegSecondBankFields::sL0ena, sL0ena->isChecked());
  config->setValue(vmmTypes::GlobalRegSecondBankFields::truncate_i, truncate_i->isChecked());
  config->setValue(vmmTypes::GlobalRegSecondBankFields::nskip_i, nskip_i->isChecked());
  config->setValue(vmmTypes::GlobalRegSecondBankFields::window_i, window_i->isChecked());
  config->setValue(vmmTypes::GlobalRegSecondBankFields::rollover_i, rollover_i->isChecked());
  config->setValue(vmmTypes::GlobalRegSecondBankFields::l0offset_i, l0offset_i->isChecked());
  config->setValue(vmmTypes::GlobalRegSecondBankFields::offset_i, offset_i->isChecked());
}