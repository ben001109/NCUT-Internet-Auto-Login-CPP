#include <windows.h>
#include <string>
#include "AppWindow.h"
#include "Config.h"

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int) {
    // Handle elevated tasks invoked via ShellExecute 'runas'
    int argc = 0; LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (argv && argc > 1) {
        std::wstring arg = argv[1];
        if (arg == L"--elevate-install-service") {
            wchar_t exePath[MAX_PATH]{}; GetModuleFileNameW(nullptr, exePath, MAX_PATH);
            std::wstring dir(exePath); size_t pos = dir.find_last_of(L"\\/"); if (pos != std::wstring::npos) dir = dir.substr(0, pos);
            std::wstring svc = dir + L"\\NCUTAutoLoginSvc.exe";
            Config::install_service(svc);
            return 0;
        } else if (arg == L"--elevate-uninstall-service") {
            if (Config::service_exists()) Config::uninstall_service();
            return 0;
        } else if (arg == L"--elevate-clear-autostart") {
            Config::clear_all_autostart();
            return 0;
        }
    }
    AppWindow app;
    if (!app.create(hInstance)) return -1;
    return app.run();
}
