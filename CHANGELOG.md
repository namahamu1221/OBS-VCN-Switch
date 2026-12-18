# Changelog

## v0.4.0-beta
- DXGIでAMDアダプター名を表示（VCN数や個別指定対応は未判定）。
- OBS表示言語に連動する日英UI、診断の日時・結果表示とコピーボタン、開発者名。
- Inno Setup用インストーラーとバージョン付きZIPをローカル生成。
- VCN割り当て処理はv0.3.0-alphaから維持。新しいDLLとインストーラーは実機検証待ち。

## v0.3.0-alpha
- OBS AMF Optimizer から OBS VCN Switch へ改名。
- C++版のUIを有効化・全エンコーダー一括指定・診断に簡素化。
- Lua版をフォールバックとして同梱。既存の詳細設定は維持。
- ネイティブ版の検索方法を検証済みLua版と同じ名前検索へ変更。
- ローカルビルド用 PowerShell とテストスクリプトを追加。
- OBS 33.0.3 固定の公式依存関係自動取得・SDKビルドと新しいプラグイン配置形式に対応（Windows実機未検証）。
- Windows DLL はOBS 33.0.3 / RX 7900 XTXで実機検証済み。21/22項目合格、Apexで7分間エラーなし。30分以上の配信は未確認。

## v0.2.2-alpha
- VCN 1 への一括指定を既定値に。
- RX 7900 XTX での Enhanced Broadcasting、Video Codec 1 動作、過負荷なし、自動分散切り替えをユーザーが確認。
