# Changelog

## v0.3.0-alpha
- OBS AMF Optimizer から OBS VCN Switch へ改名。
- C++版のUIを有効化・全エンコーダー一括指定・診断に簡素化。
- Lua版をフォールバックとして同梱。既存の詳細設定は維持。
- ネイティブ版の検索方法を検証済みLua版と同じ名前検索へ変更。
- ローカルビルド用 PowerShell とテストスクリプトを追加。
- OBS 33.0.3 固定の公式依存関係自動取得・SDKビルドと新しいプラグイン配置形式に対応（Windows実機未検証）。
- Windows DLL は未ビルド。OBS 33.0.3 での検証待ち。

## v0.2.2-alpha
- VCN 1 への一括指定を既定値に。
- RX 7900 XTX での Enhanced Broadcasting、Video Codec 1 動作、過負荷なし、自動分散切り替えをユーザーが確認。
