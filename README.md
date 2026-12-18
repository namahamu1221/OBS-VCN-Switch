# OBS VCN Switch

**v0.3.0-alpha** — AMD Radeon のハードウェアエンコーダー割り当てを切り替える OBS Studio 用ツール。

Twitch Enhanced Broadcasting (マルチトラックビデオ) の AMD H.264 / HEVC エンコーダーに、配信開始直前に AMF オプションを設定します。画質・ビットレート・配信先・録画設定は変更しません。

Switch the AMD VCN instance used by OBS Enhanced Broadcasting without disabling multitrack video.

## 機能
- 有効 / 無効
- VCN 1 一括指定（初期値） / VCN 0 一括指定 / SmartAccess Video による自動分散
- 設定保存・診断ログ・OBS「ツール」メニュー（ネイティブ版）
- AV1、非AMF、通常配信、稼働中のエンコーダーは変更対象外

手動指定は AMF への要求であり、GPU・ドライバーによっては無視されます。VCN 1 を利用可能な環境で試してください。設定が保存されたことと実際の割り当ては別です。

## 対応・検証状況
| 項目 | 状況 |
|---|---|
| Windows x64 / RX 7900 XTX | v0.2.2 Lua版でユーザー実機確認済み |
| Enhanced Broadcasting | v0.2.2 Lua版で配信・再配信・VCN 1 指定・自動分散を確認済み |
| v0.3.0 Lua版 | 模擬APIテスト済み、実機再検証待ち |
| v0.3.0 ネイティブ DLL | ソースのみ。ビルド・実機検証待ち |
| 対象 OBS Studio | 33.0.3（ユーザーの使用環境。SDKとの互換性未確認） |

## Lua版（先に試せる版）
1. OBSの配信と録画を停止。
2. 「ツール」→「スクリプト」で旧 OBS AMF Optimizer を削除。
3. [OBS-VCN-Switch-v0.3.0-alpha.lua](scripts/OBS-VCN-Switch-v0.3.0-alpha.lua) を保存し、スクリプトに追加。
4. 有効をON、配信エンコーダーを「すべてVCN 1に指定」。TwitchのEnhanced Broadcastingは有効のまま。
5. 帯域幅テストモードで確認。テスト後は解除。

Lua版には旧版の詳細設定も残しています。DLL版と同時に有効にしないでください。

## DLL版：ローカルビルド
ネイティブ版を使うには、OBS Studio 33.0.3 と ABI の合う x64 の libobs・obs-frontend-api の CMake 開発パッケージ、対応する Qt6 Core/Widgets、Visual Studio C++ (x64)、CMake 3.24以上が必要です。通常の OBS インストールだけでは開発用ライブラリが不足します。SDK の取得・ビルドは [OBS Studio](https://github.com/obsproject/obs-studio) および [公式プラグインテンプレート](https://github.com/obsproject/obs-plugintemplate) を参照してください。SDK は同梱しません。

PowerShell:
```powershell
.\scripts\build.ps1 -ObsSdk "C:\path\to\obs-sdk" -Qt "C:\path\to\qt"
```
成果物: `staging/obs-plugins/64bit/obs-vcn-switch.dll` と `dist/OBS-VCN-Switch-v0.3.0-alpha-windows-x64.zip`。

OBSを終了し、Lua版を削除してから DLL を OBS の同じ相対フォルダへコピーします。起動後「ツール」→「OBS VCN Switch」。設定はモジュール設定ディレクトリの settings.ini に保存されます。更新・削除時はOBSを終了してください。

ビルド手順は未検証で、OBS 33.0.3 の開発パッケージに合わせて調整が必要な場合があります。現時点では DLL の配布はまだ行っていません。

## 診断・テスト
OBSの統計、タスクマネージャーの Video Codec 0/1、OBSログの `VCN Switch` を確認。
診断の updated は設定の書き戻しと読み戻しが一致した数で、実際の物理VCN割り当てを保証しません。
不安定な場合は配信を停止して自動分散へ切り替えるか、プラグインを無効化してOBSを再起動してください。

- [ ] DLL読み込み・ツールメニュー表示
- [ ] VCN 1 指定の初期値・保存・再起動
- [ ] Enhanced Broadcasting 配信開始
- [ ] Video Codec 1 動作・過負荷なし
- [ ] 自動分散・無効化
- [ ] 正常終了・再配信

ロジックテスト（Linux、texlua と C++20 コンパイラ）:
```bash
bash scripts/test.sh
```
Luaモック、Lua設定UIモック、C++コーデック選択・オプション編集のテスト。OBS SDK・Qt を使った DLL 全体のテストではありません。

## ビルド運用
GitHub Actions の自動ビルドは設定していません。まずローカルビルドで検証し、必要になった時だけ手動ワークフローを追加します。SDK・バイナリ・中間出力はコミットしません。

## ライセンス・参照
GPL-2.0-or-later. OBS Project、AMD、Twitch の非公式ツールです。
- [OBS Studio](https://github.com/obsproject/obs-studio)
- [OBS Plugin Template](https://github.com/obsproject/obs-plugintemplate)
- [AMD AMF SDK](https://github.com/GPUOpen-LibrariesAndSDKs/AMF)
