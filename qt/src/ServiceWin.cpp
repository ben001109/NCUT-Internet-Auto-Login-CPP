#include "ServiceWin.h"

#ifdef _WIN32
#include <windows.h>

static SC_HANDLE openScm() {
  return OpenSCManagerW(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
}

bool ServiceWin::serviceExists() {
  SC_HANDLE scm = openScm(); if (!scm) return false;
  SC_HANDLE svc = OpenServiceW(scm, kServiceName, SERVICE_QUERY_STATUS);
  if (svc) { CloseServiceHandle(svc); CloseServiceHandle(scm); return true; }
  CloseServiceHandle(scm); return false;
}

bool ServiceWin::installService(const QString& svcExePath) {
  SC_HANDLE scm = openScm(); if (!scm) return false;
  std::wstring bin = L"\"" + svcExePath.toStdWString() + L"\"";
  SC_HANDLE svc = CreateServiceW(
      scm, kServiceName, L"NCUT Auto Login Service",
      SERVICE_ALL_ACCESS, SERVICE_WIN32_OWN_PROCESS,
      SERVICE_AUTO_START, SERVICE_ERROR_NORMAL,
      bin.c_str(), nullptr, nullptr, nullptr, nullptr, nullptr);
  if (!svc) { CloseServiceHandle(scm); return false; }
  bool ok = StartServiceW(svc, 0, nullptr) != 0;
  CloseServiceHandle(svc);
  CloseServiceHandle(scm);
  return ok;
}

bool ServiceWin::uninstallService() {
  SC_HANDLE scm = openScm(); if (!scm) return false;
  SC_HANDLE svc = OpenServiceW(scm, kServiceName, DELETE | SERVICE_STOP | SERVICE_QUERY_STATUS);
  if (!svc) { CloseServiceHandle(scm); return false; }
  SERVICE_STATUS ss{}; ControlService(svc, SERVICE_CONTROL_STOP, &ss);
  bool ok = DeleteService(svc) != 0;
  CloseServiceHandle(svc);
  CloseServiceHandle(scm);
  return ok;
}

bool ServiceWin::startService() {
  SC_HANDLE scm = openScm(); if (!scm) return false;
  SC_HANDLE svc = OpenServiceW(scm, kServiceName, SERVICE_START);
  if (!svc) { CloseServiceHandle(scm); return false; }
  bool ok = StartServiceW(svc, 0, nullptr) != 0;
  CloseServiceHandle(svc); CloseServiceHandle(scm);
  return ok;
}

bool ServiceWin::stopService() {
  SC_HANDLE scm = openScm(); if (!scm) return false;
  SC_HANDLE svc = OpenServiceW(scm, kServiceName, SERVICE_STOP);
  if (!svc) { CloseServiceHandle(scm); return false; }
  SERVICE_STATUS ss{}; bool ok = ControlService(svc, SERVICE_CONTROL_STOP, &ss) != 0;
  CloseServiceHandle(svc); CloseServiceHandle(scm);
  return ok;
}
#endif

