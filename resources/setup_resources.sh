#!/bin/bash
# Run this ONCE from inside ~/Documents/CPP/QT/AMS/
# It creates the full resources/ directory with all icons, styles, and qrc.
#
# Usage:
#   cd ~/Documents/CPP/QT/AMS
#   bash setup_resources.sh

set -e
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo "Setting up AssetCore resources in: $(pwd)"

# Create directory structure
mkdir -p resources/icons
mkdir -p resources/fonts
mkdir -p resources/styles

# Copy all files from the downloaded folder
cp "$SCRIPT_DIR/resources/resources.qrc"     resources/resources.qrc
cp "$SCRIPT_DIR/resources/icons/"*.svg       resources/icons/
cp "$SCRIPT_DIR/resources/styles/app.qss"   resources/styles/app.qss

# Copy config files to project root
cp "$SCRIPT_DIR/CMakePresets.json"   CMakePresets.json
cp "$SCRIPT_DIR/.clang-format"       .clang-format
cp "$SCRIPT_DIR/.gitignore"          .gitignore

echo ""
echo "✓ Resources set up successfully!"
echo ""
echo "NEXT STEPS:"
echo "1. Download your EB Garamond fonts and place them in resources/fonts/"
echo "   https://fonts.google.com/specimen/EB+Garamond"
echo "   Files needed: EBGaramond-Regular.ttf, EBGaramond-Medium.ttf"
echo ""
echo "2. Update CMakePresets.json Qt path if needed:"
echo "   Check your Qt install path: find /home -name 'qmake6' 2>/dev/null"
echo ""
echo "3. Rebuild the project:"
echo "   rm -rf build/ && cmake -B build && cmake --build build"
echo ""
