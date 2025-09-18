#include <QApplication>
#include <QStyleFactory>
#include "MainWindow.h"
#include "ServiceWin.h"
#include "Config.h"
#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char** argv) {
  QApplication app(argc, argv);
  QApplication::setOrganizationName("NCUT");
  QApplication::setApplicationName("NCUTAutoLoginQt");
  QApplication::setStyle(QStyleFactory::create("Fusion"));

  // Handle elevated tasks
#ifdef _WIN32
  const QStringList args = app.arguments();
  if (args.size() > 1) {
    if (args.at(1) == "--elevate-clear-autostart") {
      Config::clearAllAutostart();
      return 0;
    } else if (args.at(1) == "--elevate-install-service") {
      wchar_t exe[MAX_PATH]{}; GetModuleFileNameW(nullptr, exe, MAX_PATH);
      QString dir = QString::fromWCharArray(exe);
      int p = dir.lastIndexOf(QChar('\x5C')); if (p!=-1) dir = dir.left(p);
      QString svc = dir + "/NCUTAutoLoginSvc.exe";
      ServiceWin::installService(svc);
      return 0;
    } else if (args.at(1) == "--elevate-uninstall-service") {
      if (ServiceWin::serviceExists()) ServiceWin::uninstallService();
      return 0;
    }
  }
#endif

  MainWindow w; w.show();
  return app.exec();
}
