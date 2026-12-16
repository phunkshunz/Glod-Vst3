# GLOD • Testprotokoll

## Lokalt genomfört

Fusion.cpp kontrollerar gränsvärden under växling av effekt, modulation, stegantal och återkoppling vid 44,1–192 kHz. Signals.cpp kontrollerar delay med impulser vid 48 kHz, stereokorrelation, sidenergi och att extern CV ersätter LFO. 38 parameter-ID:n har bindning och läsare. Aliasing, långvarig återkoppling, klang mot hårdvara och klick vid automatisering är inte slutverifierade.

De separata testen i tests/*.cpp kördes med C++17 och UBSan inklusive kontroll av konvertering från flyttal till heltal. Samtliga avslutades utan rapporterat fel. Syntaxen för JUCE-koden kontrollerades utan att bygga ett plugin för annan plattform.

Installationsskriptet passerade bash -n. tests/TestInstall.sh provar nyinstallation, byte och återställning vid tvingat verifieringsfel i en temporär katalog med ersättningar för macOS-kommandona. Det provar filhanteringen. Faktisk signering och arkitektur kräver macOS.

## Externa kontroller

Se körningen för exakt commit under Actions. Compile, Verify and package och Validate VST3 har separata resultat. ZIP-filen kan skapas även om efterföljande pluginval misslyckas. Kontrollera sista steget före användning.

## Blockerat

Ingen Bitwig Studio på Intel MacBook Pro med 16 GB och macOS Sonoma finns tillgänglig i arbetsmiljön. Inga lyssningsprov, interaktiva GUI-prov, belastningsprov på måldatorn eller sparning och återöppning av Bitwig-projekt har godkänts. Ingen slutacceptans.

## Programtest

Test med en tvåtonssignal vid 48 kHz gav 152 olika icke-tysta stereosvar. Extern CV och delaytid testades separat. Testet finns i tests/Factory.cpp.
Stereo.cpp verifierar motfas och gemensam extern CV vid 44,1, 48, 96 och 192 kHz. Lokalt godkänt.


PanelSnapshot kontrollerar synliga komponenters gränser och skalning vid 50, 100 och 150 procent. Se GitHub Actions för resultat och panelbilder. Interaktiva DAW-tester återstår.

Scope.cpp testar toppar, tystnad och ringbuffert vid fyra samplingsfrekvenser. PanelSnapshot matar processorn med testsignal och läser historiken.
Ensemble.cpp verifierar monokälla, motfas, torrsignal vid summering och extern CV vid 44,1–192 kHz. Lokalt godkänt.
