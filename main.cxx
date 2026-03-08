#include <cstdio>
#include <vector>
using std::vector;

#include <QApplication>
#include <QMetaType>

#include "mainWindow.h"
#include "vmmTypes.h"
#include "vmmConfig.h"
#include "stmCommunication.h"

#include "version.h"

void printBytesWritten() {
  printf("BytesWritten signal\n");
}

int main(int argc, char **argv) {
  auto app = new QApplication(argc, argv);
  // TODO setApplicationName / setApplicationVersion

  printf("Current version: %s\n", PROJECT_VERSION);
  printf("Git commit hash: %s\n", GIT_HASH);

  qRegisterMetaType<vmmTypes::ChannelRegFields>();
  qRegisterMetaType<vmmTypes::GlobalRegFirstBank>();
  qRegisterMetaType<vmmTypes::GlobalRegSecondBank>();
  qRegisterMetaType<vmmConfig>();

  MainWindow w;
  w.show();

  return app->exec();
}