# OBS VCN Switch — 詳細ガイド / Detailed Guide

[READMEに戻る / Back to README](README.md)

**v1.0.0** — AMD Radeonのハードウェアエンコーダー割り当てを切り替えるOBS Studio用プラグイン。

Twitch Enhanced BroadcastingのAMD H.264 / HEVCエンコーダーに、配信開始直前にAMFオプションを適用します。画質・ビットレート・配信先・録画設定は変更しません。

[日本語](#日本語) | [English](#english)

## 日本語

通常配信ではプラグインは不要です。[OBS標準のAMFオプション設定例](README.md#standard-streaming-ja)を参照してください。

### 対応環境
- Windows x64 / OBS Studio 33.0.3
- AMD Radeon RX 7900 XTXで実機確認済み
- AMD H.264 / HEVC（AV1および非AMFエンコーダーは対象外）

他のGPU・ドライバー・OBSのバージョンは未検証です。DXGIでAMD GPUを列挙し、各GPUのD3D11デバイスを使ってAMFのH.264 / HEVCエンコーダーのインスタンス数を取得します。物理VCNへの固定指定を保証するものではありません。

### 機能
- VCN 0 / VCN 1の一括指定、SmartAccess Videoによる自動分散
- 有効 / 無効の切り替え、設定保存
- OBSの表示言語に連動する日本語・英語UI
- GPU名とAMFエンコーダー数の検出、VCN 1の選択制限、診断結果表示・コピー

### ダウンロード
配布は [GitHub Releases](https://github.com/namahamu1221/OBS-VCN-Switch/releases) から行う予定です。公開前は[ビルド手順](BUILD.md)を参照してください。

| ファイル | 用途 |
|---|---|
| `OBS-VCN-Switch-v1.0.0-windows-x64-setup.exe` | 通常のOBSインストール向け。推奨 |
| `OBS-VCN-Switch-v1.0.0-windows-x64.zip` | 手動インストール・ポータブル版向け |

### インストール
配信・録画を停止し、OBSを完全に終了してください。以前の試作版や同じ設定に介入するツールは無効化し、重複使用しないでください。

**EXE:** セットアップを実行して案内に従います。管理者権限が必要です。

**ZIP:** 展開した `obs-vcn-switch` フォルダを次のフォルダにコピーします。

```text
C:\ProgramData\obs-studio\plugins\
```
DLLの最終配置は `C:\ProgramData\obs-studio\plugins\obs-vcn-switch\obs-vcn-switch.dll` です。ポータブル版ではOBSルートの `plugins` フォルダを使用してください。OBSの `core` フォルダにはコピーしないでください。

### 使い方
1. OBSを起動し、「ツール」→「OBS VCN Switch」を開く。
2. 有効化し、VCN 0・VCN 1・SmartAccess Videoから選択する。初期値はVCN 1（利用可能な場合）。
3. Twitch Enhanced Broadcastingを有効にして配信を開始する。変更は次回配信開始時に反映されます。
4. 診断結果、OBSの統計、タスクマネージャーの Video Codec 0/1 を確認する。

### VCN自動検出の仕組み

H.264 は AMF の `NumOfHwInstances`、HEVC は `HevcNumOfHwInstances` を使用します。検出は能力照会のみで、エンコーダーの初期化やフレームの送信は行いません。全AMD GPUで両コーデックが2基以上と確認できた場合にVCN 1を有効化します。取得失敗は「不明」と表示し、1基と断定しません。配信開始時に再確認し、利用不可なVCN 1の要求はスキップします。GUIで自動分散に変更してOKを押すまでは保存設定を書き換えません。

### 注意事項
手動指定はAMFへの要求であり、実際の物理VCNの割り当てを保証するものではありません。診断の「更新成功」は設定値の読み戻し結果です。非対応・通常配信・すでに稼働中のエンコーダーは変更対象外です。エラーや過負荷が生じた場合は配信を停止し、自動分散へ切り替えるか、プラグインを無効化してください。

RX 7900 XTXでv0.3.0-alphaのApex配信7分間エラーなし、v0.4.0-betaのVCN 0/1・日英UI・診断・インストール/アンインストールは実機確認済み。v0.4.1-betaではAMF検出数（H.264 / HEVC 各2基）、VCN 0/1と自動分散、日英UI・診断表示をRX 7900 XTXで確認済み。30分以上の配信や他GPUは引き続き検証します。

### アップデート
通常はアンインストール不要です。[READMEのアップデート方法](README.md#アップデート方法)を参照してください。

### アンインストール
OBS終了後、EXEで導入した場合はWindowsの設定からアンインストール。ZIPで導入した場合は `obs-vcn-switch` フォルダのみ削除します。OBS本体・ユーザー設定は削除しません。

## English

Standard streaming does not require the plugin. See the [built-in OBS AMF options](README.md#standard-streaming-no-plugin-required).

OBS VCN Switch sets AMD AMF VCN routing options for OBS Enhanced Broadcasting H.264/HEVC encoders without changing the stream quality, bitrate or recording settings.

### Requirements
- Windows x64 and OBS Studio 33.0.3.
- Tested on AMD Radeon RX 7900 XTX. Other GPUs/drivers and OBS versions are not yet verified.
- AMD H.264 / HEVC only. AV1 and non-AMF encoders are excluded.

### Download and install
Release packages are planned for [GitHub Releases](https://github.com/namahamu1221/OBS-VCN-Switch/releases). Until published, see the [build instructions](BUILD.md).

Choose the versioned Windows x64 setup EXE for standard installations, or ZIP for manual/portable installations. Stop streaming and recording, close OBS, and disable any earlier experimental routing tools before installing.

Run the installer (administrator rights required), or extract the ZIP and copy its `obs-vcn-switch` directory into `C:\ProgramData\obs-studio\plugins\`. For portable OBS, use the `plugins` directory in the OBS installation root. Do not copy to `core`.

Open Tools → OBS VCN Switch, enable it and choose VCN 0, VCN 1, or SmartAccess Video (automatic). VCN 1 is the default when available. Changes apply to the next stream. To update, see the [update instructions](README.md#update); normally no uninstall is required. To remove, uninstall via Windows Settings or delete only the manually installed plugin directory while OBS is closed.

Diagnostics confirm setting readback, not actual hardware routing. DXGI enumerates AMD adapters and AMF capability queries report available encoder instances per codec. The plugin does not initialize encoding or submit frames during the query. VCN 1 is enabled only when every AMD adapter reports at least two instances for both AVC and HEVC and enumeration completes successfully. Missing or invalid counts are unknown, not proof of a single VCN. At stream start it rechecks and skips unavailable VCN 1 requests without rewriting the original settings. This does not guarantee physical routing. Verify with Task Manager and OBS statistics. If streaming is unstable, stop and switch to automatic or disable the plugin. Extended-duration and additional GPU tests are pending.

## Development / 開発者向け
[BUILD.md](BUILD.md) · [CHANGELOG.md](CHANGELOG.md)

## License / ライセンス
[GPL-2.0-or-later](LICENSE). Unofficial plugin by [なまはむ | namahamu1221](https://x.com/namahamu1221). Not affiliated with OBS Project, AMD or Twitch.

- [OBS Studio](https://github.com/obsproject/obs-studio)
- [AMD AMF SDK](https://github.com/GPUOpen-LibrariesAndSDKs/AMF)
