# OBS VCN Switch

**Radeonの動画エンコード負荷を、使いたいエンジンに切り替える。**  
Choose which AMD video encoder engine OBS Enhanced Broadcasting uses.

[日本語](#日本語) | [English](#english) | [詳細ガイド / Detailed guide](DETAILS.md) | [動作例 / Examples](#examples)

## 日本語

TwitchのEnhanced Broadcasting向けの無料OBSプラグインです。RadeonのインスタントリプレイとOBS配信のエンコード負荷を分けたいときや、自動分散したいときに使えます。配信画質・録画設定は変更しません。

**Enhanced Broadcastingを使わない通常配信には、このプラグインは不要です。** [OBS標準機能での設定方法](#standard-streaming-ja)を参照してください。

![OBS VCN Switch v1.0.0 日本語設定画面](docs/images/settings-ja.webp)

### ダウンロード

**[GitHub Releases — ダウンロードページ](https://github.com/namahamu1221/OBS-VCN-Switch/releases)**

| ファイル | 選び方 |
|---|---|
| セットアップ EXE | 普段使いはこちらがおすすめ |
| ZIP | 手動インストール・ポータブル版向け |

初の正式版：**v1.0.0**。インストーラーはコード署名されていないため、Windowsで「不明な発行元」と表示される場合があります。配布元を確認し、GitHub Releasesから入手してください。

### 対応環境

- Windows x64 / OBS Studio 33.0.3
- AMD Radeon RX 7900 XTXで動作確認済み
- Enhanced BroadcastingのH.264 / HEVC配信

#### 対応GPUの目安

| Radeon | VCN搭載数（AMD公式資料） | 動作確認 |
|---|---:|---|
| RX 7900 XTX | 2 | v1.0.0で確認済み |
| RX 7900 XT / GRE、RX 7800 XT、RX 7700 XT | 2 | 未検証 |
| RX 6800 / 6800 XT、RX 6900 XT / 6950 XT | 2 | 未検証 |
| RX 6600 / 6700系、RX 7600系、RX 9060 / 9070系 | 1 | VCN 1への切り替え不可 |

[AMD公式のVCN仕様表](https://github.com/GPUOpen-LibrariesAndSDKs/AMF/wiki/GPU-and-APU-HW-Features-and-Support)。2基搭載でもドライバーによって固定指定が動作しない場合があります。RX 6400 / 6500系はハードウェアエンコード非対応です。RX 7900 XTXではv1.0.0の自動検出表示と各割り当てモードの動作例を確認済みです。他のGPU、OBSバージョン、30分以上の配信は未検証です。

### インストール

配信・録画を停止し、OBSを完全に終了してください。同じ設定を変更する他のツールは無効にします。

- **EXE:** ダウンロードしたセットアップを実行し、案内に従います。
- **ZIP:** 展開した `obs-vcn-switch` フォルダを `C:\ProgramData\obs-studio\plugins\` にコピーします。ポータブル版はOBS本体の `plugins` フォルダへコピーしてください。

### アップデート方法

**通常、旧バージョンのアンインストールは不要です。** 配信・録画を停止して、OBSを完全に終了してから更新してください。

- **EXEで導入した場合:** 新しいセットアップEXEをそのまま実行します。既存のプラグインが上書きされます。
- **ZIPで導入した場合:** 新しいZIPを展開し、以前と同じ場所の `obs-vcn-switch` フォルダに上書きコピーします。別の場所に重複インストールしないでください。

設定はプラグイン本体とは別に保存されるため、通常は有効・無効やVCN割り当てが引き継がれます。更新後はOBSを起動し、**ツール → OBS VCN Switch** でバージョンと設定を確認してください。

### 使い方

1. OBSを起動し、**ツール → OBS VCN Switch** を開く。
2. プラグインを有効にして、VCN割り当てを選ぶ。
3. TwitchのEnhanced Broadcastingを有効にし、配信を開始する。

| 設定 | 用途 |
|---|---|
| SmartAccess Video（自動分散） | AMDドライバーに割り当てを任せる |
| VCN 0 固定 | エンジン0を指定 |
| VCN 1 固定（利用可能な場合の初期値） | エンジン1を指定 |

GPUの名前とH.264 / HEVCそれぞれの利用可能なエンコーダー数をAMF（AMDドライバー）から自動取得します。

- **2基以上：** VCN 0 / VCN 1 / 自動分散を選択できます。
- **1基のみ、または取得できない場合：** VCN 1はグレーアウトします。VCN 0または自動分散を選べます。
- 複数のAMD GPUがある場合は、誤指定を防ぐため全GPU・両コーデックで2基以上を確認できた場合のみVCN 1を有効にします。

保存済みのVCN 1が利用できなくなった場合、設定画面では自動分散が選択されます。OKで保存するまでは元の設定を維持し、配信開始時にも再検出して不明・非対応ならVCN 1の適用をスキップします。表示数はAMFが返す利用可能なエンコーダー数で、実際の物理的な割り当てを保証するものではありません。

設定は次回配信開始時に反映されます。固定指定は実験的です。問題があれば配信を停止し、自動分散に切り替えるか無効化してください。[モード別の動作例](#examples)もご覧ください。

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

これはPowerShellなどのコマンドではなく、OBSのオプション欄に入力するパラメーターです。以前のVCN・SmartAccess Video指定だけを置き換え、その他の設定は維持してください。自動分散の場合は固定指定のパラメーターを削除します。配信を再開し、タスク マネージャーで動作を確認してください。GPUやドライバーによっては指定が反映されない場合があります。VCN 1の指定は2基以上の対応を確認できるGPUに限って使用してください。

Enhanced Broadcastingでは配信用エンコーダーが別途生成されるため、上記の通常配信設定では反映されないことがあります。その場合にOBS VCN Switchを使用します。

**詳しく知りたい方へ:** [詳細ガイド](DETAILS.md)（動作仕様・診断・制限事項・アンインストール）

---

## English

A free OBS plugin for Twitch Enhanced Broadcasting. Choose an AMD VCN engine to help separate streaming from Radeon Instant Replay, or use automatic assignment, without changing stream quality or recording settings.

**This plugin is not required for standard streaming without Enhanced Broadcasting.** See [Standard streaming](#standard-streaming-no-plugin-required) below.

![OBS VCN Switch v1.0.0 English settings dialog](docs/images/settings-en.webp)

### Download

**[GitHub Releases — download page](https://github.com/namahamu1221/OBS-VCN-Switch/releases)**

| File | Choose this if… |
|---|---|
| Setup EXE | You want a standard installation (recommended) |
| ZIP | You prefer a manual or portable installation |

First stable version: **v1.0.0**. The installer is unsigned, so Windows may identify the publisher as unknown. Verify the source and download only from GitHub Releases.

### Requirements

- Windows x64 / OBS Studio 33.0.3
- Tested on AMD Radeon RX 7900 XTX
- Enhanced Broadcasting with H.264 / HEVC

#### GPU compatibility

| Radeon | VCN engines (AMD specifications) | Test status |
|---|---:|---|
| RX 7900 XTX | 2 | Verified with v1.0.0 |
| RX 7900 XT / GRE, RX 7800 XT, RX 7700 XT | 2 | Untested |
| RX 6800 / 6800 XT, RX 6900 XT / 6950 XT | 2 | Untested |
| RX 6600 / 6700 series, RX 7600 series, RX 9060 / 9070 series | 1 | VCN 1 unavailable |

[AMD official VCN specifications](https://github.com/GPUOpen-LibrariesAndSDKs/AMF/wiki/GPU-and-APU-HW-Features-and-Support). Two VCNs do not guarantee manual routing support. RX 6400 / 6500 series lack hardware encoding. Detection display and examples of all assignment modes were verified on the RX 7900 XTX with v1.0.0. Other GPUs, OBS versions and streams of 30 minutes or longer are unverified.

### Install

Stop streaming and recording, close OBS completely, and disable other tools that modify the same encoder settings.

- **EXE:** Run the setup file and follow the instructions.
- **ZIP:** Extract and copy the `obs-vcn-switch` folder to `C:\ProgramData\obs-studio\plugins\`. For portable OBS, copy it to the OBS installation's `plugins` folder.

### Update

**You do not normally need to uninstall the previous version.** Stop streaming and recording and close OBS completely before updating.

- **EXE installation:** Run the new setup EXE over the existing installation.
- **ZIP installation:** Extract the new ZIP and overwrite the existing `obs-vcn-switch` folder in the same location. Do not install a duplicate copy elsewhere.

Settings are stored separately from the plugin files, so the enabled state and VCN assignment are normally retained. Restart OBS and verify the version and settings in **Tools → OBS VCN Switch**.

### Use

1. Open OBS and select **Tools → OBS VCN Switch**.
2. Enable the plugin and select your VCN assignment.
3. Enable Twitch Enhanced Broadcasting and start streaming.

| Mode | Purpose |
|---|---|
| SmartAccess Video (automatic assignment) | Let the AMD driver manage assignment |
| VCN 0 (fixed) | Request engine 0 |
| VCN 1 (fixed, default when available) | Request engine 1 |

The plugin automatically queries the AMD driver (AMF) for available H.264 and HEVC encoder instances.

- **Two or more:** VCN 0, VCN 1 and automatic assignment are selectable.
- **One or unknown:** VCN 1 is grayed out; VCN 0 and automatic assignment remain selectable.
- With multiple AMD GPUs, VCN 1 is enabled only if both codecs report at least two instances on every AMD GPU.

If a saved VCN 1 setting becomes unavailable, the dialog selects automatic assignment for review; OK saves it, Cancel preserves the stored setting. At stream start the plugin checks again and skips unavailable VCN 1 requests, leaving original encoder settings unchanged. AMF instance counts do not guarantee physical routing.

Changes apply to the next stream. Fixed assignment is experimental. If streaming becomes unstable, stop and switch to automatic assignment or disable the plugin. See the [examples](#examples).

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

These are encoder parameters, not shell commands. Replace only the previous VCN/SmartAccess Video options; preserve unrelated options. Remove fixed instance options when selecting automatic assignment. Restart streaming and verify the result in Task Manager. Support varies by GPU and driver. Use VCN 1 only on hardware with confirmed support for multiple encoder instances.

Enhanced Broadcasting creates separate streaming encoders, so the standard streaming options may not be applied to them. That is why OBS VCN Switch is useful.

See the [detailed guide](DETAILS.md) for diagnostics, limitations and uninstall instructions.

AMF property references: [H.264 / AVC](https://github.com/GPUOpen-LibrariesAndSDKs/AMF/blob/master/amf/public/include/components/VideoEncoderVCE.h) · [H.265 / HEVC](https://github.com/GPUOpen-LibrariesAndSDKs/AMF/blob/master/amf/public/include/components/VideoEncoderHEVC.h)

<a name="examples"></a>

## 動作例 / Examples

**RX 7900 XTX · OBS 33.0.3 · OBS VCN Switch v1.0.0**

Twitch Enhanced Broadcasting（H.264 / HEVC）使用時のタスク マネージャーの表示例です。  
Example Task Manager readings while using Twitch Enhanced Broadcasting (H.264 / HEVC).

測定時は **AMD Software: Adrenalin Editionのインスタントリプレイを有効** にしており、Chrome、Visual Studio Code、Windowsのデスクトップ描画などもGPUを使用していました。別途確認したプロセス一覧では Radeon Settings: Host Service が Video Codec 0 を使用していました。

**AMD Software: Adrenalin Edition Instant Replay was enabled** during the captures. Chrome, Visual Studio Code and Windows desktop rendering also used the GPU. A separate process view showed Radeon Settings: Host Service using Video Codec 0.

| モード / Mode | Video Codec 0 | Video Codec 1 |
|---|---:|---:|
| VCN 0 固定 / Fixed | 72% | 0% |
| VCN 1 固定 / Fixed | 18% | 65% |
| SmartAccess Video / Automatic | 48% | 39% |

※ 各エンジンの瞬間的な使用率であり、他アプリの負荷も含まれます。環境・配信条件によって変動し、性能比較や全エンコーダーの物理割り当てを保証するものではありません。  
These are snapshots of engine utilization, including other applications. Results vary with the workload and environment; they are not a performance benchmark or proof of each encoder's physical assignment.

<details>
<summary>VCN 0 固定 / Fixed — スクリーンショット / Screenshot</summary>

![VCN 0 fixed: Video Codec 0 72%, Video Codec 1 0%](docs/images/vcn-0.webp)

</details>

<details>
<summary>VCN 1 固定 / Fixed — スクリーンショット / Screenshot</summary>

![VCN 1 fixed: Video Codec 0 18%, Video Codec 1 65%](docs/images/vcn-1.webp)

</details>

<details>
<summary>SmartAccess Video 自動分散 / Automatic — スクリーンショット / Screenshot</summary>

![SmartAccess Video: Video Codec 0 48%, Video Codec 1 39%](docs/images/vcn-auto.webp)

</details>

## Development / 開発者向け

[Build instructions / ビルド手順](BUILD.md) · [Changelog](CHANGELOG.md) · [Issues](https://github.com/namahamu1221/OBS-VCN-Switch/issues)

## Project policies / 運用ポリシー

[Code signing policy / コード署名ポリシー](CODE_SIGNING_POLICY.md) · [Privacy / プライバシー](PRIVACY.md) · [Code of conduct / 行動規範](CODE_OF_CONDUCT.md)

## License / ライセンス

[GPL-2.0-or-later](LICENSE) · Developed by [なまはむ | namahamu1221](https://x.com/namahamu1221). Unofficial plugin; not affiliated with OBS Project, AMD or Twitch.

