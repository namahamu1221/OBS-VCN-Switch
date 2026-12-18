# OBS VCN Switch

**Radeonの動画エンコード負荷を、使いたいエンジンに切り替える。**  
Choose which AMD video encoder engine OBS Enhanced Broadcasting uses.

[日本語](#日本語) | [English](#english) | [詳細ガイド / Detailed guide](DETAILS.md)

## 日本語

TwitchのEnhanced Broadcasting向けの無料OBSプラグインです。RadeonのインスタントリプレイとOBS配信のエンコード負荷を分けたいときや、自動分散したいときに使えます。配信画質・録画設定は変更しません。

### ダウンロード

**[GitHub Releases — ダウンロードページ](https://github.com/namahamu1221/OBS-VCN-Switch/releases)**

| ファイル | 選び方 |
|---|---|
| セットアップ EXE | 普段使いはこちらがおすすめ |
| ZIP | 手動インストール・ポータブル版向け |

現在は **v0.4.0-beta** の公開準備中です。

### 対応環境

- Windows x64 / OBS Studio 33.0.3
- AMD Radeon RX 7900 XTXで動作確認済み
- Enhanced BroadcastingのH.264 / HEVC配信

他のGPU・OBSバージョンは未検証です。

### インストール

配信・録画を停止し、OBSを完全に終了してください。同じ設定を変更する他のツールは無効にします。

- **EXE:** ダウンロードしたセットアップを実行し、案内に従います。
- **ZIP:** 展開した `obs-vcn-switch` フォルダを `C:\ProgramData\obs-studio\plugins\` にコピーします。ポータブル版はOBS本体の `plugins` フォルダへコピーしてください。

### 使い方

1. OBSを起動し、**ツール → OBS VCN Switch** を開く。
2. プラグインを有効にして、VCN割り当てを選ぶ。
3. TwitchのEnhanced Broadcastingを有効にし、配信を開始する。

| 設定 | 用途 |
|---|---|
| SmartAccess Video（自動分散） | AMDドライバーに割り当てを任せる |
| VCN 0 固定 | エンジン0を指定 |
| VCN 1 固定（初期値） | エンジン1を指定 |

設定は次回配信開始時に反映されます。固定指定は実験的です。問題があれば配信を停止し、自動分散に切り替えるか無効化してください。

**詳しく知りたい方へ:** [詳細ガイド](DETAILS.md)（動作仕様・診断・制限事項・アンインストール）

---

## English

A free OBS plugin for Twitch Enhanced Broadcasting. Choose an AMD VCN engine to help separate streaming from Radeon Instant Replay, or use automatic assignment, without changing stream quality or recording settings.

### Download

**[GitHub Releases — download page](https://github.com/namahamu1221/OBS-VCN-Switch/releases)**

| File | Choose this if… |
|---|---|
| Setup EXE | You want a standard installation (recommended) |
| ZIP | You prefer a manual or portable installation |

**v0.4.0-beta** is currently being prepared for release.

### Requirements

- Windows x64 / OBS Studio 33.0.3
- Tested on AMD Radeon RX 7900 XTX
- Enhanced Broadcasting with H.264 / HEVC

Other GPUs and OBS versions have not yet been verified.

### Install

Stop streaming and recording, close OBS completely, and disable other tools that modify the same encoder settings.

- **EXE:** Run the setup file and follow the instructions.
- **ZIP:** Extract and copy the `obs-vcn-switch` folder to `C:\ProgramData\obs-studio\plugins\`. For portable OBS, copy it to the OBS installation's `plugins` folder.

### Use

1. Open OBS and select **Tools → OBS VCN Switch**.
2. Enable the plugin and select your VCN assignment.
3. Enable Twitch Enhanced Broadcasting and start streaming.

| Mode | Purpose |
|---|---|
| SmartAccess Video (automatic assignment) | Let the AMD driver manage assignment |
| VCN 0 (fixed) | Request engine 0 |
| VCN 1 (fixed, default) | Request engine 1 |

Changes apply to the next stream. Fixed assignment is experimental. If streaming becomes unstable, stop and switch to automatic assignment or disable the plugin.

See the [detailed guide](DETAILS.md) for diagnostics, limitations and uninstall instructions.

## Development / 開発者向け

[Build instructions / ビルド手順](BUILD.md) · [Changelog](CHANGELOG.md) · [Issues](https://github.com/namahamu1221/OBS-VCN-Switch/issues)

## License / ライセンス

[GPL-2.0-or-later](LICENSE) · Developed by namahamu1221. Unofficial plugin; not affiliated with OBS Project, AMD or Twitch.

