# OBS VCN Switch

**Radeonの動画エンコード負荷を、使いたいエンジンに切り替える。**  
Choose which AMD video encoder engine OBS Enhanced Broadcasting uses.

[日本語](#日本語) | [English](#english) | [詳細ガイド / Detailed guide](DETAILS.md)

## 日本語

TwitchのEnhanced Broadcasting向けの無料OBSプラグインです。RadeonのインスタントリプレイとOBS配信のエンコード負荷を分けたいときや、自動分散したいときに使えます。配信画質・録画設定は変更しません。

**Enhanced Broadcastingを使わない通常配信には、このプラグインは不要です。** [OBS標準機能での設定方法](#standard-streaming-ja)を参照してください。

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

<a name="standard-streaming-ja"></a>

### 通常配信の場合（プラグイン不要）

Enhanced Broadcastingを使わない場合は、OBS標準の設定でVCN割り当てを変更できます。

1. 配信を停止し、**設定 → 出力 → 出力モード「詳細」→ 配信** を開く。
2. 映像エンコーダーを **AMD HW H.264 (AVC)** または **AMD HW H.265 (HEVC)** にする。
3. **AMF/FFmpeg オプション** に、使用するコーデックと目的に合った次の設定を1行で入力する。

| モード | H.264 (AVC) | H.265 (HEVC) |
|---|---|---|
| SmartAccess Video（自動分散） | `EnableEncoderSmartAccessVideo=true` | `HevcEnableEncoderSmartAccessVideo=true` |
| VCN 0 固定 | `EnableEncoderSmartAccessVideo=false EncoderInstance=0` | `HevcEnableEncoderSmartAccessVideo=false HevcEncoderInstance=0` |
| VCN 1 固定 | `EnableEncoderSmartAccessVideo=false EncoderInstance=1` | `HevcEnableEncoderSmartAccessVideo=false HevcEncoderInstance=1` |

これはPowerShellなどのコマンドではなく、OBSのオプション欄に入力するパラメーターです。以前のVCN・SmartAccess Video指定だけを置き換え、その他の設定は維持してください。自動分散の場合は固定指定のパラメーターを削除します。配信を再開し、タスク マネージャーで動作を確認してください。GPUやドライバーによっては指定が反映されない場合があります。

Enhanced Broadcastingでは配信用エンコーダーが別途生成されるため、上記の通常配信設定では反映されないことがあります。その場合にOBS VCN Switchを使用します。

**詳しく知りたい方へ:** [詳細ガイド](DETAILS.md)（動作仕様・診断・制限事項・アンインストール）

---

## English

A free OBS plugin for Twitch Enhanced Broadcasting. Choose an AMD VCN engine to help separate streaming from Radeon Instant Replay, or use automatic assignment, without changing stream quality or recording settings.

**This plugin is not required for standard streaming without Enhanced Broadcasting.** See [Standard streaming](#standard-streaming-no-plugin-required) below.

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

### Standard streaming (no plugin required)

Without Enhanced Broadcasting, you can request VCN assignment using the built-in OBS encoder options:

1. Stop streaming. Open **Settings → Output → Output Mode: Advanced → Streaming**.
2. Select **AMD HW H.264 (AVC)** or **AMD HW H.265 (HEVC)** as the video encoder.
3. Enter the appropriate settings from the table below on a single line in **AMF/FFmpeg Options**.

| Mode | H.264 (AVC) | H.265 (HEVC) |
|---|---|---|
| SmartAccess Video (automatic) | `EnableEncoderSmartAccessVideo=true` | `HevcEnableEncoderSmartAccessVideo=true` |
| VCN 0 (fixed) | `EnableEncoderSmartAccessVideo=false EncoderInstance=0` | `HevcEnableEncoderSmartAccessVideo=false HevcEncoderInstance=0` |
| VCN 1 (fixed) | `EnableEncoderSmartAccessVideo=false EncoderInstance=1` | `HevcEnableEncoderSmartAccessVideo=false HevcEncoderInstance=1` |

These are encoder parameters, not shell commands. Replace only the previous VCN/SmartAccess Video options; preserve unrelated options. Remove fixed instance options when selecting automatic assignment. Restart streaming and verify the result in Task Manager. Support varies by GPU and driver.

Enhanced Broadcasting creates separate streaming encoders, so the standard streaming options may not be applied to them. That is why OBS VCN Switch is useful.

See the [detailed guide](DETAILS.md) for diagnostics, limitations and uninstall instructions.

AMF property references: [H.264 / AVC](https://github.com/GPUOpen-LibrariesAndSDKs/AMF/blob/master/amf/public/include/components/VideoEncoderVCE.h) · [H.265 / HEVC](https://github.com/GPUOpen-LibrariesAndSDKs/AMF/blob/master/amf/public/include/components/VideoEncoderHEVC.h)

## Development / 開発者向け

[Build instructions / ビルド手順](BUILD.md) · [Changelog](CHANGELOG.md) · [Issues](https://github.com/namahamu1221/OBS-VCN-Switch/issues)

## License / ライセンス

[GPL-2.0-or-later](LICENSE) · Developed by namahamu1221. Unofficial plugin; not affiliated with OBS Project, AMD or Twitch.

