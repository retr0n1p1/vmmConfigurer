#pragma once

// System headers
#include <cstdio>
#include <vector>
using std::vector;

// Qt headers
#include <QApplication>
#include <QButtonGroup>
#include <QComboBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QIntValidator>
#include <QLabel>
#include <QMainWindow>
#include <QMessageBox>
#include <QPushButton>
#include <QSerialPort>
#include <QThread>
#include <QVBoxLayout>
#include <QStatusBar>
#include <QTimer>

#include <QCheckBox>

// Project headers
#include "analyser.h"
#include "channelConfigWidget.h"
#include "configurationManager.h"
#include "generalConfigWidget1.h"
#include "generalConfigWidget2.h"
#include "generalConfigWidget3.h"
#include "rootFileManager.h"
#include "serialPortManager.h"
#include "vmmConfig.h"
#include "vmmTypes.h"
#include "stmCommunication.h"
#include "version.h"
#include "runPreparationManager.h"

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();
  void setBoardIndex(int idx) { boardIndex = idx; }
  void setSynchronizedMode(bool enabled) { synchronizedMode = enabled; }
  void sendRunCommand(bool running) { emit startRun(running); }
  void showStatusMessage(const QString &message) { statusBarMessage(message); }
  void applySynchronizedRunState(bool running) { setSynchronizedRunState(running); }

  // Slots for Gui
private slots:
  void about();
  void checkCustomBaudRatePolicy(int idx);
  void checkCustomDevicePathPolicy(int idx);
  void updateTtyList();
  void setRunNum(int);
  void statusBarUpdate();
  void statusBarMessage(QString message);
signals:

  // Work with Serial Port
private slots:
  void connected(bool isConnected);
  // buttons
  void disconnectButtonEvent();
  void connectButtonEvent();
signals:
  void tty_connect(string tty, int baudrate);
  void tty_disconnect();

  // Work with configuration manager
private slots:
  void updateConfig(bool reset = false);
  void receiveConfig(vmmConfig);
  // buttons
  // TODO maybe add slot and do recieve run/pulser/adc status
  void runStarted();
  void runStopped();
  void startPulserButtonEvent();
  void stopPulserButtonEvent();
  void startAdcMonitorButtonEvent();
  void stopAdcMonitorButtonEvent();
  void startStressTestButtonEvent();
  void stopStressTestButtonEvent();
  void outDirSelectionButtonEvent();
  void saveConfigButtonEvent();
  void loadConfigButtonEvent();
signals:
  void startRun(bool);
  void startPulser(uint32_t);
  void startAdcMonitor(bool);
  void startStressTest(bool);
  void sendConfig(vmmConfig);
  void setOutFile(int, string, bool);
  void saveADCToFile(bool);
  void saveToJson(string filename, vmmConfig config) const;
  void loadFromJson(string filename);
  void synchronizedRunStartRequested(int runNum, QString directory, bool fileOverride, bool saveADC);
  void synchronizedRunStopRequested();
  void sliceReady(int boardIndex, vector<VmmHit> slice);

  // work with Root file IO
private slots:
  void startRunButtonEvent();
  void stopRunButtonEvent();
  void setSynchronizedRunState(bool running);
signals:
  void prepareRun();
  void finishRun();

  // Work with analysers
private slots:
  void updSliceNum(vector<VmmHit>);
  void updSlicesNum(vector<vector<VmmHit>>);
  void updAdcNum(vector<AdcCount>);
  
  // Work with PreparationManager
  private slots:
  void runPrepareButtonEvent();
  signals:
  void startRunPreparation(int, vmmConfig);

// Send last config each n minutes
private slots:
  void setResendConfig(Qt::CheckState state);
#if QT_VERSION < QT_VERSION_CHECK(6, 7, 0)
  void setResendConfig_deprecated(int state);
#endif

  // Private functions
private:
  void setupUI();
  void connectionsInit();
  void resetCounters();

private:
  // Internal variables
  int runnum; // Actual run number
  bool running; // Is run started
  bool synchronizedMode = false;
  int boardIndex = -1;

  // Objects
  SerialPortManager *spmanager = nullptr;
  Analyser *mainAna = nullptr;
  ConfigurationManager *confmanager = nullptr;
  RootFileManager *rootiomanager = nullptr;
  RunPreparationManager *runprepmanager = nullptr;
  // Threads for special objects
  QThread *spmanagerThread = nullptr;
  QThread *confmanagerThread = nullptr;
  QThread *analyserThread = nullptr;
  QThread *rootiomanagerThread = nullptr;
  QThread *runprepmanagerThread = nullptr;

  // Common widgets (do not need to delete at the end)
  QIntValidator *baudRateValidator = nullptr;
  QWidget *mainWidget = nullptr;
  QComboBox *ttyListBox = nullptr;
  QComboBox *ttyBaudRateBox = nullptr;
  QIntValidator *runNumValidator = nullptr;
  // TODO move to variable
  QLineEdit *dirToSaveLineEdit = nullptr;
  QLineEdit *runNumLineEdit = nullptr;
  QCheckBox *doFileOverride = nullptr;
  QCheckBox *doSaveADCToFile = nullptr;

  // Statusbar widgets
  QTimer *statBarUpdTimer = nullptr;
  QStatusBar *statbar = nullptr;
  QLabel *runNumLabel = nullptr;
  QLabel *spillCountLabel = nullptr;
  QLabel *hitCountLabel = nullptr;
  QLabel *adcCountLabel = nullptr;
  uint64_t spillCounter;
  uint64_t hitCounter;
  uint64_t adcCounter;
  QLabel *versionLabel = nullptr;

  // Special widgets (do not need to delete at the end)
  GeneralConfigWidget1 *generalWidget1 = nullptr;
  GeneralConfigWidget2 *generalWidget2 = nullptr;
  GeneralConfigWidget3 *generalWidget3 = nullptr;
  ChannelConfigWidget *channelWidget = nullptr;

  // Buttons (do not need to delete at the end)
  QPushButton *bUpdateTtyList;
  QPushButton *bConnect;
  QPushButton *bDisconnect;
  QPushButton *bSendConfig;
  QPushButton *bHardReset;
  QPushButton *bResetConfWidget;

  QPushButton *bStartRun;
  QPushButton *bStopRun;
  QPushButton *bStartPulser;
  QPushButton *bStopPulser;
  QPushButton *bStartAdcMonitor;
  QPushButton *bStopAdcMonitor;
  QPushButton *bStartStressTest;
  QPushButton *bStopStressTest;
  QPushButton *bStartRunPrep;

  QPushButton *bSaveConfigToFile;
  QPushButton *bLoadConfigToFile;

  QPushButton *bOutDirSelection;

  // Resend config each .. time
  const long long int resendTimerTimeMS =  1000*60*2;
  const bool resendConfigDefaultValue = true;
  QTimer *resendConfigTimer = nullptr;
  QCheckBox* resendConfigCheckbox = nullptr;
};
