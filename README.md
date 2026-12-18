# GLÖD · MASKINHALLEN 1.0

Analog fusion-effekt från Phunkshunz AUDIO. En BBD-eko med rör i både utgång och retur, flanger och stereoensemble med sex tappar, i en och samma maskin. 152 presets: 24 original och 128 varianter i 16 familjer.

## Installera

Ladda ner zippen för ditt system under [Releases](../../releases/latest) och packa upp den. Du får en mapp GLOD med pluginen och en installationsfil.

- **Mac** (Intel och Apple Silicon, macOS 11+): dubbelklicka på `installera.command`. VST3 och AU hamnar i ~/Library/Audio/Plug-Ins.
- **Windows**: dubbelklicka på `installera.bat`. VST3 hamnar i C:\Program Files\Common Files\VST3.
- **Linux**: kör `bash installera-linux.sh`. VST3 i ~/.vst3 och LV2 i ~/.lv2.

Starta om din DAW och lägg GLÖD som effekt på ett spår eller en send. Klistra in din GLÖD-nyckel eller din MASKINHALLEN bundle-nyckel första gången. Det räcker en gång per dator: alla MASKINHALLEN-maskiner hittar den. Utan nyckel går ljudet rakt igenom.

Gratis demo: [demo-senaste](../../releases/tag/demo-senaste). 16 presets. ENSEMBLE-tapparna, RÖR och PATCHER är låsta.

## Panelen

- **MASTER**: utnivå, läge (DELAY, FLANGER, ENSEMBLE), synk av ekotiden, klockbrus och flangerns negativa återkoppling och resonans.
- **FUSION**: BBD-kedjan. Ekotid, återkoppling, rördrive, färg, LFO-fart och djup, ingångsnivå och dry / wet. SHORT / LONG väljer 1024 eller 4096 steg.
- **VINTAGE ENSEMBLE**: höger kanal i motfas, bredd, snabb LFO och sex tappar.
- **PATCHER**: vart modulationen går, hur mycket, och om rör och färgfilter sitter i utgången, returen eller båda.
- **TUBE**: bias, värme, rörmix och nivå.
- **MODULATION**: källa (dubbel LFO, intern, drift, S & H), vågform, tempo-synk, fas och stereofas. Mono-sidokedjan CV IN kan styra modulationen från ett annat spår.
- **SCOPE**: utgången och modulationen live, korrelation och sidoandel.

Presetlistan högst upp. LOAD och SAVE sparar egna presets som XML.

## Teknik

JUCE 8. Testerna i `tests/` kontrollerar ensemble, stereo, signaler och att alla 152 presets låter olika. Licensnycklarna finns inte i repot, bara hashar i `vst3/Source/LicensPool.h`. Webbprototypen i `src/` används inte i pluginet.
