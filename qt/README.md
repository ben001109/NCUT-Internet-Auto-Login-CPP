NCUT Auto Login (Qt) / Qt 版本

Overview / 簡介
- Qt Widgets application with modern UI: tabs (Dashboard/Settings/Logs), tray, dark theme, auto-apply settings.
  使用 Qt Widgets 的現代化介面：分頁（儀表板/設定/日誌）、系統匣、深色主題、即時套用設定。
- Uses Qt Network for captive-portal login, QTcpSocket for connectivity check.
  透過 Qt Network 進行校園網登入，並以 QTcpSocket 檢查網路連通。
- Config stored via QSettings (INI) in AppConfigLocation. Windows credentials are encrypted via DPAPI.
  設定以 QSettings（INI）存於 AppConfigLocation；Windows 端會用 DPAPI 加密憑證。

Build (Windows) / 建置（Windows）
1) Install Qt (Qt 6 preferred) with MinGW or MSVC matching your toolchain.
   安裝 Qt（建議 Qt 6），選擇與工具鏈相符的 MinGW 或 MSVC。
2) CMake build:
   - cmake -S qt -B qt/build -DCMAKE_PREFIX_PATH="<Qt prefix>" -DCMAKE_BUILD_TYPE=Release
   - cmake --build qt/build --config Release
   CMake 建置如上。
3) Deploy (Windows): use windeployqt on NCUTAutoLoginQt.exe to copy Qt DLLs.
   佈署（Windows）：對 NCUTAutoLoginQt.exe 執行 windeployqt 以複製 Qt DLL。

Features / 功能
- Dashboard: Start/Stop monitoring with live status.
  儀表板：開始/停止監控與即時狀態。
- Settings: Account/Password, Language (English/繁體中文), Dark mode, Start minimized, Close X to tray, Autostart (None/Registry).
  設定：帳號/密碼、語言（English/繁體中文）、深色模式、啟動最小化、按 X 收到匣、開機自啟（無/登錄表）。
- Logs: realtime log output and log file in AppLocalDataLocation.
  日誌：即時輸出與檔案記錄（AppLocalDataLocation）。
- Tray: Show, Start/Stop, Dark mode toggle, Exit.
  系統匣：顯示、開始/停止、切換深色模式、離開。

Notes / 注意事項
- Service autostart is marked TODO; registry autostart is implemented.
  服務自啟目前標註為 TODO；登錄表自啟已實作。
- You can migrate the previous Windows service if needed by porting service code or leaving the existing service binary.
  如需沿用既有的 Windows 服務，可移植服務程式碼或保留既有服務執行檔。
