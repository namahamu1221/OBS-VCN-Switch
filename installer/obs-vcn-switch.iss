; SPDX-License-Identifier: GPL-2.0-or-later
#define VcnVersion "1.0.0"
[Setup]
AppId={{236DC0A6-74F8-4BE2-A311-1DE74D91F318}
AppName=OBS VCN Switch
AppVersion={#VcnVersion}
AppPublisher=なまはむ | namahamu1221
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
VersionInfoVersion=1.0.0.0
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
english.ConfirmOBS=This plugin is intended for OBS Studio 33.0.3 on Windows x64. Before installing, stop streaming and recording, close OBS completely, and disable other tools that modify VCN assignments. Continue with installation?
japanese.ConfirmOBS=このプラグインはOBS Studio 33.0.3（Windows x64）向けです。インストールする前に配信・録画を停止し、OBSを完全に終了してください。VCN割り当てを変更する他のツールは無効にしてください。インストールを続行しますか？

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
