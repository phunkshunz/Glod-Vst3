# GLOD • macOS VST3

Utvecklingsversion för Intel och Apple Silicon. Slutgodkännande saknas. Läs REQUIREMENTS_MATRIX.md före användning.

Stäng Bitwig. Packa upp båda ZIP-lagren från det aktuella Actions-jobbet och behåll filerna tillsammans. Kör Install_GLOD.command i Finder. Installationen lägger GLOD.vst3 i användarens Library/Audio/Plug-Ins/VST3 och kontrollerar signatur, Info.plist och arkitekturer. En tidigare version flyttas tillfälligt under installationen. Behåll egen kopia inför uppgradering.

Paketet använder lokal ad hoc-signatur. Apple-notarisering ingår inte. Om Gatekeeper stoppar körningen, kontrollera ursprung och använd endast ett betrott eget bygge. Starta Bitwig och uppdatera pluginlistan. Ta bort paketet ur VST3-mappen för avinstallation.

Se MANUAL.md och CHANGELOG.md. Endast macOS VST3 ingår i denna leverans.
