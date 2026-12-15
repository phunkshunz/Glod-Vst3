#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
name=GLOD
dest="$HOME/Library/Audio/Plug-Ins/VST3"
target="$dest/$name.vst3"
mkdir -p "$dest"
stage="$(mktemp -d "$dest/.$name.XXXXXX")"
placed=0
finish(){
 code=$?
 trap - EXIT
 if ((code)); then
   if ((placed)) && [[ -e "$target" ]]; then mv "$target" "$stage/rejected" || exit 1; fi
   if [[ -d "$stage/backup" ]]; then mv "$stage/backup" "$target" || { echo "Backup: $stage/backup"; exit 1; }; fi
   echo "Installationen misslyckades. Kontrollera paket och behörigheter." >&2
 fi
 rm -rf "$stage"
 exit "$code"
}
trap finish EXIT
trap 'exit 1' INT TERM HUP
verify(){
 local binary="$1/Contents/MacOS/$name"
 test -x "$binary"
 plutil -lint "$1/Contents/Info.plist"
 codesign --verify --strict --deep "$1"
 local archs
 archs="$(file -b "$binary")"
 [[ "$archs" == *x86_64* && "$archs" == *arm64* ]]
}
echo "Stäng Bitwig före installationen."
ditto "$name.vst3" "$stage/new.vst3"
verify "$stage/new.vst3"
xattr -dr com.apple.quarantine "$stage/new.vst3" 2>/dev/null || true
if [[ -e "$target" ]]; then test -d "$target" && test ! -L "$target" || exit 1; mv "$target" "$stage/backup"; fi
mv "$stage/new.vst3" "$target"
placed=1
verify "$target"
echo "$name installerad i $target. Starta om Bitwig och sök efter plugins."
