; Inno Setup script for NCUT Auto Login (C++)

#define MyAppName "NCUT Auto Login"
#define MyAppVersion "1.8.0"
#define MyAppPublisher "Apple050620312 (GitHub), AI LIFE"
#define MyAppURL "https://github.com/apple050620312/NCUT-Internet-Auto-Login"
#define MyAppExeName "NCUTAutoLogin.exe"

[Setup]
AppId={{D0D6C6B7-2F35-49E6-8A74-6C1C6A4C7C21}}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
DefaultDirName={autopf}\NCUTAutoLogin
DefaultGroupName=NCUT Auto Login
DisableProgramGroupPage=yes
OutputDir=installer\dist
OutputBaseFilename=NCUTAutoLogin-Setup
Compression=lzma
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=admin
LanguageDetectionMethod=uilanguage

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
; To enable Traditional Chinese UI, install the ChineseTraditional.isl
; translation into your Inno Setup installation and then uncomment below:
; Name: "chinesetrad"; MessagesFile: "compiler:Languages\\ChineseTraditional.isl"

[Tasks]
Name: "desktopicon"; Description: "Create desktop shortcut"; GroupDescription: "Shortcuts:"; Flags: unchecked
Name: "classic"; Description: "Install Classic Win32 version"; GroupDescription: "Components:"; Flags: unchecked
Name: "qtmodern"; Description: "Install Qt modern version"; GroupDescription: "Components:"; Flags: checkedonce

[Files]
; The build script ensures binaries exist in ..\cpp\build and Qt deploy dir.
; Classic Win32
Source: "..\cpp\build\NCUTAutoLogin.exe"; DestDir: "{app}\Classic"; Flags: ignoreversion; Tasks: classic
Source: "..\cpp\build\NCUTAutoLoginSvc.exe"; DestDir: "{app}\Classic"; Flags: ignoreversion; Tasks: classic
; Qt modern (pre-deployed by windeployqt into installer\qtdeploy)
Source: "qtdeploy\*"; DestDir: "{app}\Qt"; Flags: recursesubdirs ignoreversion; Tasks: qtmodern

[Icons]
; Avoid using '/' in icon names (invalid in Windows filenames)
Name: "{group}\NCUT Auto Login (Classic)"; Filename: "{app}\Classic\{#MyAppExeName}"; Tasks: classic
Name: "{group}\NCUT Auto Login (Qt)"; Filename: "{app}\Qt\NCUTAutoLoginQt.exe"; Tasks: qtmodern
Name: "{commondesktop}\NCUT Auto Login (Classic)"; Filename: "{app}\Classic\{#MyAppExeName}"; Tasks: desktopicon and classic
Name: "{commondesktop}\NCUT Auto Login (Qt)"; Filename: "{app}\Qt\NCUTAutoLoginQt.exe"; Tasks: desktopicon and qtmodern

[Run]
Filename: "{app}\Classic\{#MyAppExeName}"; Description: "Launch NCUT Auto Login (Classic)"; Flags: nowait postinstall skipifsilent; Tasks: classic
Filename: "{app}\Qt\NCUTAutoLoginQt.exe"; Description: "Launch NCUT Auto Login (Qt)"; Flags: nowait postinstall skipifsilent; Tasks: qtmodern

