#!/bin/bash

GREEN='\033[0;32m'
NC='\033[0m' # No Color

echo -e "${GREEN}Detecting package manager...${NC}"
echo ""

if command -v apt &>/dev/null; then
    PM="apt"
elif command -v dnf &>/dev/null; then
    PM="dnf"
elif command -v pacman &>/dev/null; then
    PM="pacman"
elif command -v zypper &>/dev/null; then
    PM="zypper"
else
    echo "Unsupported package manager. Please install dependencies manually."
    exit 1
fi

echo -e "${GREEN}Using package manager: $PM${NC}"
echo ""

install_packages() {
    case $PM in
    apt)
        sudo apt update -y
        sudo apt install -y \
            libsdl2-dev libsdl2-2.0-0 \
            libjpeg-dev libwebp-dev libtiff5-dev libsdl2-image-dev libsdl2-image-2.0-0 \
            libmikmod-dev libfishsound1-dev libsmpeg-dev liboggz2-dev libflac-dev libfluidsynth-dev libsdl2-mixer-dev libsdl2-mixer-2.0-0 \
            libfreetype6-dev libsdl2-ttf-dev libsdl2-ttf-2.0-0 \
            libncurses5-dev libncursesw5-dev \
            libsfml-dev
        ;;
    dnf)
        sudo dnf install -y \
            SDL2-devel SDL2_image-devel SDL2_mixer-devel SDL2_ttf-devel \
            ncurses-devel \
            sfml-devel
        ;;
    pacman)
        sudo pacman -Sy --noconfirm \
            sdl2 sdl2_image sdl2_mixer sdl2_ttf \
            ncurses \
            sfml
        ;;
    zypper)
        sudo zypper install -y \
            libSDL2-devel libSDL2_image-devel libSDL2_mixer-devel libSDL2_ttf-devel \
            ncurses-devel \
            libsfml2-devel
        ;;
    esac
}

echo -e "${GREEN}Installing all dependencies...${NC}"
echo ""
install_packages
echo ""
echo -e "${GREEN}✅ All dependencies installed successfully!${NC}"
