#include <cstdio>
#include <memory>
#include <vector>
using std::vector;

#include <QApplication>
#include <QMetaType>

#include "mainWindow.h"
#include "multiBoardRunCoordinator.h"
#include "stmCommunication.h"
#include "version.h"
#include "vmmConfig.h"
#include "vmmTypes.h"

void printBytesWritten() {
  printf("BytesWritten signal\n");
}

int main(int argc, char **argv) {
  auto app = new QApplication(argc, argv);

  printf("Current version: %s\n", PROJECT_VERSION);
  printf("Git commit hash: %s\n", GIT_HASH);

  qRegisterMetaType<vmmTypes::ChannelRegFields>();
  qRegisterMetaType<vmmTypes::GlobalRegFirstBank>();
  qRegisterMetaType<vmmTypes::GlobalRegSecondBank>();
  qRegisterMetaType<vmmConfig>();

  vector<std::unique_ptr<MainWindow>> windows;
  auto coordinator = std::make_unique<MultiBoardRunCoordinator>();
  windows.reserve(3);
  for (int i = 0; i < 3; ++i) {
    auto window = std::make_unique<MainWindow>();
    window->setBoardIndex(i);
    window->setSynchronizedMode(true);
    window->setWindowTitle(QString("VMM Configurer: board %1").arg(i + 1));
    window->move(60 + i * 80, 60 + i * 40);

    QObject::connect(window.get(), &MainWindow::synchronizedRunStartRequested,
                     coordinator.get(), &MultiBoardRunCoordinator::startRun);
    QObject::connect(window.get(), &MainWindow::synchronizedRunStopRequested,
                     coordinator.get(), &MultiBoardRunCoordinator::stopRun);
    QObject::connect(window.get(), &MainWindow::sliceReady,
                     coordinator.get(), &MultiBoardRunCoordinator::receiveSlice);

    QObject::connect(coordinator.get(), &MultiBoardRunCoordinator::requestSetRunState,
                     window.get(), [windowRef = window.get(), i](int boardIndex, bool running) {
                       if (boardIndex != i)
                         return;
                       windowRef->sendRunCommand(running);
                     });
    QObject::connect(coordinator.get(), &MultiBoardRunCoordinator::requestUiSetRunState,
                     window.get(), [windowRef = window.get(), i](int boardIndex, bool running) {
                       if (boardIndex != i)
                         return;
                       windowRef->applySynchronizedRunState(running);
                     });
    QObject::connect(coordinator.get(), &MultiBoardRunCoordinator::statusBarMessageForBoard,
                     window.get(), [windowRef = window.get(), i](int boardIndex, const QString &message) {
                       if (boardIndex != -1 && boardIndex != i)
                         return;
                       windowRef->showStatusMessage(message);
                     });

    window->show();
    windows.push_back(std::move(window));
  }

  return app->exec();
}
