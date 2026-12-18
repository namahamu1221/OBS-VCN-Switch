; SPDX-License-Identifier: GPL-2.0-or-later
#define VcnVersion "0.4.0-beta"
[Setup]
AppId={{236DC0A6-74F8-4BE2-A311-1DE74D91F318}
AppName=OBS VCN Switch
AppVersion={#VcnVersion}
AppPublisher=namahamu1221
AppPublisherURL=https://github.com/namahamu1221/OBS-VCN-Switch
DefaultDirName={commonappdata}\obs-studio\plugins\obs-vcn-switch
DisableDirPage=yes
DisableProgramGroupPage=yes
ArchitecturesAllowed=x64os
ArchitecturesInstallIn64BitMode=x64os
PrivilegesRequired=admin
OutputDir=..\dist
OutputBaseFilename=OBS-VCN-Switch-v{#VcnVersion}-windows-x64-setup
LicenseFile=..\LICENSE
VersionInfoVersion=0.4.0.0
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
CloseApplications=yes
RestartApplications=no
UninstallDisplayName=OBS VCN Switch

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "japanese"; MessagesFile: "compiler:Languages\Japanese.isl"

[CustomMessages]
english.ConfirmOBS=For OBS Studio 33.0.3 (Windows x64). Stop streaming and recording, exit OBS completely, and disable any earlier experimental VCN switching tools before installing. Continue?
japanese.ConfirmOBS=OBS Studio 33.0.3 (Windows x64) 用です。配信・録画を停止してOBSを完全に終了し、以前の試作版を無効化してからインストールしてください。続行しますか？

[Files]
Source: "..\staging\obs-vcn-switch\obs-vcn-switch.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\staging\obs-vcn-switch\data\LICENSE"; DestDir: "{app}\data"; Flags: ignoreversion

[Code]
function InitializeSetup(): Boolean;
begin
  if WizardSilent then
    Result := True
  else
    Result := MsgBox(CustomMessage('ConfirmOBS'), mbConfirmation, MB_YESNO) = IDYES;
end;
