rm -rf output
mkdir -p output

cd setting
make

cd ..
cp setting/Setting output/kiosk-os-setting
cp scripts/install.sh output/install.sh

chmod 755 output/install.sh
chmod 755 output/kiosk-os-setting