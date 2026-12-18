# Privacy policy / プライバシーポリシー

対象 / Scope: OBS VCN Switch v1.0.0

## 日本語

OBS VCN Switchは、利用者のデータを自動で外部サービスに収集・送信する機能や、テレメトリー・広告・自動更新確認を備えていません。

### ローカルで扱う情報

- OBSの表示言語、バージョン、AMD GPU名、AMFが返すH.264 / HEVCエンコーダー数を取得します。
- 有効・無効とVCN割り当てなどの設定をOBSのプラグイン設定領域に保存します。
- 診断結果には上記の情報、日時、対象エンコーダーの名前・ID・コーデック・設定結果が含まれます。診断情報の一部はOBSのローカルログにも記録されます。
- このプラグインはアカウント認証情報、配信キー、配信映像・音声を独自に収集・送信しません。

### 利用者が操作した場合

- 診断結果はコピーボタンでクリップボードにコピーされます。外部への共有は利用者が行います。公開する前にログや個人情報をご確認ください。
- 作者リンクをクリックした場合のみ既定のブラウザーでXのプロフィールを開きます。GitHubやX、OBS Studio、AMD Software、Twitch自身の通信や情報の取り扱いには、各サービスのポリシーが適用されます。

質問・報告は [GitHub Issues](https://github.com/namahamu1221/OBS-VCN-Switch/issues) へお願いします。公開のIssueに個人情報や配信キー、認証情報を投稿しないでください。

## English

OBS VCN Switch does not automatically collect and transmit user data to external services. It includes no telemetry, advertising, or automatic update checks.

### Local information

- The plugin reads the OBS display language and version, AMD GPU name, and H.264 / HEVC encoder instance counts reported by AMF.
- Enablement and VCN assignment settings are stored in the local OBS plugin configuration directory.
- Diagnostics can include this information, timestamps, encoder names, IDs, codecs and setting results. Some diagnostic information is also recorded in the local OBS log.
- The plugin does not independently collect or transmit account credentials, stream keys, video, or audio.

### User-initiated actions

- The Copy Diagnostics button copies the report to the local clipboard. Sharing it externally is up to the user. Check logs for personal or sensitive information before publishing.
- Clicking the author link opens the X profile in the default browser. The respective privacy policies of GitHub, X, OBS Studio, AMD Software and Twitch apply to those services and their own network activity.

For questions or issues, use [GitHub Issues](https://github.com/namahamu1221/OBS-VCN-Switch/issues). Do not post personal information, stream keys, or credentials in public issues.
