sudo apt update
sudo apt upgrade -y
sudo apt install chromium nano -y

sudo cp kiosk-os-setting /usr/local/bin

sudo mkdir /usr/local/etc/kiosk-os
sudo chmod 755 /usr/local/etc/kiosk-os

echo Installation successful!
echo Execute: "sudo kiosk-os-setting"