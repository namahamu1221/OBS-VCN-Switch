# Code signing policy / コード署名ポリシー

[日本語](#日本語) | [English](#english)

## 日本語

### 現在の状況

OBS VCN Switchは、SignPath FoundationのOSS向けコード署名プログラムへの申請を準備しています。**現時点では未申請・未承認であり、v1.0.0は未署名です。** Windowsで「不明な発行元」と表示される場合があります。

### 署名の対象と方針

承認後は、GitHub Releasesで配布する自作のWindowsプラグインDLLおよびインストーラーを署名対象とする予定です。ZIPには署名されたDLLを収録します。第三者のバイナリにこのプロジェクトの署名を付与しません。

- 署名対象は公開ソースと公開ビルド手順から、承認されたCI環境で作成した成果物に限定します。
- GitHub Actionsで署名環境を整備し、コミット、バージョン、成果物の対応を確認します。現時点ではローカルビルドを使用しており、署名用CIは未導入です。
- 署名対象の自作バイナリには製品名と一致するバージョン情報を設定し、署名時に検証します。
- 各リリースの署名要求はメンテナが内容を確認し、手動で承認します。
- 署名鍵をリポジトリや開発PCに保存しません。署名プログラムの技術的制約と条件に従います。

### 担当者

| 役割 | 担当 |
|---|---|
| Authors（開発・変更権限） | [なまはむ / namahamu1221](https://github.com/namahamu1221) |
| Reviewers（外部からの変更の確認） | [namahamu1221](https://github.com/namahamu1221) |
| Approvers（署名要求の手動承認） | [namahamu1221](https://github.com/namahamu1221) |

外部からの変更はメンテナがレビューしてからマージします。署名運用開始前にGitHubおよびSignPathの多要素認証を確認し、以降も必須とします。

### 配布先とプライバシー

公式配布先は [GitHub Releases](https://github.com/namahamu1221/OBS-VCN-Switch/releases) です。[プライバシーポリシー](PRIVACY.md)を参照してください。署名承認後に、提供元・証明書の表示と検証方法を更新します。

## English

### Current status

OBS VCN Switch is preparing an application to the SignPath Foundation open-source signing program. **The application has not been submitted or approved, and v1.0.0 is unsigned.** Windows may show an unknown publisher warning.

### Scope and planned signing process

If approved, the project intends to sign its own Windows plugin DLL and installer distributed through GitHub Releases. The ZIP package will contain the signed plugin DLL. Third-party binaries will not be signed under this project's identity.

- Signing requests will be limited to artifacts built from public source code and public build instructions in an approved CI environment.
- GitHub Actions integration will verify the source revision, version and provenance of build artifacts. The project currently uses local builds; signing CI is not configured yet.
- First-party binaries intended for signing will carry consistent product name and version metadata, verified during signing.
- The maintainer will review each release and manually approve each signing request.
- Signing keys will not be stored in the repository or on the developer's PC. The project will follow the program's technical constraints and terms.

### Team roles

| Role | Maintainer |
|---|---|
| Authors (commit access) | [namahamu1221](https://github.com/namahamu1221) |
| Reviewers (external changes) | [namahamu1221](https://github.com/namahamu1221) |
| Approvers (manual signing approval) | [namahamu1221](https://github.com/namahamu1221) |

The maintainer reviews external contributions before merging. Multifactor authentication for GitHub and SignPath must be confirmed before signing begins and maintained thereafter.

### Distribution and privacy

Official downloads: [GitHub Releases](https://github.com/namahamu1221/OBS-VCN-Switch/releases). See the [privacy policy](PRIVACY.md). If the application is approved, the signing attribution and verification instructions will be updated.

Reference: [SignPath Foundation program terms](https://signpath.org/terms.html).
