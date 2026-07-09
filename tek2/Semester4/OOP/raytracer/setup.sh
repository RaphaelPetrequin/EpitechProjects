#!/bin/bash

GREEN='\033[0;32m'
NC='\033[0m' # No Color

echo -e "${GREEN}Detecting package manager...${NC}"
echo ""

if [[ "$OSTYPE" == "darwin"* ]]; then
    PM="brew"
elif command -v apt &>/dev/null; then
    PM="apt"
elif command -v dnf &>/dev/null; then
    PM="dnf"
elif command -v pacman &>/dev/null; then
    PM="pacman"
elif command -v zypper &>/dev/null; then
    PM="zypper"
else
    echo "Unsupported system or package manager. Please install dependencies manually."
    exit 1
fi

echo -e "${GREEN}Using package manager: $PM${NC}"
echo ""

install_packages() {
    case $PM in
    brew)
        brew update
        brew install \
            sdl2 sdl2_image sdl2_mixer sdl2_ttf sfml
        ;;
    apt)
        sudo apt update -y
        xargs -a .apt-dependencies sudo apt-get install -y
        ;;
    dnf)
        sudo dnf install -y \
            SDL2-devel SDL2_image-devel SDL2_mixer-devel SDL2_ttf-devel \
            SFML-devel
        ;;
    pacman)
        sudo pacman -Sy --noconfirm \
            sdl2 sdl2_image sdl2_mixer sdl2_ttf \
            sfml
        ;;
    zypper)
        sudo zypper install -y \
            libSDL2-devel libSDL2_image-devel libSDL2_mixer-devel libSDL2_ttf-devel \
            libsfml2-devel
        ;;
    esac
}

echo -e "${GREEN}Installing dependencies (SFML, SDL2)...${NC}"
echo ""
install_packages
echo ""
echo -e "${GREEN}✅ All dependencies installed successfully!${NC}"
