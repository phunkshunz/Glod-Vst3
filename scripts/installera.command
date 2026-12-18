#!/bin/bash
# Installerar pluginen i den här mappen. Dubbelklicka, eller kör i Terminal:  bash installera.command
NAMN="NAMN"
set -e
cd "$(dirname "$0")"

VST3="$HOME/Library/Audio/Plug-Ins/VST3"
AU="$HOME/Library/Audio/Plug-Ins/Components"
mkdir -p "$VST3" "$AU"

rm -rf "$VST3/$NAMN.vst3" "$AU/$NAMN.component"
cp -R "$NAMN.vst3" "$VST3/"
[ -d "$NAMN.component" ] && cp -R "$NAMN.component" "$AU/"

# Pluginet är inte signerat hos Apple, så macOS spärrar det. Detta tar bort spärren.
xattr -dr com.apple.quarantine "$VST3/$NAMN.vst3" "$AU/$NAMN.component" "$NAMN.app" 2>/dev/null || true

echo ""
echo "Klart! $NAMN ligger nu i:"
echo "  $VST3"
echo "  $AU"
echo "Starta om din DAW (i Bitwig: Rescan under Settings > Locations > Plug-ins)."
