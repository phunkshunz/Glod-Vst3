#!/bin/bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
SRC="$SCRIPT_DIR/GLOD.vst3"
DEST_DIR="$HOME/Library/Audio/Plug-Ins/VST3"
DEST="$DEST_DIR/GLOD.vst3"

echo "========================================="
echo "  GLÖD VST3 — macOS Universal Installer"
echo "========================================="

if [ ! -d "$SRC/Contents" ] || [ ! -f "$SRC/Contents/Info.plist" ] || [ ! -f "$SRC/Contents/MacOS/GLOD" ]; then
  echo "ERROR: GLOD.vst3 saknas eller är ofullständig."
  echo "Lägg install-mac.command bredvid GLOD.vst3 från samma GitHub-artifact."
  exit 1
fi

ARCHS="$(lipo -archs "$SRC/Contents/MacOS/GLOD")"
echo "Paketets arkitekturer: $ARCHS"
[[ " $ARCHS " == *" arm64 "* ]] || { echo "ERROR: arm64 saknas."; exit 1; }
[[ " $ARCHS " == *" x86_64 "* ]] || { echo "ERROR: x86_64 saknas."; exit 1; }
plutil -lint "$SRC/Contents/Info.plist"

mkdir -p "$DEST_DIR"
rm -rf "$DEST"
ditto "$SRC" "$DEST"
xattr -cr "$DEST" 2>/dev/null || true
codesign --force --deep --sign - "$DEST"
codesign --verify --deep --strict "$DEST"

echo ""
echo "Installerad VST3:"
echo "  $DEST"
echo "Binär:"
file "$DEST/Contents/MacOS/GLOD"
echo ""
echo "I Bitwig: Settings → Locations → Plug-in Locations."
echo "Kontrollera att denna sökväg finns: $DEST_DIR"
echo "Kör därefter Rescan. Stäng Bitwig helt före omsökning."
