# GLOD • Acceptanskontroll

**Ej slutgodkänd.** Rader med kodspårning visar källkod att granska. De är inte bevis på att beteendet har verifierats. Streck betyder att implementationen inte kunnat beläggas. Bitwig på Intel med Sonoma saknas i testmiljön. Se Actions för senaste macOS-körning.

| Requirement | Implementation file | Implementation status | Test | Test result | Remaining issues |
|---|---|---|---|---|---|
| Du ska agera som senior C++-, JUCE-, DSP-, UI/UX- och audio software-utvecklare med erfarenhet av kommersiella professionella musikplugins. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Uppdraget är att slutföra produkten i sin helhet. Detta är ett implementationsuppdrag, inte ett planeringsuppdrag, en prototyp eller en demonstration. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Arbetsregler · Genomför hela utvecklingsuppdraget i en sammanhängande körning. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Arbetsregler · Inventera befintlig kod, branches, pull requests, manualer och dokumentation. | .github/workflows/build-vst3.yml:41 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Arbetsregler · Utgå från den fullständiga kravspecifikationen, inte den förenklade implementation som för närvarande finns i repot. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Arbetsregler · Bygg om undermåliga delar från grunden där det behövs. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Arbetsregler · Implementera samtliga efterfrågade funktioner. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Arbetsregler · Inga placeholders, dummykontroller, oimplementerade knappar eller simulerade funktioner. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Arbetsregler · Ställ inte frågor om mindre tekniska beslut. Lös dem självständigt. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Arbetsregler · Avsluta inte arbetet efter enbart analys, planering eller mindre kodförändringar. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Arbetsregler · Undvik duplicerade pull requests och parallella byggjobb för samma plugin. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Arbetsregler · Bevara tidigare fungerande funktioner och kompatibilitet med sparade projekt där det är möjligt. | vst3/Source/PluginProcessor.h:34 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Ljudkvalitet och DSP · Ljudkvaliteten är högsta prioritet. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Ljudkvalitet och DSP · Produkterna ska hålla professionell kommersiell standard och vara användbara för musikproduktion och liveframträdanden. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Ljudkvalitet och DSP · Realtidssäker DSP. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Ljudkvalitet och DSP · Inga minnesallokeringar eller blockerande lås i audio callback. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Ljudkvalitet och DSP · Ingen digital clipping, oavsiktlig distorsion, zipper noise, klick eller glitchar. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Ljudkvalitet och DSP · Avsiktlig analog saturation och distorsion ska däremot ha musikalisk karaktär. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Ljudkvalitet och DSP · Korrekt parameter smoothing. | vst3/Source/Fusion.h:115 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Ljudkvalitet och DSP · Bandbegränsade oscillatorer där det är relevant. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Ljudkvalitet och DSP · Oversampling för olinjära DSP-processer där det ger hörbar kvalitetsförbättring. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Ljudkvalitet och DSP · Korrekt antialiasing och filtrering. | vst3/Source/Fusion.h:200 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Ljudkvalitet och DSP · Stabilitet vid extremvärden på samtliga parametrar. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Ljudkvalitet och DSP · Korrekt hantering av denormals, NaN och Infinity. | vst3/Source/PluginProcessor.cpp:192 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Ljudkvalitet och DSP · Korrekt gain staging. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Ljudkvalitet och DSP · Samplingsfrekvensoberoende DSP. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Ljudkvalitet och DSP · Effektiv CPU- och minnesanvändning. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Ljudkvalitet och DSP · Stabil funktion vid varierande bufferstorlekar. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Ljudkvalitet och DSP · Sample accurate timing där det är relevant. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Ljudkvalitet och DSP · Korrekt synkronisering mot DAW-tempo och transport. | vst3/Source/Fusion.h:132 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Grafiskt gränssnitt · Gränssnittet ska hålla samma professionella nivå som etablerade kommersiella plugins. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Grafiskt gränssnitt · Genomarbetad visuell hierarki. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Grafiskt gränssnitt · Läsbara texter. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Grafiskt gränssnitt · Konsekventa kontroller och färger. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Grafiskt gränssnitt · Inga överlappande element. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Grafiskt gränssnitt · Inga funktioner som försvinner utanför pluginfönstret. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Grafiskt gränssnitt · Skalbart gränssnitt. | vst3/Source/PluginEditor.h:611 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Grafiskt gränssnitt · Tydlig visuell återkoppling. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Grafiskt gränssnitt · Välorganiserade arbetsytor och flikar. | vst3/Source/PluginEditor.h:91 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Grafiskt gränssnitt · Samtliga grafiska kontroller ska vara anslutna till fungerande implementationer. | vst3/Source/PluginEditor.h:91 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Grafiskt gränssnitt · Undvik generiska JUCE-standardgränssnitt. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Grafiskt gränssnitt · Inspireras av referensprodukterna utan att kopiera deras logotyper, grafik eller varumärkesidentitet. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Plattform och pluginformat · Native C++ och JUCE. | vst3/CMakeLists.txt:3 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Plattform och pluginformat · Endast macOS VST3. | .github/workflows/build-vst3.yml:15 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Plattform och pluginformat · Universal Binary: x86_64 och arm64. | .github/workflows/build-vst3.yml:36 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Plattform och pluginformat · Intel x86_64 är obligatoriskt. | .github/workflows/build-vst3.yml:36 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Plattform och pluginformat · Primär testplattform: Bitwig Studio på macOS Sonoma. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Plattform och pluginformat · Måldator: Intel MacBook Pro med 16 GB RAM. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Plattform och pluginformat · Prioritera god prestanda även på äldre Intel-processorer. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Plattform och pluginformat · Bygg INTE Windows-, Linux-, AU-, AAX-, standalone-, Electron- eller webbversioner. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| DAW-integration · Korrekt VST3-identifiering. | vst3/CMakeLists.txt:22 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| DAW-integration · Stabil parameterautomation. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| DAW-integration · Korrekt återställning av plugin state. | vst3/Source/PluginProcessor.h:34 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| DAW-integration · Presets ska kunna sparas och återställas. | vst3/Source/PluginProcessor.h:34 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| DAW-integration · Flera instanser ska kunna användas samtidigt. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| DAW-integration · Plugin ska fungera efter att Bitwig-projekt sparats, stängts och öppnats igen. | vst3/Source/PluginProcessor.h:34 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| DAW-integration · Korrekt MIDI-, tempo- och transportsynkronisering där det är relevant. | vst3/Source/Fusion.h:132 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| DAW-integration · Bevara befintliga parameter-ID:n och plugin-ID:n när det är möjligt. | vst3/CMakeLists.txt:22 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Kompilering · Använd GitHub Actions med en macOS-byggmiljö. | .github/workflows/build-vst3.yml:15 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Kompilering · En huvudsaklig byggpipeline per projekt. | .github/workflows/build-vst3.yml:15 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Kompilering · Använd en stabil, kompatibel CMake- och JUCE-version. | vst3/CMakeLists.txt:3 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Kompilering · Aktivera både C och CXX i CMake där JUCE kräver det. | vst3/CMakeLists.txt:3 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Kompilering · Kontrollera generering av JuceHeader.h. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Kompilering · Undvik onödiga Homebrew-uppgraderingar. | .github/workflows/build-vst3.yml:15 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Kompilering · Kontrollera samtliga include-filer, deklarationer, beroenden och länkningsinställningar. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Kompilering · Säkerställ att den faktiska VST3-binären innehåller x86_64 och arm64. | .github/workflows/build-vst3.yml:36 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Kompilering · Kontrollera plugin bundle, Info.plist och macOS deployment target. | .github/workflows/build-vst3.yml:37 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Kompilering · Ad hoc-signera plugin där det krävs. | .github/workflows/build-vst3.yml:39 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Kompilering · Granska samtliga byggloggar. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Kompilering · Korrigera byggfel och kör om bygget. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Kompilering · Leverera aldrig en misslyckad kompilering som en färdig produkt. | .github/workflows/build-vst3.yml:34 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Installation · Leverera ett färdigkompilerat ZIP-paket innehållande · PluginName.vst3 | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Installation · Leverera ett färdigkompilerat ZIP-paket innehållande · Install_PluginName.command | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Installation · Leverera ett färdigkompilerat ZIP-paket innehållande · README | .github/workflows/build-vst3.yml:41 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Installation · Leverera ett färdigkompilerat ZIP-paket innehållande · Användarmanual | .github/workflows/build-vst3.yml:41 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Installation · Leverera ett färdigkompilerat ZIP-paket innehållande · Versionshistorik | .github/workflows/build-vst3.yml:41 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Installation · Installationsfilen ska · Vara körbar direkt i macOS. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Installation · Installationsfilen ska · Installera den färdigkompilerade VST3-filen utan lokal kompilering. | .github/workflows/build-vst3.yml:34 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Installation · Installationsfilen ska · Installera i ~/Library/Audio/Plug-Ins/VST3/. | Install_GLOD.command:5 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Installation · Installationsfilen ska · Kontrollera arkitektur och plugin bundle. | .github/workflows/build-vst3.yml:36 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Installation · Installationsfilen ska · Hantera quarantine-attribut. | Install_GLOD.command:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Installation · Installationsfilen ska · Kontrollera kodsignering. | .github/workflows/build-vst3.yml:39 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Installation · Installationsfilen ska · Kunna ersätta en tidigare installation på ett säkert sätt. | Install_GLOD.command:15 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Installation · Installationsfilen ska · Återställa tidigare version om installationen misslyckas. | Install_GLOD.command:15 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Installation · Installationsfilen ska · Visa tydlig information om lyckad eller misslyckad installation. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Installation · Installationsfilen ska · Inte kräva att användaren installerar utvecklingsverktyg. | .github/workflows/build-vst3.yml:34 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · DSP. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · Parameterhantering. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · State serialization. | vst3/Source/PluginProcessor.h:34 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · Presets. | vst3/Source/PluginProcessor.h:34 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · MIDI. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · DAW-synkronisering. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · Extrema parameterinställningar. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · Olika samplingsfrekvenser. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · Olika bufferstorlekar. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · Långvarig ljudbearbetning. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · Flera samtidiga instanser. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · VST3-validering med pluginval eller motsvarande. | .github/workflows/build-vst3.yml:56 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · Kontrollera även GUI-layout och att alla kontroller faktiskt påverkar rätt funktion. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Tester och kvalitetssäkring · Implementera och genomför relevanta automatiserade tester för · Faktisk testning i Bitwig ska redovisas separat från automatiserad pluginvalidering. Påstå inte att Bitwig har testats om detta inte har genomförts. | .github/workflows/build-vst3.yml:56 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Slutleverans · Leverera en samlad pull request med komplett implementation, tester, dokumentation och byggkonfiguration. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Slutleverans · Tillhandahåll en färdigkompilerad macOS VST3 och fungerande installationspaket när macOS-bygget har verifierats. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Slutleverans · Redovisa exakt vad som implementerats, vad som testats och eventuella kvarvarande brister. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Slutleverans · Produkten får inte markeras som färdig om obligatoriska funktioner saknas eller om bygg- och funktionstester misslyckas. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Slutleverans · Genomför hela uppdraget nu. Leverera en produkt, inte ytterligare en utvecklingsplan. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Produktvision · GLÖD ska vara en avancerad multifunktionell analoginspirerad effektprocessor baserad på Erica Synths Fusion Delay/Flanger/Vintage Ensemble. | vst3/Source/Fusion.h:148 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Produktvision · Erica Synths originalprodukt och användarmanual ska behandlas som den primära tekniska referensen. | .github/workflows/build-vst3.yml:41 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Produktvision · Studera hela manualen, signalflödet, kontrollernas funktioner, modulering, patchmöjligheter och den analoga ljudkaraktären. | vst3/Source/PluginEditor.h:91 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| Produktvision · Återskapa så mycket av originalets funktionalitet och ljudkaraktär som möjligt i digital form. Förbättra funktionaliteten där det är lämpligt för ett professionellt VST3-plugin. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| Produktvision · Detta ska inte vara ett vanligt digitalt delay med enkel saturation. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Implementera en avancerad Bucket Brigade Device-modell. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 1. BBD-motor · Två huvudsakliga BBD-konfigurationer · 1024 stages, delaytid upp till cirka 20 ms. | vst3/Source/Fusion.h:49 | Delvis | tests/Fusion.cpp | Godkänd nivå- och finithetskontroll | Klick och ljudkaraktär ej verifierade |
| 1. BBD-motor · Två huvudsakliga BBD-konfigurationer · 4096 stages, delaytid upp till cirka 200 ms. | vst3/Source/Fusion.h:49 | Delvis | tests/Fusion.cpp | Godkänd nivå- och finithetskontroll | Klick och ljudkaraktär ej verifierade |
| 1. BBD-motor · Modellera · BBD-klockfrekvens. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · Klockberoende bandbredd. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · Analog signalöverföring. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · Rekonstruktionsfilter. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · Anti-aliasfilter. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · Klockberoende färgning. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · Frekvensförlust. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · Analog kompression. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · Mättnad. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · Kontrollerad analog imperfektion. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · BBD noise och clock bleed där det är musikaliskt relevant. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · Variabel delaytid utan okontrollerade klick eller glitchar. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 1. BBD-motor · Modellera · BBD-karaktären ska förändras på ett naturligt sätt när klockfrekvens och delaytid förändras. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · BBD 1024/4096. | vst3/Source/Fusion.h:49 | Delvis | tests/Fusion.cpp | Godkänd nivå- och finithetskontroll | Klick och ljudkaraktär ej verifierade |
| 2. DELAY · Delay Time. | vst3/Source/Fusion.h:132 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Feedback. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Colour. | vst3/Source/Fusion.h:200 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Drive. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Dry/Wet. | vst3/Source/Fusion.h:209 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Input gain. | vst3/Source/Fusion.h:209 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Output gain. | vst3/Source/Fusion.h:209 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Modulation Rate. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Modulation Depth. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Möjlighet till temposynkronisering. | vst3/Source/Fusion.h:132 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Fri analoginspirerad delaytid. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Feedback upp till kontrollerad självoscillation. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Mörka, degraderade och organiska repetitioner. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 2. DELAY · Rörmättnad i feedbackloopen. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Rörmättnad på delayutgången. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 2. DELAY · Feedback ska kunna utvecklas musikaliskt och inte enbart bli digital clipping. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · BBD-baserad flanging. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Manual Delay. | vst3/Source/Fusion.h:132 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Rate. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Depth. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Feedback. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Resonance. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Colour. | vst3/Source/Fusion.h:200 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Drive. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Dry/Wet. | vst3/Source/Fusion.h:209 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Positiv och negativ feedback. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Subtil analog flanging. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 3. FLANGER · Extrem resonant och industriell flanging. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 3. FLANGER · LFO-modulation. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Extern modulation. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 3. FLANGER · Flangern ska ha en tydlig analog ljudkaraktär och inte låta som en generisk digital modulationseffekt. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Återskapa den vintageinspirerade stereoensemble-effekten. | vst3/Source/Fusion.h:148 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Originalprincipen omfattar mixning av torr signal och fördröjda, lågpassfiltrerade signaler med fasrelationer som skapar stereobredd. | vst3/Source/Fusion.h:200 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Flera modulerade delay taps. | vst3/Source/Fusion.h:148 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Sextappad ensemble som utökad digital implementation. | vst3/Source/Fusion.h:148 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Stereoensemble. | vst3/Source/Fusion.h:148 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Choruskaraktär. | vst3/Source/Fusion.h:148 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Fasförskjutning. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Långsam och snabb modulation. | vst3/Source/Fusion.h:49 | Delvis | tests/Fusion.cpp | Godkänd nivå- och finithetskontroll | Klick och ljudkaraktär ej verifierade |
| 4. VINTAGE ENSEMBLE · Implementera · Individuella modulationsoffsets. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Stereo Width. | vst3/Source/Fusion.h:228 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Depth. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Rate. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Colour. | vst3/Source/Fusion.h:200 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Drive. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Dry/Wet. | vst3/Source/Fusion.h:209 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 4. VINTAGE ENSEMBLE · Implementera · Effekten ska kunna skapa breda, levande och varma ljudlandskap med tydlig vintagekaraktär. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 4. VINTAGE ENSEMBLE · Implementera · Kontrollera stereokorrelation och monokompatibilitet. | vst3/Source/Fusion.h:228 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Rörkaraktären är en central del av GLÖD. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Implementera en avancerad analoginspirerad tube overdrive-modell. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Asymmetrisk saturation. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Jämna och udda övertoner. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Dynamisk kompression. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Input Drive. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Output Level. | vst3/Source/Fusion.h:209 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Bias. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Warmth. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Tube Mix. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Rörmättnad i delayns feedbackväg. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Rörmättnad på delayutgången. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Oversampling. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Korrekt gain staging. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 5. TUBE ENGINE · Rörmotorn ska kunna gå från subtil värme till tung industriell distorsion. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 5. TUBE ENGINE · Undvik enkel hård clipping eller en ensam tanh-funktion som hela rörmodellen. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 6. COLOUR och filtrering · Originalets Colour-kontroll ska återskapas. | vst3/Source/Fusion.h:200 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 6. COLOUR och filtrering · Justerbart lågpassfilter. | vst3/Source/Fusion.h:200 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 6. COLOUR och filtrering · Från minimal eller ingen filtrering till extrem filtrering. | vst3/Source/Fusion.h:200 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 6. COLOUR och filtrering · Möjlighet att isolera mycket mörka frekvenser och subbas. | vst3/Source/Fusion.h:200 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 6. COLOUR och filtrering · Filtrering i feedbackvägen. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 6. COLOUR och filtrering · Filtrering på effektutgången. | vst3/Source/Fusion.h:200 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 6. COLOUR och filtrering · Korrekt parameter smoothing. | vst3/Source/Fusion.h:115 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 6. COLOUR och filtrering · Stabilitet även vid hög feedback. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 6. COLOUR och filtrering · Filtret ska vara musikaliskt användbart för dub techno, hypnotisk techno och experimentell ljuddesign. | vst3/Source/PluginEditor.h:189 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Originalets LFO-intervall ska implementeras · 0,1–30 Hz. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · LFO Rate. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · LFO Depth. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Intern LFO. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Extern CV/modulation som kan ersätta intern LFO. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Modulation av delaytid. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Modulation av flanger. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Modulation av ensemble. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Modulation av relevanta effektparametrar. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Sine. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Triangle. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Saw. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Square. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Random. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Sample and hold. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Tempo sync. | vst3/Source/Fusion.h:132 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Free running. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 7. MODULATION · Funktioner · Modulation phase. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Stereo phase offset. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 7. MODULATION · Funktioner · Extern CV ska översättas till en faktiskt fungerande DAW-kompatibel modulationslösning, inte en dekorativ kontroll. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Skapa en arbetsyta som återspeglar originalets modulära signalflöde och patchmöjligheter. | vst3/Source/PluginEditor.h:91 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Tydlig signalflödesvisualisering. | vst3/Source/PluginEditor.h:91 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Intern modulation routing. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Extern modulation. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Modulation destinations. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Modulation amount. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Bipolär modulation. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Feedback routing. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Tube routing. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Filter routing. | vst3/Source/Fusion.h:162 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Input och output. | vst3/Source/Fusion.h:209 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Dry/Wet. | vst3/Source/Fusion.h:209 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 8. PATCHER · Samtliga routingfunktioner ska ha verklig påverkan på DSP-motorn. | vst3/Source/Fusion.h:162 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 9. Grafisk design · GLÖD ska ha ett professionellt analoginspirerat gränssnitt med tydliga referenser till Erica Synths Fusion-serien. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 9. Grafisk design · Mörkt industriellt utseende, genomarbetade rattar, tydliga etiketter, bärnstensfärgade detaljer och en varm analog känsla. | vst3/Source/PluginEditor.h:91 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 9. Grafisk design · Skapa separata funktionella flikar · DELAY | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 9. Grafisk design · Skapa separata funktionella flikar · FLANGER | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 9. Grafisk design · Skapa separata funktionella flikar · ENSEMBLE | vst3/Source/Fusion.h:148 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 9. Grafisk design · Skapa separata funktionella flikar · TUBE | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 9. Grafisk design · Skapa separata funktionella flikar · MODULATION | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 9. Grafisk design · Skapa separata funktionella flikar · PATCHER | vst3/Source/Fusion.h:162 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 9. Grafisk design · Skapa separata funktionella flikar · Gemensamma kontroller för input, output, dry/wet och presetval ska vara lättåtkomliga. | vst3/Source/Fusion.h:209 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 9. Grafisk design · Skapa separata funktionella flikar · Flikarna får inte vara olika grafiska representationer av samma enkla DSP-algoritm. Varje arbetsyta ska innehålla sina faktiska funktioner. | vst3/Source/PluginEditor.h:91 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Analog tape-like delay. | vst3/Source/Fusion.h:148 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Dark BBD delay. | vst3/Source/Fusion.h:35 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Dub techno feedback. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Sub-bass echoes. | vst3/Source/PluginEditor.h:189 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Vintage ensemble. | vst3/Source/Fusion.h:148 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Warm chorus. | vst3/Source/Fusion.h:148 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Industrial flanging. | vst3/Source/PluginEditor.h:189 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Tube saturation. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Self-oscillation. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Experimental modulation. | vst3/Source/Fusion.h:85 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Hypnotic techno. | vst3/Source/PluginEditor.h:189 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 10. Presets · Skapa ett omfattande bibliotek med användbara presets för · Atmospheric textures. | vst3/Source/PluginEditor.h:189 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 11. DSP-verifiering · Testa särskilt · Feedback nära självoscillation. | vst3/Source/Fusion.h:169 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 11. DSP-verifiering · Testa särskilt · Extrema delaytider. | vst3/Source/Fusion.h:49 | Delvis | tests/Fusion.cpp | Godkänd nivå- och finithetskontroll | Klick och ljudkaraktär ej verifierade |
| 11. DSP-verifiering · Testa särskilt · Snabb modulation. | vst3/Source/Fusion.h:49 | Delvis | tests/Fusion.cpp | Godkänd nivå- och finithetskontroll | Klick och ljudkaraktär ej verifierade |
| 11. DSP-verifiering · Testa särskilt · Växling mellan BBD-konfigurationer. | vst3/Source/Fusion.h:49 | Delvis | tests/Fusion.cpp | Godkänd nivå- och finithetskontroll | Klick och ljudkaraktär ej verifierade |
| 11. DSP-verifiering · Testa särskilt · Växling mellan effektlägen. | vst3/Source/Fusion.h:49 | Delvis | tests/Fusion.cpp | Godkänd nivå- och finithetskontroll | Klick och ljudkaraktär ej verifierade |
| 11. DSP-verifiering · Testa särskilt · Tube drive vid höga signalnivåer. | vst3/Source/Fusion.h:14 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 11. DSP-verifiering · Testa särskilt · Lågpassfilter vid extremt låga cutoffvärden. | vst3/Source/Fusion.h:200 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 11. DSP-verifiering · Testa särskilt · Stereobredd och fasrelationer. | vst3/Source/Fusion.h:228 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 11. DSP-verifiering · Testa särskilt · Aliasing. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 11. DSP-verifiering · Testa särskilt · DC offset. | vst3/Source/Fusion.h:148 | Delvis | Kodspårning | Kod finns | Funktionsprov i värd saknas |
| 11. DSP-verifiering · Testa särskilt · Parameterautomation. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 11. DSP-verifiering · Testa särskilt · Långvarig stabilitet. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 11. DSP-verifiering · Testa särskilt · GLÖD ska kännas som en avancerad analog effektprocessor med egen karaktär, inte som en förenklad delayplugin. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
| 11. DSP-verifiering · Testa särskilt · Implementera hela specifikationen enligt MASTER DEVELOPMENT ORDER. | — | Ej styrkt | Kodgranskning | Ej verifierat | Kravet kan inte godkännas |
