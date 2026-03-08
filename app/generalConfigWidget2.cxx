#include "generalConfigWidget2.h"

GeneralConfigWidget2::GeneralConfigWidget2(QWidget *parent) : QWidget(parent) {
  sp = new QComboBox(this);      // input charge polarity ([0] negative, [1] positive)
  s32 = new QCheckBox(this);     // skips channels 16-47 and makes 15 and 48 neighbors
  sfa = new QCheckBox(this);     // ART enable (sfa [1])
  s8b = new QCheckBox(this);     // 8-bit ADC conversion mode
  s10b = new QCheckBox(this);    // enables high resolution ADCs (10/8-bit ADC enable)
  sdcks = new QCheckBox(this);   // dual clock edge serialized data enable
  sdcka = new QCheckBox(this);   // dual clock edge serialized ART enable
  sdck6b = new QCheckBox(this);  // dual clock edge serialized 6-bit enable
  sdrv = new QCheckBox(this);    // tristates analog outputs with token, used in analog mode
  slvs = new QCheckBox(this);    // enables direct output IOs
  stcr = new QCheckBox(this);    // enables auto-reset (at the end of the ramp, if no stop occurs)
  ssart = new QCheckBox(this);   // enables ART flag synchronization (trail to next trail)
  sfrst = new QCheckBox(this);   // enables fast reset at 6-b completion
  slvsbc = new QCheckBox(this);  // enable slvs 100 Ω termination on ckbc
  slvstp = new QCheckBox(this);  // enable slvs 100 Ω termination on cktp
  slvstk = new QCheckBox(this);  // enable slvs 100 Ω termination on cktk
  slvsdt = new QCheckBox(this);  // enable slvs 100 Ω termination on ckdt
  slvsart = new QCheckBox(this); // enable slvs 100 Ω termination on ckart
  slvstki = new QCheckBox(this); // enable slvs 100 Ω termination on cktki
  slvsena = new QCheckBox(this); // enable slvs 100 Ω termination on ckena
  slvs6b = new QCheckBox(this);  // enable slvs 100 Ω termination on ck6b
  stgc = new QCheckBox(this);    // extreme charge handling compensation
  stot = new QComboBox(this);    // Works for both stot and stpp (s6b must be disabled)
  sttt = new QCheckBox(this);    // enables direct-output logic (both timing and s6b)
  s6b = new QCheckBox(this);     // enables 6-bit ADC (requires sttt enabled)
  sfam = new QComboBox(this);    // ART mode (sfam [0] timing at threshold, [1] timing at peak)

  setupUI();
}
GeneralConfigWidget2::~GeneralConfigWidget2() {
}

void GeneralConfigWidget2::setupUI() {
  auto mainLayout = new QGridLayout(this);

  // polarity
  auto spLabel = new QLabel(this);
  spLabel->setText("Input charge polarity");
  spLabel->setMaximumHeight(maximalLabelHeight);
  mainLayout->addWidget(spLabel, 0, 0);
  sp->addItem("negative", 0);
  sp->addItem("positive", 1);
  sp->setMaximumWidth(100);
  mainLayout->addWidget(sp, 0, 1);

  // skips channels 16-47 and makes 15 and 48 neighbors
  s32->setMaximumWidth(200);
  s32->setText("Skip central channel (s32)");
  mainLayout->addWidget(s32, 0, 2);

  // ART enable (sfa [1])
  sfa->setMaximumWidth(200);
  sfa->setText("ART enable");
  mainLayout->addWidget(sfa, 0, 3);

  // 8-bit ADC conversion mode
  s8b->setMaximumWidth(200);
  s8b->setText("8-bit ADC conversion mode");
  mainLayout->addWidget(s8b, 1, 0);

  // enables high resolution ADCs (10/8-bit ADC enable)
  s10b->setMaximumWidth(200);
  s10b->setText("enables high resolution ADCs");
  mainLayout->addWidget(s10b, 1, 2);

  // dual clock edge serialized data enable
  sdcks->setMaximumWidth(200);
  sdcks->setText("dual clock edge serialized data");
  mainLayout->addWidget(sdcks, 3, 0);

  // dual clock edge serialized ART enable
  sdcka->setMaximumWidth(200);
  sdcka->setText("dual clock edge serialized ART");
  mainLayout->addWidget(sdcka, 3, 1);

  // dual clock edge serialized 6-bit enable
  sdck6b->setMaximumWidth(200);
  sdck6b->setText("dual clock edge serialized 6-bit");
  mainLayout->addWidget(sdck6b, 3, 2);

  // tristates analog outputs with token, used in analog mode
  sdrv->setMaximumWidth(200);
  sdrv->setText("tristates analog outputs with token");
  mainLayout->addWidget(sdrv, 2, 0);

  // enables direct output IOs
  slvs->setMaximumWidth(200);
  slvs->setText("direct output IOs");
  mainLayout->addWidget(slvs, 0, 5);

  // enables auto-reset (at the end of the ramp, if no stop occurs)
  stcr->setMaximumWidth(200);
  stcr->setText("auto-reset");
  mainLayout->addWidget(stcr, 2, 2);

  // enables ART flag synchronization (trail to next trail)
  ssart->setMaximumWidth(200);
  ssart->setText("ART flag synchronization");
  mainLayout->addWidget(ssart, 2, 3);

  // enables fast reset at 6-b completion
  sfrst->setMaximumWidth(200);
  sfrst->setText("fast reset at 6-b completion");
  mainLayout->addWidget(sfrst, 1, 3);

  // enable slvs 100 Ω termination on ckbc
  slvsbc->setMaximumWidth(200);
  slvsbc->setText("slvs 100 Ω termination on ckbc");
  mainLayout->addWidget(slvsbc, 1, 4);

  // enable slvs 100 Ω termination on cktp
  slvstp->setMaximumWidth(200);
  slvstp->setText("slvs 100 Ω termination on cktp");
  mainLayout->addWidget(slvstp, 1, 5);

  // enable slvs 100 Ω termination on cktk
  slvstk->setMaximumWidth(200);
  slvstk->setText("slvs 100 Ω termination on cktk");
  mainLayout->addWidget(slvstk, 2, 4);

  // enable slvs 100 Ω termination on ckdt
  slvsdt->setMaximumWidth(200);
  slvsdt->setText("slvs 100 Ω termination on ckdt");
  mainLayout->addWidget(slvsdt, 2, 5);

  // enable slvs 100 Ω termination on ckart
  slvsart->setMaximumWidth(200);
  slvsart->setText("slvs 100 Ω termination on ckart");
  mainLayout->addWidget(slvsart, 3, 4);

  // enable slvs 100 Ω termination on cktki
  slvstki->setMaximumWidth(200);
  slvstki->setText("slvs 100 Ω termination on cktki");
  mainLayout->addWidget(slvstki, 3, 5);

  // enable slvs 100 Ω termination on ckena
  slvsena->setMaximumWidth(200);
  slvsena->setText("slvs 100 Ω termination on ckena");
  mainLayout->addWidget(slvsena, 4, 4);

  // enable slvs 100 Ω termination on ck6b
  slvs6b->setMaximumWidth(200);
  slvs6b->setText("slvs 100 Ω termination on ck6b");
  mainLayout->addWidget(slvs6b, 4, 5);

  // extreme charge handling compensation
  stgc->setMaximumWidth(200);
  stgc->setText("extreme charge handling compensation");
  mainLayout->addWidget(stgc, 3, 3);

  // ART mode
  auto sfamLabel = new QLabel(this);
  sfamLabel->setText("ART Mode");
  sfamLabel->setMaximumHeight(maximalLabelHeight);
  mainLayout->addWidget(sfamLabel, 4, 2);
  sfam->addItem("timing at threshold", 0);
  sfam->addItem("timing at peak", 1);
  sfam->setMaximumWidth(200);
  mainLayout->addWidget(sfam, 4, 3);

  // TODO check

  // Works for both stot and stpp (s6b must be disabled)
  auto stotLabel = new QLabel(this);
  stotLabel->setText("monitor multiplexing");
  stotLabel->setMaximumHeight(maximalLabelHeight);
  mainLayout->addWidget(stotLabel, 4, 0);
  stot->addItem("TtP", 0);
  stot->addItem("ToT", 1);
  stot->addItem("PtP", 2);
  stot->addItem("PtT", 3);
  stot->setMaximumWidth(100);
  mainLayout->addWidget(stot, 4, 1);

  // enables direct-output logic (both timing and s6b)
  sttt->setMaximumWidth(200);
  sttt->setText("enables direct-output logic");
  mainLayout->addWidget(sttt, 0, 4);

  // enables 6-bit ADC (requires sttt enabled)
  s6b->setMaximumWidth(200);
  s6b->setText("enables 6-bit ADC");
  mainLayout->addWidget(s6b, 1, 1);
}

void GeneralConfigWidget2::readConfig(vmmConfig *const config) {
  sp->setCurrentIndex(sp->findData(config->getValue(vmmTypes::GlobalRegFirstBankFields::sp)));
  s32->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::s32));
  sfa->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sfa));
  s8b->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::s8b));
  s10b->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::s10b));
  sdcks->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sdcks));
  sdcka->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sdcka));
  sdck6b->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sdck6b));
  sdrv->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sdrv));
  slvs->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::slvs));
  stcr->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::stcr));
  ssart->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::ssart));
  sfrst->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sfrst));
  slvsbc->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::slvsbc));
  slvstp->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::slvstp));
  slvstk->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::slvstk));
  slvsdt->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::slvsdt));
  slvsart->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::slvsart));
  slvstki->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::slvstki));
  slvsena->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::slvsena));
  slvs6b->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::slvs6b));
  stgc->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::stgc));
  sfam->setCurrentIndex(sfam->findData(config->getValue(vmmTypes::GlobalRegFirstBankFields::sfam)));

  auto stotValue = (config->getValue(vmmTypes::GlobalRegFirstBankFields::stpp) << 1) | config->getValue(vmmTypes::GlobalRegFirstBankFields::stot);
  // TODO maybe check s6b during work
  stot->setCurrentIndex(stot->findData(stotValue));

  sttt->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::sttt));
  s6b->setChecked(config->getValue(vmmTypes::GlobalRegFirstBankFields::s6b));
}
void GeneralConfigWidget2::writeConfig(vmmConfig *config) const {
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sp, sp->currentData().toUInt()); // ulonglong maybe ?
  config->setValue(vmmTypes::GlobalRegFirstBankFields::s32, s32->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sfa, sfa->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::s8b, s8b->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::s10b, s10b->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sdcks, sdcks->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sdcka, sdcka->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sdck6b, sdck6b->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sdrv, sdrv->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::slvs, slvs->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::stcr, stcr->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::ssart, ssart->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sfrst, sfrst->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::slvsbc, slvsbc->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::slvstp, slvstp->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::slvstk, slvstk->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::slvsdt, slvsdt->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::slvsart, slvsart->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::slvstki, slvstki->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::slvsena, slvsena->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::slvs6b, slvs6b->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::stgc, stgc->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::sfam, sfam->currentData().toUInt());

  // TODO maybe check s6b during work
  config->setValue(vmmTypes::GlobalRegFirstBankFields::stot, stot->currentData().toUInt() & 0x1);        // ulonglong maybe ?
  config->setValue(vmmTypes::GlobalRegFirstBankFields::stpp, (stot->currentData().toUInt() >> 1) & 0x1); // ulonglong maybe ?

  config->setValue(vmmTypes::GlobalRegFirstBankFields::sttt, sttt->isChecked());
  config->setValue(vmmTypes::GlobalRegFirstBankFields::s6b, s6b->isChecked());

  // config->setValue(vmmTypes::GlobalRegFirstBankFields::stlc, stlc->isChecked());

  // QComboBox *stot = nullptr; // Works for both stot and stpp (s6b must be disabled)
  // //                     // * stpp,stot[00,01,10,11]: TtP,ToT,PtP,PtT
  // //                     // * TtP: threshold-to-peak
  // //                     // * ToT: time-over-threshold
  // //                     // * PtP: pulse-at-peak (10ns) (not available with s10b)
  // //                     // * PtT: peak-to-threshold (not available with s10b)
}