#include "mainWindow.h"

#include <QDir>
#include <QFileDialog>
#include <QLineEdit>
#include <QSerialPortInfo>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent),
                                          runnum(0), running(false),
                                          baudRateValidator(new QIntValidator(0, 12000000, this)),
                                          runNumValidator(new QIntValidator(0, 1000000 - 1, this)) {
  // Managers and threads
  spmanagerThread = new QThread();
  confmanagerThread = new QThread();
  analyserThread = new QThread();
  rootiomanagerThread = new QThread();
  runprepmanagerThread = new QThread();
  spmanager = new SerialPortManager();
  mainAna = new Analyser();
  confmanager = new ConfigurationManager();
  rootiomanager = new RootFileManager();
  runprepmanager = new RunPreparationManager();

  // Common widgets
  mainWidget = new QWidget(this);
  ttyListBox = new QComboBox(this);
  ttyBaudRateBox = new QComboBox(this);
  dirToSaveLineEdit = new QLineEdit(this);
  runNumLineEdit = new QLineEdit(this);
  doFileOverride = new QCheckBox(this);
  doSaveADCToFile = new QCheckBox(this);

  // Statusbar widgets
  statbar = new QStatusBar(this);
  runNumLabel = new QLabel(this);
  spillCountLabel = new QLabel(this);
  hitCountLabel = new QLabel(this);
  adcCountLabel = new QLabel(this);
  statBarUpdTimer = new QTimer(this);
  versionLabel = new QLabel(this);

  // Buttons
  bUpdateTtyList = new QPushButton("Update tty list");
  bConnect = new QPushButton("Connect");
  bDisconnect = new QPushButton("Disconnect");
  bSendConfig = new QPushButton("Send config");
  bHardReset = new QPushButton("Hard reset");
  bResetConfWidget = new QPushButton("Reset to previous configuration");
  bStartRun = new QPushButton("Start run");
  bStopRun = new QPushButton("Stop run");
  bStartPulser = new QPushButton("Start pulser");
  bStopPulser = new QPushButton("Stop pulser");
  bStartAdcMonitor = new QPushButton("Start ADC monitoring");
  bStopAdcMonitor = new QPushButton("Stop ADC monitoring");
  bStartStressTest = new QPushButton("Start stress test");
  bStopStressTest = new QPushButton("Stop stress test");
  bOutDirSelection = new QPushButton("Select output directory");
  bStartRunPrep = new QPushButton("Start run preparation");
  bSaveConfigToFile = new QPushButton("Save config to file");
  bLoadConfigToFile = new QPushButton("Load config from file");

  // Special widgets
  generalWidget1 = new GeneralConfigWidget1(this);
  generalWidget2 = new GeneralConfigWidget2(this);
  generalWidget3 = new GeneralConfigWidget3(this);
  channelWidget = new ChannelConfigWidget(this);

  // Resend each ...
  resendConfigCheckbox = new QCheckBox(this);
  resendConfigTimer = new QTimer(this);
  resendConfigTimer->setInterval(resendTimerTimeMS);

  setupUI();

  connectionsInit();

  // Thread start
  spmanager->moveToThread(spmanagerThread);
  spmanagerThread->start();
  mainAna->moveToThread(analyserThread);
  analyserThread->start();
  confmanager->moveToThread(confmanagerThread);
  confmanagerThread->start();
  rootiomanager->moveToThread(rootiomanagerThread);
  rootiomanagerThread->start();
  runprepmanager->moveToThread(runprepmanagerThread);
  runprepmanagerThread->start();

  emit bResetConfWidget->clicked(); // TODO maybe replace to special signal
  setStatusBar(statbar);

  resetCounters();
  statBarUpdTimer->start(1000);
  setRunNum(runnum);

  // Resend each
  if (resendConfigDefaultValue)
    resendConfigTimer->start();
}
MainWindow::~MainWindow() {
  // Objects
  spmanagerThread->quit();
  spmanagerThread->wait();
  confmanagerThread->quit();
  confmanagerThread->wait();
  analyserThread->quit();
  analyserThread->wait();
  rootiomanagerThread->quit();
  rootiomanagerThread->wait();
}

void MainWindow::updateTtyList() {
  ttyListBox->clear();
  const auto infos = QSerialPortInfo::availablePorts();
  for (const auto &info : infos) {
    QString line = info.portName();
    if (!info.description().isEmpty())
      line += " (" + info.description() + ")";
    ttyListBox->addItem(line, info.systemLocation());
  }
  ttyListBox->addItem("Custom");
}

void MainWindow::setupUI() {
  resize(1024, 780);

  // General widgets
  auto mainLayout = new QVBoxLayout(mainWidget);
  generalWidget1->setParent(mainWidget);
  generalWidget2->setParent(mainWidget);
  generalWidget3->setParent(mainWidget);
  channelWidget->setParent(mainWidget);

  // Command Tab and the widgets on it
  auto commandTab = new QWidget(mainWidget);
  auto commandTabLayout = new QGridLayout(commandTab);
  commandTab->setLayout(commandTabLayout);

  // Serial port configuration
  auto serialPortGroup = new QGroupBox();
  commandTabLayout->addWidget(serialPortGroup, 0, 1);
  serialPortGroup->setTitle("Serial port");
  auto serialPortGroupLayout = new QGridLayout(serialPortGroup);
  serialPortGroup->setLayout(serialPortGroupLayout);
  bConnect->setMaximumWidth(300);
  bDisconnect->setMaximumWidth(300);
  serialPortGroupLayout->addWidget(bConnect, 3, 1);
  serialPortGroupLayout->addWidget(bDisconnect, 3, 1);
  bDisconnect->hide();
  serialPortGroupLayout->addWidget(bUpdateTtyList, 0, 1);
  // serial port selection widget
  auto ttyListLabel = new QLabel(commandTab);
  ttyListLabel->setText("Serial port:");
  ttyListLabel->setMaximumWidth(300);
  serialPortGroupLayout->addWidget(ttyListLabel, 1, 0);
  ttyListBox->setParent(commandTab);
  updateTtyList();
  serialPortGroupLayout->addWidget(ttyListBox, 1, 1);
  // baud rate selection widget
  auto ttyBaudRateLabel = new QLabel(commandTab);
  ttyBaudRateLabel->setText("Baud rate");
  ttyBaudRateLabel->setMaximumWidth(300);
  serialPortGroupLayout->addWidget(ttyBaudRateLabel, 2, 0);
  ttyBaudRateBox->setParent(commandTab);
  vector<int> baudrates = {9600, 115200, 1000000, 2000000, 4000000, 5000000, 8000000};
  for (auto &b : baudrates)
    ttyBaudRateBox->addItem(std::to_string(b).c_str(), b);
  ttyBaudRateBox->addItem("Custom");
  ttyBaudRateBox->setCurrentIndex(4);
  serialPortGroupLayout->addWidget(ttyBaudRateBox, 2, 1);

  // Run file selection
  auto fileSelectionGroup = new QGroupBox();
  commandTabLayout->addWidget(fileSelectionGroup, 1, 1);
  fileSelectionGroup->setTitle("Output file");
  auto fileSelectionGroupLayout = new QGridLayout(fileSelectionGroup);
  fileSelectionGroup->setLayout(fileSelectionGroupLayout);

  auto dirToSaveLabel = new QLabel(this);
  dirToSaveLabel->setText("Directory to save");
  dirToSaveLabel->setMaximumHeight(30);
  dirToSaveLabel->setMaximumWidth(300);
  fileSelectionGroupLayout->addWidget(dirToSaveLabel, 1, 0);
  dirToSaveLineEdit->setText(QDir::homePath());
  dirToSaveLineEdit->setMaximumWidth(500);
  fileSelectionGroupLayout->addWidget(dirToSaveLineEdit, 1, 1);
  bOutDirSelection->setMaximumWidth(300);
  fileSelectionGroupLayout->addWidget(bOutDirSelection, 0, 1);
  auto runnumLabel = new QLabel(this);
  runnumLabel->setText("Run number");
  runnumLabel->setMaximumHeight(30);
  runnumLabel->setMaximumWidth(300);
  fileSelectionGroupLayout->addWidget(runnumLabel, 2, 0);
  runNumLineEdit->setMaximumWidth(100);
  runNumLineEdit->setValidator(runNumValidator);
  fileSelectionGroupLayout->addWidget(runNumLineEdit, 2, 1);
  doFileOverride->setText("Override file");
  fileSelectionGroupLayout->addWidget(doFileOverride, 3, 0);
  doSaveADCToFile->setText("Save ADC");
  fileSelectionGroupLayout->addWidget(doSaveADCToFile, 3, 1);
  doSaveADCToFile->setChecked(true);

  auto saveLoadGroup = new QGroupBox();
  commandTabLayout->addWidget(saveLoadGroup, 1, 0);
  saveLoadGroup->setTitle("Save / load");
  auto saveLoadGroupLayout = new QGridLayout(saveLoadGroup);
  saveLoadGroup->setLayout(saveLoadGroupLayout);
  saveLoadGroupLayout->addWidget(bSaveConfigToFile, 0, 0);
  saveLoadGroupLayout->addWidget(bLoadConfigToFile, 1, 0);

  auto startRunGroup = new QGroupBox();
  commandTabLayout->addWidget(startRunGroup, 0, 0);
  startRunGroup->setTitle("Command");
  auto startRunGroupLayout = new QGridLayout(startRunGroup);
  startRunGroup->setLayout(startRunGroupLayout);
  startRunGroupLayout->addWidget(bHardReset, 2, 0);
  startRunGroupLayout->addWidget(bSendConfig, 0, 0);
  startRunGroupLayout->addWidget(bStartRun, 1, 0);
  startRunGroupLayout->addWidget(bStopRun, 1, 0);
  bStopRun->hide();

  // technical tab and the widgets on it
  auto technicalTab = new QWidget(mainWidget);
  auto technicalTabLayout = new QGridLayout(technicalTab);
  technicalTab->setLayout(technicalTabLayout);
  technicalTabLayout->addWidget(bResetConfWidget, 0, 0);
  technicalTabLayout->addWidget(bStartPulser, 1, 0);
  technicalTabLayout->addWidget(bStopPulser, 1, 0);
  bStopPulser->hide();
  technicalTabLayout->addWidget(bStartStressTest, 1, 2);
  technicalTabLayout->addWidget(bStopStressTest, 1, 2);
  bStopStressTest->hide();
  technicalTabLayout->addWidget(bStartAdcMonitor, 1, 1);
  technicalTabLayout->addWidget(bStopAdcMonitor, 1, 1);
  bStopAdcMonitor->hide();
  technicalTabLayout->addWidget(bStartRunPrep, 0, 1);
  // Set periodical reload
  resendConfigCheckbox->setMaximumWidth(250);
  resendConfigCheckbox->setText("Resend last config each 2 minutes");
  technicalTabLayout->addWidget(resendConfigCheckbox, 0, 2);
  resendConfigCheckbox->setChecked(resendConfigDefaultValue);

  /* Tabulation widget. Supposed tabs:
   * - Commands
   * - Serial Port config
   * - General registers (main)
   * - General registers (other)
   * - Channel registers
   */
  auto upperTab = new QTabWidget(mainWidget);
  upperTab->addTab(commandTab, "Commands");
  upperTab->addTab(generalWidget1, "Global Registers 1");
  upperTab->addTab(generalWidget2, "Global Registers 2");
  upperTab->addTab(generalWidget3, "Global Registers 3");
  upperTab->addTab(channelWidget, "Channel Registers");
  upperTab->addTab(technicalTab, "Technical");
  mainLayout->addWidget(upperTab);

  auto bottomButtonWidget = new QWidget(mainWidget);
  auto bottomButtonLayout = new QGridLayout(bottomButtonWidget);
  bottomButtonLayout->setVerticalSpacing(0);
  bottomButtonWidget->setLayout(bottomButtonLayout);

  mainLayout->addWidget(bottomButtonWidget);

  mainWidget->setLayout(mainLayout);
  setCentralWidget(mainWidget);

  bSendConfig->setEnabled(false);
  bHardReset->setEnabled(false);

  // Set version and hash to versionLabel
  versionLabel->setText(QString("Version: ") + PROJECT_VERSION + " | git hash: " + GIT_HASH);

  // Status Bar widgets
  statbar->addPermanentWidget(versionLabel);
  statbar->addPermanentWidget(spillCountLabel);
  statbar->addPermanentWidget(hitCountLabel);
  statbar->addPermanentWidget(adcCountLabel);
  statbar->addPermanentWidget(runNumLabel);
}

void MainWindow::outDirSelectionButtonEvent() {
  auto path = QFileDialog::getExistingDirectory(this, "Select output directory",
                                                QDir::homePath(), QFileDialog::ShowDirsOnly);
  dirToSaveLineEdit->setText(path);
}

void MainWindow::about() {
  QMessageBox::about(this, tr("About"), tr("Long"
                                           "About"
                                           "Message"));
}

void MainWindow::connectButtonEvent() {
  auto tty = ttyListBox->currentData().toString().toStdString();
  auto baudrate = ttyBaudRateBox->currentText().toInt();
  emit tty_connect(tty, baudrate);
}
void MainWindow::connected(bool isConnected) {
  // printf("MainWindow::connected(%d)\n", isConnected);
  if (isConnected) {
    bConnect->hide();
    bDisconnect->show();
  } else {
    bConnect->show();
    bDisconnect->hide();
  }
  bSendConfig->setEnabled(isConnected);
  bHardReset->setEnabled(isConnected);
}
void MainWindow::disconnectButtonEvent() {
  emit tty_disconnect();
}

void MainWindow::runStarted() {
  bStopRun->show();
  bStartRun->hide();
  this->update();
  emit startRun(true);
  statusBarMessage("Run started");
  resetCounters();
  running = true;
}
void MainWindow::runStopped() {
  bStartRun->show();
  bStopRun->hide();
  this->update();
  emit startRun(false);
  statusBarMessage("Run stopped");
  running = false;
}
void MainWindow::startPulserButtonEvent() {
  bStartPulser->hide();
  bStopPulser->show();
  emit startPulser(uint32_t(16e6)); // todo add specia/ special field
}
void MainWindow::stopPulserButtonEvent() {
  bStopPulser->hide();
  bStartPulser->show();
  emit startPulser(0);
}
void MainWindow::startAdcMonitorButtonEvent() {
  bStartAdcMonitor->hide();
  bStopAdcMonitor->show();
  emit startAdcMonitor(true);
}
void MainWindow::stopAdcMonitorButtonEvent() {
  bStopAdcMonitor->hide();
  bStartAdcMonitor->show();
  emit startAdcMonitor(false);
}
void MainWindow::startStressTestButtonEvent() {
  bStartStressTest->hide();
  bStopStressTest->show();
  emit startStressTest(true);
}
void MainWindow::stopStressTestButtonEvent() {
  bStopStressTest->hide();
  bStartStressTest->show();
  emit startStressTest(false);
}

void MainWindow::checkCustomBaudRatePolicy(int idx) {
  const bool isCustomBaudRate = !ttyBaudRateBox->itemData(idx).isValid();
  ttyBaudRateBox->setEditable(isCustomBaudRate);
  if (isCustomBaudRate) {
    ttyBaudRateBox->clearEditText();
    ttyBaudRateBox->lineEdit()->setValidator(baudRateValidator);
  }
}

void MainWindow::checkCustomDevicePathPolicy(int idx) {
  const bool isCustomPath = !ttyListBox->itemData(idx).isValid();
  ttyListBox->setEditable(isCustomPath);
  if (isCustomPath)
    ttyListBox->clearEditText();
}

void MainWindow::connectionsInit() {
  // Thread connections
  connect(analyserThread, &QThread::finished, mainAna, &QObject::deleteLater);
  connect(spmanagerThread, &QThread::finished, spmanager, &QObject::deleteLater);
  connect(confmanagerThread, &QThread::finished, confmanager, &QObject::deleteLater);
  connect(rootiomanagerThread, &QThread::finished, rootiomanager, &QObject::deleteLater);
  connect(runprepmanagerThread, &QThread::finished, runprepmanager, &QObject::deleteLater);

  // Connection between childs / managers
  connect(this, &MainWindow::tty_connect, spmanager, &SerialPortManager::connectTTYSet);
  connect(this, &MainWindow::tty_disconnect, spmanager, &SerialPortManager::disconnectTTY);
  connect(spmanager, &SerialPortManager::connectStatus, this, &MainWindow::connected);
  connect(spmanager, &SerialPortManager::messageRead, mainAna, &Analyser::read);
  connect(confmanager, &ConfigurationManager::writeToSerial, spmanager, &SerialPortManager::write, Qt::BlockingQueuedConnection);
  connect(this, &MainWindow::startRun, confmanager, &ConfigurationManager::controlRun);
  connect(this, &MainWindow::startPulser, confmanager, &ConfigurationManager::controlPulser);
  connect(this, &MainWindow::startAdcMonitor, confmanager, &ConfigurationManager::controlAdcMonitor);
  connect(this, &MainWindow::startStressTest, confmanager, &ConfigurationManager::controlStressTest);
  connect(this, &MainWindow::sendConfig, confmanager, &ConfigurationManager::writeConfigToSerial);
  connect(confmanager, &ConfigurationManager::sendConfig, this, &MainWindow::receiveConfig);
  connect(mainAna, &Analyser::writeSlice, rootiomanager, &RootFileManager::writeSlice);
  connect(mainAna, &Analyser::writeAdc, rootiomanager, &RootFileManager::writeAdc);
  connect(rootiomanager, &RootFileManager::sendAllData, mainAna, &Analyser::sendSliceLocked, Qt::BlockingQueuedConnection);
  connect(this, &MainWindow::setOutFile, rootiomanager, &RootFileManager::setOutFile);
  connect(this, &MainWindow::saveADCToFile, rootiomanager, &RootFileManager::saveADCToFile);
  connect(this, &MainWindow::saveToJson, confmanager, &ConfigurationManager::saveToJson);
  connect(this, &MainWindow::loadFromJson, confmanager, &ConfigurationManager::loadFromJson);

  // return configs to main
  connect(runprepmanager, &RunPreparationManager::returnConfigToMain, this, &MainWindow::receiveConfig);

  // run preparation to root file manager
  connect(runprepmanager, &RunPreparationManager::saveRootObjToFile, rootiomanager, &RootFileManager::saveToFile);

  // Buttons to Gui
  connect(bConnect, &QPushButton::clicked, this, &MainWindow::connectButtonEvent);
  connect(bDisconnect, &QPushButton::clicked, this, &MainWindow::disconnectButtonEvent);
  connect(bSendConfig, &QPushButton::clicked, this, &MainWindow::updateConfig);
  connect(bHardReset, &QPushButton::clicked, confmanager, &ConfigurationManager::resendHardReset);
  connect(bUpdateTtyList, &QPushButton::clicked, this, &MainWindow::updateTtyList);
  connect(bStartPulser, &QPushButton::clicked, this, &MainWindow::startPulserButtonEvent);
  connect(bStopPulser, &QPushButton::clicked, this, &MainWindow::stopPulserButtonEvent);
  connect(bStartAdcMonitor, &QPushButton::clicked, this, &MainWindow::startAdcMonitorButtonEvent);
  connect(bStopAdcMonitor, &QPushButton::clicked, this, &MainWindow::stopAdcMonitorButtonEvent);
  connect(bStartStressTest, &QPushButton::clicked, this, &MainWindow::startStressTestButtonEvent);
  connect(bStopStressTest, &QPushButton::clicked, this, &MainWindow::stopStressTestButtonEvent);
  connect(bResetConfWidget, &QPushButton::clicked, confmanager, &ConfigurationManager::returnConfig);
  connect(bOutDirSelection, &QPushButton::clicked, this, &MainWindow::outDirSelectionButtonEvent);

  connect(bSaveConfigToFile, &QPushButton::clicked, this, &MainWindow::saveConfigButtonEvent);
  connect(bLoadConfigToFile, &QPushButton::clicked, this, &MainWindow::loadConfigButtonEvent);

  connect(bStartRun, &QPushButton::clicked, this, &MainWindow::startRunButtonEvent);
  connect(bStopRun, &QPushButton::clicked, this, &MainWindow::stopRunButtonEvent);
  connect(this, &MainWindow::prepareRun, rootiomanager, &RootFileManager::prepareRun);
  connect(this, &MainWindow::finishRun, rootiomanager, &RootFileManager::closeRun);
  connect(rootiomanager, &RootFileManager::runPrepared, this, &MainWindow::runStarted);
  connect(rootiomanager, &RootFileManager::runFinished, this, &MainWindow::runStopped);
  connect(rootiomanager, &RootFileManager::updFileNum, this, &MainWindow::setRunNum);
  // TODO receive during preparation?
  connect(this, &MainWindow::sendConfig, rootiomanager, &RootFileManager::receiveConfig);

  // Status update && statusbar
  connect(mainAna, &Analyser::writeSlice, this, &MainWindow::updSliceNum);
  connect(mainAna, &Analyser::writeAdc, this, &MainWindow::updAdcNum);
  connect(statBarUpdTimer, &QTimer::timeout, this, &MainWindow::statusBarUpdate);

  // Connections for selection boxes
  connect(ttyBaudRateBox, &QComboBox::currentIndexChanged,
          this, &MainWindow::checkCustomBaudRatePolicy);
  connect(ttyListBox, &QComboBox::currentIndexChanged,
          this, &MainWindow::checkCustomDevicePathPolicy);

  // RunPreparation
  connect(runprepmanager, &RunPreparationManager::startAdcMonitor, confmanager, &ConfigurationManager::controlAdcMonitor, Qt::BlockingQueuedConnection);
  connect(runprepmanager, &RunPreparationManager::sendConfig, confmanager, &ConfigurationManager::writeConfigToSerial, Qt::BlockingQueuedConnection);
  connect(runprepmanager, &RunPreparationManager::sendConfig, rootiomanager, &RootFileManager::receiveConfig);
  connect(runprepmanager, &RunPreparationManager::prepareRun, rootiomanager, &RootFileManager::openRunPrepFile, Qt::BlockingQueuedConnection);
  // connect(runprepmanager, &RunPreparationManager::startRun, );
  // connect(runprepmanager, &RunPreparationManager::setRunPrepFile, );
  connect(runprepmanager, &RunPreparationManager::saveADCToFile, rootiomanager, &RootFileManager::saveADCToFile);
  // connect(runprepmanager, &RunPreparationManager::runPrepFinished, );
  connect(mainAna, &Analyser::writeAdc, runprepmanager, &RunPreparationManager::updAdcNum);
  connect(bStartRunPrep, &QPushButton::clicked, this, &MainWindow::runPrepareButtonEvent);
  connect(this, &MainWindow::startRunPreparation, runprepmanager, &RunPreparationManager::startRunPrep);
  connect(runprepmanager, &RunPreparationManager::openRunPrepFile, rootiomanager, &RootFileManager::openRunPrepFile, Qt::BlockingQueuedConnection);
  connect(runprepmanager, &RunPreparationManager::closeRun, rootiomanager, &RootFileManager::closeRun);
  connect(runprepmanager, &RunPreparationManager::writeTrees, rootiomanager, &RootFileManager::writeTrees);

  // Status bar messages
  connect(confmanager, &ConfigurationManager::statusBarMessage, this, &MainWindow::statusBarMessage);
  connect(rootiomanager, &RootFileManager::statusBarMessage, this, &MainWindow::statusBarMessage);
  connect(mainAna, &Analyser::statusBarMessage, this, &MainWindow::statusBarMessage);
  connect(runprepmanager, &RunPreparationManager::statusBarMessage, this, &MainWindow::statusBarMessage);
  connect(spmanager, &SerialPortManager::statusBarMessage, this, &MainWindow::statusBarMessage);

// Resend config button
#if QT_VERSION >= QT_VERSION_CHECK(6, 7, 0)
  QObject::connect(resendConfigCheckbox, &QCheckBox::checkStateChanged, this, &MainWindow::setResendConfig);
#else
  QObject::connect(resendConfigCheckbox, &QCheckBox::stateChanged, this, &MainWindow::setResendConfig_deprecated);
#endif
  connect(resendConfigTimer, &QTimer::timeout, confmanager, &ConfigurationManager::resendLastConfig);
}

void MainWindow::updateConfig(bool reset) {
  auto newConfig = vmmConfig();
  generalWidget1->writeConfig(&newConfig);
  generalWidget2->writeConfig(&newConfig);
  generalWidget3->writeConfig(&newConfig);
  channelWidget->writeConfig(&newConfig);
  // newConfig->printPackageBin(true);
  // newConfig->printPackageHex();
  emit sendConfig(newConfig);
}
void MainWindow::receiveConfig(vmmConfig config) {
  generalWidget1->readConfig(&config);
  generalWidget2->readConfig(&config);
  generalWidget3->readConfig(&config);
  channelWidget->readConfig(&config);
}

void MainWindow::startRunButtonEvent() {
  if (synchronizedMode) {
    this->runnum = runNumLineEdit->text().toUInt();
    emit synchronizedRunStartRequested(runnum,
                                       dirToSaveLineEdit->text(),
                                       doFileOverride->isChecked(),
                                       doSaveADCToFile->isChecked());
    if (doFileOverride->isChecked())
      doFileOverride->setChecked(false);
    return;
  }

  auto dir = dirToSaveLineEdit->text();
  this->runnum = runNumLineEdit->text().toUInt();
  emit setOutFile(runnum,
                  dir.toStdString(),
                  doFileOverride->isChecked());
  if (doFileOverride->isChecked())
    doFileOverride->setChecked(false);
  emit saveADCToFile(doSaveADCToFile->isChecked());
  emit prepareRun();
}
void MainWindow::stopRunButtonEvent() {
  if (synchronizedMode) {
    emit synchronizedRunStopRequested();
    return;
  }
  emit finishRun();
}

void MainWindow::setSynchronizedRunState(bool newRunning) {
  if (newRunning)
    runStarted();
  else
    runStopped();
}

void MainWindow::setRunNum(int runNum) {
  this->runnum = runNum;
  runNumLineEdit->setText(QString::number(runnum));
}
void MainWindow::resetCounters() {
  spillCounter = 0;
  hitCounter = 0;
  adcCounter = 0;
}

void MainWindow::updSliceNum(vector<VmmHit> v) {
  spillCounter++;
  hitCounter += v.size();
  if (synchronizedMode && boardIndex >= 0)
    emit sliceReady(boardIndex, v);
}
void MainWindow::updSlicesNum(vector<vector<VmmHit>> vv) {
  spillCounter += vv.size();
  for (auto &v : vv)
    hitCounter += v.size();
}
void MainWindow::updAdcNum(vector<AdcCount> v) {
  adcCounter += v.size();
}
void MainWindow::statusBarUpdate() {
  if (running)
    runNumLabel->setText(QString("run %1").arg(runnum));
  else
    runNumLabel->setText("(stopped)");
  spillCountLabel->setText(QString("Spills: %1").arg(spillCounter));
  hitCountLabel->setText(QString("hits: %1").arg(hitCounter));
  adcCountLabel->setText(QString("ADC counts: %1").arg(adcCounter));
}
void MainWindow::statusBarMessage(QString message) {
  statbar->showMessage(message, 5000);
}
void MainWindow::runPrepareButtonEvent() {
  auto newConfig = vmmConfig();
  generalWidget1->writeConfig(&newConfig);
  generalWidget2->writeConfig(&newConfig);
  generalWidget3->writeConfig(&newConfig);
  channelWidget->writeConfig(&newConfig);

  auto dir = dirToSaveLineEdit->text();
  emit setOutFile(0, dir.toStdString(),
                  false);

  emit startRunPreparation(100, newConfig);
}

void MainWindow::saveConfigButtonEvent() {
  // TODO put to separated function
  auto newConfig = vmmConfig();
  generalWidget1->writeConfig(&newConfig);
  generalWidget2->writeConfig(&newConfig);
  generalWidget3->writeConfig(&newConfig);
  channelWidget->writeConfig(&newConfig);

  auto path = QFileDialog::getSaveFileName(this, "Save config file", QDir::homePath(), "JSON files (*.json)");
  if (!path.endsWith(".json"))
    path += ".json";
  emit saveToJson(path.toStdString(), newConfig);
}
void MainWindow::loadConfigButtonEvent() {
  auto path = QFileDialog::getOpenFileName(this, "Load config file", QDir::homePath(), "JSON files (*.json)");
  emit loadFromJson(path.toStdString());
}
void MainWindow::setResendConfig(Qt::CheckState state) {
  if (state == Qt::Unchecked)
    resendConfigTimer->stop();
  else
    resendConfigTimer->start();
}
#if QT_VERSION < QT_VERSION_CHECK(6, 7, 0)
void MainWindow::setResendConfig_deprecated(int state) { setResendConfig(static_cast<Qt::CheckState>(state)); };
#endif
