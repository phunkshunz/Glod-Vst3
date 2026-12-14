#!/bin/bash
set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
SRC="$SCRIPT_DIR/GLOD.vst3"
DEST_DIR="$HOME/Library/Audio/Plug-Ins/VST3"
DEST="$DEST_DIR/GLOD.vst3"

echo "========================================="
echo "  GLÖD VST3 — macOS Installer"
echo "========================================="

if [ ! -d "$SRC" ]; then
  echo "ERROR: Hittade inte GLOD.vst3 i samma mapp som detta skript!"
  echo "Se till att install-mac.command ligger bredvid GLOD.vst3."
  echo ""
  read -n 1 -s -r -p "Tryck valfri tangent för att stänga..."
  exit 1
fi

mkdir -p "$DEST_DIR"
rm -rf "$DEST"
cp -R "$SRC" "$DEST"

# Remove macOS Gatekeeper quarantine flag so DAWs load the plugin
xattr -cr "$DEST" 2>/dev/null || true

# Ad-hoc codesign (required for Apple Silicon arm64 DAWs)
codesign --force --deep --sign - "$DEST" 2>/dev/null || true

echo ""
echo "KLART! GLOD.vst3 installerades i:"
echo "  $DEST"
echo ""
echo "Starta om din DAW eller gör en Rescan VST3-mappar."
echo ""
read -n 1 -s -r -p "Tryck valfri tangent för att stänga..."
