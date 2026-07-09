CURRENT_PATH=$(pwd)
cd ..
rm -rf vcpkg
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh
./vcpkg integrate install
cd $CURRENT_PATH
echo "Setting up Public IP and NAT loopback..."
./scripts/setup_ip.sh