#!/bin/bash
set -euo pipefail
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
export HOME=$tmp
mkdir "$tmp/bin"
export PATH="$tmp/bin:$PATH"
echo -e '#!/bin/bash\ncp -R "$1" "$2"' > "$tmp/bin/ditto"
echo -e '#!/bin/bash\necho x86_64 arm64' > "$tmp/bin/file"
echo -e '#!/bin/bash\n[[ -f "$2" ]]' > "$tmp/bin/plutil"
echo -e '#!/bin/bash\nexit 0' > "$tmp/bin/xattr"
echo -e '#!/bin/bash\nif [[ "$4" == *"/VST3/"[A-Z]* && -e "$HOME/reject" ]];then exit 2;fi' > "$tmp/bin/codesign"
chmod +x "$tmp"/bin/*
for src in Install_*.command;do
 cp "$src" "$tmp/"
 name="${src#Install_}";name="${name%.command}"
 pkg="$tmp/$name.vst3";mkdir -p "$pkg/Contents/MacOS";touch "$pkg/Contents/Info.plist"
 bin="$pkg/Contents/MacOS/$name"
 echo old > "$bin";chmod +x "$bin"
 bash "$tmp/$src"
 target="$HOME/Library/Audio/Plug-Ins/VST3/$name.vst3/Contents/MacOS/$name"
 echo new > "$bin";touch "$HOME/reject"
 if bash "$tmp/$src";then exit 1;fi
 grep -qx old "$target"
 rm "$HOME/reject"
 bash "$tmp/$src";grep -qx new "$target"
done
