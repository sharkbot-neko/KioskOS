# KioskOS
ChromiumのKioskモードを使用するためだけの小さなOS（ツール類）

## インストールする
ubuntuやsudoがインストールされた、<br>
ウィンドウマネージャー付きdebianで<br>
C++をビルドできる環境を構築後に、<br>
以下のコマンドでインストールできます。
1. bash build.sh
2. cd output
3. bash install.sh
4. sudo kiosk-os-setting
5. 「3」を入力後に開いてほしいURLを指定する
6. kiosk-os-setting（rootなしで開く）
7. 「1」を入力してKioskモードで開く

## インストール後に起動する
1. kiosk-os-setting
2. 「1」を入力してKioskモードで開く

## 使用しているパッケージ様
- chromium
...