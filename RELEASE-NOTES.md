# OBS VCN Switch v1.0.0

## 日本語

Twitch Enhanced Broadcastingで使用するAMD Radeonの動画エンコードエンジンを切り替える、無料のOBSプラグインの初の正式版です。

### 主な機能
- VCN 0 / VCN 1への固定指定、SmartAccess Videoによる自動分散
- H.264 / HEVCのエンコーダー数の自動検出とVCN 1の選択制限
- 日本語・英語UI、設定保存、診断結果の表示・コピー
- ZIP・セットアップEXEによる配布、通常はアンインストール不要の上書き更新

### ダウンロード
- **OBS-VCN-Switch-v1.0.0-windows-x64-setup.exe**：通常インストール向け
- **OBS-VCN-Switch-v1.0.0-windows-x64.zip**：手動インストール・ポータブル版向け

対応環境：Windows x64 / OBS Studio 33.0.3。RX 7900 XTXで実機確認済み。
配信・録画を停止し、OBSを完全に終了してからインストールしてください。OBSの「ツール」→「OBS VCN Switch」から設定できます。
インストーラーは未署名です。Windowsで発行元不明と表示される場合があります。配布元をご確認ください。

固定指定は実験的です。他のGPU、1基GPUでの実機動作、30分以上の配信、他のOBSバージョンは未検証です。AV1、通常配信、録画設定は対象外です。

[README・使い方](https://github.com/namahamu1221/OBS-VCN-Switch/blob/v1.0.0/README.md) · [不具合報告](https://github.com/namahamu1221/OBS-VCN-Switch/issues)

## English

The first stable release of OBS VCN Switch, a free OBS plugin for choosing AMD Radeon video encoder engines in Twitch Enhanced Broadcasting.

### Features
- Fixed VCN 0 / VCN 1 assignment and SmartAccess Video automatic assignment
- Automatic H.264 / HEVC encoder instance detection and VCN 1 availability checks
- Japanese and English UI, persistent settings, and copyable diagnostics
- ZIP and setup EXE packages; updates normally require no uninstall

### Downloads
- **OBS-VCN-Switch-v1.0.0-windows-x64-setup.exe**: Standard installation
- **OBS-VCN-Switch-v1.0.0-windows-x64.zip**: Manual or portable installation

Requirements: Windows x64 / OBS Studio 33.0.3. Tested on AMD Radeon RX 7900 XTX.
Stop streaming and recording and close OBS before installation. Open Tools → OBS VCN Switch to configure.
The installer is unsigned; Windows may report an unknown publisher. Verify your download source.

Fixed assignment is experimental. Other GPUs, single-VCN hardware, streams of 30 minutes or longer, and other OBS versions have not been verified. AV1, standard streaming and recording settings are outside the plugin's scope.

[README and instructions](https://github.com/namahamu1221/OBS-VCN-Switch/blob/v1.0.0/README.md) · [Report an issue](https://github.com/namahamu1221/OBS-VCN-Switch/issues)

GPL-2.0-or-later · [なまはむ | namahamu1221](https://x.com/namahamu1221)

[Code signing policy / コード署名ポリシー](https://github.com/namahamu1221/OBS-VCN-Switch/blob/v1.0.0/CODE_SIGNING_POLICY.md) · [Privacy policy / プライバシーポリシー](https://github.com/namahamu1221/OBS-VCN-Switch/blob/v1.0.0/PRIVACY.md)
