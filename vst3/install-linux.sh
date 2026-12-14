#!/bin/bash
set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
SRC="$SCRIPT_DIR/GLOD.vst3"
DEST_DIR="$HOME/.vst3"
DEST="$DEST_DIR/GLOD.vst3"

echo "========================================="
echo "  GLÖD VST3 — Linux Installer"
echo "========================================="

if [ ! -d "$SRC" ]; then
  echo "ERROR: Could not find GLOD.vst3 next to this script."
  exit 1
fi

mkdir -p "$DEST_DIR"
rm -rf "$DEST"
cp -R "$SRC" "$DEST"
chmod -R a+rX "$DEST"

echo "DONE! GLOD.vst3 installed to: $DEST"
echo "Restart your DAW or rescan VST3 plugins."
