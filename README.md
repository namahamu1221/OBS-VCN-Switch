# OBS VCN Switch

**v0.4.0-beta** — AMD Radeon のハードウェアエンコーダー割り当てを切り替える OBS Studio 用ツール。

Twitch Enhanced Broadcasting (マルチトラックビデオ) の AMD H.264 / HEVC エンコーダーに、配信開始直前に AMF オプションを設定します。画質・ビットレート・配信先・録画設定は変更しません。

Switch the AMD VCN instance used by OBS Enhanced Broadcasting without disabling multitrack video.

## 機能
- 有効 / 無効
- VCN 1 一括指定（初期値） / VCN 0 一括指定 / SmartAccess Video による自動分散
- 設定保存・診断ログ・OBS「ツール」メニュー（ネイティブ版）
- DXGIによるAMD GPU名の検出・OBSの表示言語に合わせた日英UI・診断のコピー
- AV1、非AMF、通常配信、稼働中のエンコーダーは変更対象外

手動指定は AMF への要求であり、GPU・ドライバーによっては無視されます。VCN 1 を利用可能な環境で試してください。設定が保存されたことと実際の割り当ては別です。

## 対応・検証状況
| 項目 | 状況 |
|---|---|
| Windows x64 / RX 7900 XTX | v0.3.0 DLL版で実機確認済み |
| Enhanced Broadcasting | v0.3.0 DLL版でVCN 0/1、自動分散、通常配信、無効化、再配信を確認済み |
| v0.3.0 Lua版 | 模擬APIテスト済み、実機再検証待ち |
| v0.3.0 ネイティブ DLL | OBS 33.0.3で実機検証済み。Apexで7分間エラーなし。30分以上は未確認 |
| v0.4.0-beta | 新UI・診断・インストーラーはWindows実機テスト待ち |
| 対象 OBS Studio | 33.0.3（Windows x64） |

## Lua版（v0.3.0-alphaへのフォールバック）
1. OBSの配信と録画を停止。
2. 「ツール」→「スクリプト」で旧 OBS AMF Optimizer を削除。
3. [OBS-VCN-Switch-v0.3.0-alpha.lua](scripts/OBS-VCN-Switch-v0.3.0-alpha.lua) を保存し、スクリプトに追加。
4. 有効をON、配信エンコーダーを「すべてVCN 1に指定」。TwitchのEnhanced Broadcastingは有効のまま。
5. 帯域幅テストモードで確認。テスト後は解除。

Lua版には旧版の詳細設定も残しています。DLL版と同時に有効にしないでください。

## DLL版：ローカルビルド（Windows x64 / OBS 33.0.3）
Visual Studio 2026（C++によるデスクトップ開発、MSVC v143 14.44、Windows SDK 10.0.26100.0）、CMake 4.2以上、Gitを用意してください。

リポジトリのルートでPowerShellを実行:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build.ps1
```
実行ポリシーの指定はこのPowerShellプロセスに限定されます。初回は公式 OBS Studio 33.0.3 のソース・サブモジュール・対応する obs-deps と Qt6 を取得し、libobs / obs-frontend-api をビルドします。公式プリセットの依存アーカイブのハッシュ検証を利用します。ブラウザーとコアモジュールなどは無効化し、OBS本体はビルド・インストールしません。インターネット接続と十分な空き容量が必要です。次回以降は取得済みの依存関係とビルドキャッシュを再利用します。

- DLL: `staging/obs-vcn-switch/obs-vcn-switch.dll`
- 配布 ZIP: `dist/OBS-VCN-Switch-v0.4.0-beta-windows-x64.zip`
- SDK/中間ファイル: `.deps/` と `build/`（Git管理対象外）

既存のOBS 33.0.3の開発用SDKと対応するQtを利用する場合は、`-ObsSdk` と `-Qt` の両方を指定することもできます。通常のOBSインストールは開発用SDKではありません。CMakeキャッシュに別のSDKやジェネレーターが残る場合、または設定に失敗した場合は、ビルドコマンド末尾に `-Fresh` を付けてプラグイン側のCMakeキャッシュを再生成できます。OBS SDKのキャッシュとダウンロード済みの依存関係は保持されます。

### インストーラー（任意）
[Inno Setup](https://jrsoftware.org/isinfo.php) 6.3以降または7をインストールして、次を実行します。
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build.ps1 -Installer
```
ZIPと `dist/OBS-VCN-Switch-v0.4.0-beta-windows-x64-setup.exe` を生成します。すでにDLLをビルド済みなら、再ビルドせず次のコマンドでインストーラーだけを生成できます。
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build-installer.ps1
```
ISCC.exeを自動検出できない場合、`-IsccPath "C:\path\to\ISCC.exe"` で指定してください。管理者権限が必要で、OBS Studio 33.0.3の通常インストール（ProgramData）を対象とします。ポータブル版はZIPを利用してください。インストーラーは旧Lua版を自動削除しません。配信・録画を停止し、OBSを終了してから利用してください。アンインストールはWindowsの設定から行います。OBS本体やユーザー設定は削除しません。

### インストール（OBS Studio 33.0以降）
1. 先に旧Luaスクリプトを無効化・削除してOBSを完全に終了する。
2. ZIPを展開し、中の `obs-vcn-switch` フォルダを `C:\ProgramData\obs-studio\plugins\` にコピーする。
3. `C:\ProgramData\obs-studio\plugins\obs-vcn-switch\obs-vcn-switch.dll` になっていることを確認。
4. OBSを起動し「ツール」→「OBS VCN Switch」を開く。

OBS本体の `core` フォルダにはコピーしないでください。ポータブル版の場合は対応するOBSルートの `plugins` フォルダを使用します。設定はモジュール設定ディレクトリの settings.ini に保存されます。更新・削除時はOBSを終了してください。

参照: [OBS公式の新しいプラグイン配置先](https://obsproject.com/kb/legacy-plugin-developer-info) / [OBS 33.0.3 ビルドプリセット](https://github.com/obsproject/obs-studio/blob/33.0.3/CMakePresets.json)

v0.3.0-alphaのローカルビルドは実機成功済みです。v0.4.0-betaのDLL・インストーラーは実機検証待ちです。エラーが発生した場合はPowerShellの出力を確認してください。現時点でベータ版バイナリは未配布です。

## 診断・テスト
OBSの統計、タスクマネージャーの Video Codec 0/1、OBSログの `VCN Switch` を確認。
GPU名の検出はDXGIのAMDベンダーIDに基づきます。複数GPUのうち実際にOBSが使うGPUや、VCNエンジン数、個別指定の可否は判定しません。検出不能でも既存のAMFエンコーダー判定は維持し、設定を強制停止しません。
日本語のOBSでは日本語、その他の表示言語では英語UIになります。診断の詳細ログは英語のまま保持します。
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

## English quick start
OBS VCN Switch changes the AMF VCN instance for AMD H.264/HEVC Enhanced Broadcasting encoders only. It does not change stream quality, bitrate, recording settings or non-AMF encoders. AV1 is not supported. The Windows x64 target is OBS 33.0.3; RX 7900 XTX was tested with the preceding alpha. Adapter detection reports AMD GPU names, not the number of VCN engines or whether manual routing is supported.

Build locally with Visual Studio 2026, v143 14.44, Windows SDK 26100, CMake 4.2+, and Git:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build.ps1
```
Add `-Installer` when Inno Setup 6.3+ is installed to create the setup executable. Exit OBS and remove old Lua scripts before installing. For a manual install, extract the plugin folder from the ZIP into `C:\ProgramData\obs-studio\plugins\`. Open Tools → OBS VCN Switch, choose Auto, VCN 0 or VCN 1, then start the next stream. Diagnostics report settings readback, not physical VCN routing. Verify with Task Manager and OBS statistics. All beta-specific changes still require Windows validation.

## Release preparation
ローカルでDLL・ZIPと必要に応じてセットアップEXEを生成し、実機テスト後に手動でGitHub Releasesのドラフトに添付してください。ソースも同じバージョンで配布し、GPL-2.0-or-laterの条件を満たしてください。リポジトリを公開する場合は所有者の判断で変更します。
