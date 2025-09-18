#pragma once

#include <QString>

namespace ServiceWin {
  static constexpr const wchar_t* kServiceName = L"NCUTAutoLoginSvc";

  bool serviceExists();
  bool installService(const QString& svcExePath);
  bool uninstallService();
  bool startService();
  bool stopService();
}

