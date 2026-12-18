# Development / ビルド手順

## ローカルビルド（Windows x64 / OBS 33.0.3）
Visual Studio 2026（C++によるデスクトップ開発、MSVC v143 14.44、Windows SDK 10.0.26100.0）、CMake 4.2以上、Gitを用意してください。

リポジトリのルートでPowerShellを実行:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build.ps1
```
実行ポリシーの指定はこのPowerShellプロセスに限定されます。初回は公式 OBS Studio 33.0.3 のソース・サブモジュール・対応する obs-deps（AMF SDKヘッダーを含む）と Qt6 を取得し、libobs / obs-frontend-api をビルドします。公式プリセットの依存アーカイブのハッシュ検証を利用します。ブラウザーとコアモジュールなどは無効化し、OBS本体はビルド・インストールしません。インターネット接続と十分な空き容量が必要です。次回以降は取得済みの依存関係とビルドキャッシュを再利用します。

- DLL: `staging/obs-vcn-switch/obs-vcn-switch.dll`
- 配布 ZIP: `dist/OBS-VCN-Switch-v1.0.0-windows-x64.zip`
- SDK/中間ファイル: `.deps/` と `build/`（Git管理対象外）

既存のOBS 33.0.3の開発用SDKと対応するQtを利用する場合は、`-ObsSdk` と `-Qt` の両方を指定することもできます。通常のOBSインストールは開発用SDKではありません。カスタムSDKでは `AMF/core/Factory.h` を含むヘッダーもCMakeの検索パスに必要です。CMakeキャッシュに別のSDKやジェネレーターが残る場合、または設定に失敗した場合は、ビルドコマンド末尾に `-Fresh` を付けてプラグイン側のCMakeキャッシュを再生成できます。OBS SDKのキャッシュとダウンロード済みの依存関係は保持されます。

### インストーラー（任意）
[Inno Setup](https://jrsoftware.org/isinfo.php) 6.3以降または7をインストールして、次を実行します。
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build.ps1 -Installer
```
ZIPと `dist/OBS-VCN-Switch-v1.0.0-windows-x64-setup.exe` を生成します。すでにDLLをビルド済みなら、再ビルドせず次のコマンドでインストーラーだけを生成できます。
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build-installer.ps1
```
ISCC.exeを自動検出できない場合、`-IsccPath "C:\path\to\ISCC.exe"` で指定してください。管理者権限が必要で、OBS Studio 33.0.3の通常インストール（ProgramData）を対象とします。ポータブル版はZIPを利用してください。配信・録画を停止し、OBSを終了してから利用してください。アンインストールはWindowsの設定から行います。OBS本体やユーザー設定は削除しません。


## テスト / Testing
Linux環境ではC++20コンパイラ（g++）でコーデック判定、オプション編集、モード判定、診断集計などのロジックを検証できます。
```bash
bash scripts/test.sh
```
このテストはOBS SDK・Qtを使用したWindows DLL全体の検証ではありません。

## 配布 / Release
実機確認後にバージョン付きZIPとセットアップEXEをGitHub Releasesの正式リリースへ添付します。同じコミットの対応ソースコードとビルド手順を利用可能にし、GPL-2.0-or-laterの条件を満たしてください。リポジトリの公開設定やリリースの公開は所有者が決定します。

既存の v0.4.0-beta はOBS 33.0.3 / RX 7900 XTXで設定画面、日英切り替え、設定引き継ぎ、診断コピー、VCN 0/1固定、インストール・アンインストールのユーザー実機確認済み。v0.4.1-betaではAMF検出数（H.264 / HEVC 各2基）、VCN 0/1、自動分散、日英UI、診断結果を実機確認済み。v1.0.0はWindowsビルド、日英GUI、Xリンク、同じv1.0.0セットアップEXEによる上書き・設定保持を実機確認済みです。旧版から新版への厳密な更新テストは未実施です。

GitHub Actionsの自動実行はありません。SDK・中間出力・DLL・ZIP・EXEはコミットしません。
