# GLÖD — Multimode Analog Character Effects Rebuild

Status: active rebuild branch  
Product: native JUCE/C++ stereo VST3 effect  
Visual direction: warm ivory faceplate, dark walnut side cheeks, brass hardware, tube amber glow. Preserve GLÖD's identity while expanding it into a genuine multi-workspace effect instrument.

## Product goal

Develop the existing BBD/tube-inspired delay processor into a cohesive effect system with distinct Delay, Flanger and Vintage Ensemble modes, shared tube/colour character, modulation routing and a visible patch/signal-flow workspace.

## Main workspaces

1. **DELAY** — short/long BBD character, time, feedback, filtering, saturation and stereo offset.
2. **FLANGER** — short modulated delay, manual sweep, LFO sync/free rate, feedback/regeneration, stereo phase and through-zero-style character where practical.
3. **ENSEMBLE** — multi-voice modulated delay taps, phase-offset LFOs, low-pass coloration and mono-to-wide-stereo treatment.
4. **TUBE** — input/output drive, bias, asymmetric saturation, feedback-path drive and output trim.
5. **MODULATION** — LFOs, sample & hold, slow drift, envelope follower, tempo sync, depth and destination assignment.
6. **PATCHER** — visual signal routing for dry, delay, feedback, tube, colour and modulation paths. Routing changes must map to actual DSP topology.
7. **SCOPE** — input/output waveform, feedback activity, modulation display and stereo correlation/width meter.
8. **PRESETS** — factory/user presets, categories, favourites, A/B compare and reliable state recall.

## DSP character

- Short delay range up to approximately 20 ms; long range up to approximately 200 ms, with a clear distinction between ranges.
- BBD-inspired bandwidth limitation, clock-related darkening/character and optional subtle modulation; avoid presenting a generic clean digital delay as a literal BBD circuit.
- Feedback path with controllable tube-style asymmetric saturation and safe limiting/soft clipping to prevent uncontrolled runaway.
- Continuously adjustable low-pass Colour filter in wet and feedback paths.
- Flanger mode with high-resolution short delay modulation and controllable regeneration.
- Vintage ensemble mode combining dry signal with multiple filtered, phase-offset delayed voices for mono-to-stereo width.
- LFO range 0.1–30 Hz; free and tempo-synchronised modes.
- Mono/stereo input support and stereo output.
- Proper parameter smoothing, denormal protection and stable tail handling.

## UI direction

The native editor is organised as six persistent workspaces: DELAY, FLANGER, ENSEMBLE, TUBE, MODULATION and SCOPE. The first three select the corresponding audible effect mode; the remaining workspaces expose shared sound-shaping and monitoring controls without silently changing the selected effect.

## UI direction

- Persistent top bar: preset browser, undo/redo where feasible, A/B, bypass, power and language.
- Workspace tabs: Delay, Flanger, Ensemble, Tube, Modulation, Patcher, Scope.
- Large central signal visualisation changes by workspace.
- Hardware-like controls, readable labels and live numeric values.
- Every tab must control the real DSP engine; no decorative-only controls.
- Resizable UI and tested layout at compact and large sizes.

## Engineering sequence

### Phase 0 — Baseline and guardrails
- Keep existing known-good JUCE VST3 build.
- Verify universal macOS x86_64 + arm64 slices, VST3 bundle and installer.
- Preserve existing parameter IDs where possible to avoid breaking old sessions.

### Phase 1 — DSP model
- Introduce explicit effect mode and mode-specific parameter groups.
- Separate BBD-style delay, flanger delay and ensemble voice processing into testable DSP components.
- Define safe feedback bounds and parameter smoothing.

### Phase 2 — Modes
- Implement and tune Delay, Flanger and Vintage Ensemble independently.
- Add tube coloration selectable for input, wet path, feedback path and output.
- Add stereo routing and mono compatibility.

### Phase 3 — Modulation and patcher
- Add tempo-synced/free LFOs, sample & hold, drift and envelope follower.
- Add assignable modulation destinations with depth/polarity.
- Patcher UI must represent and control actual signal graph.

### Phase 4 — UI and presets
- Build the full tabbed interface and central scope/visualizer.
- Add preset categories, A/B compare and robust APVTS state migration.

### Phase 5 — Release validation
- Audio tests for impulse response, feedback stability, mono compatibility, stereo width, automation and state restore.
- Universal Intel/Apple Silicon build, VST3 validation and packaged .command installer.

## Current baseline limitations (verified from existing native source)

- Existing DSP already has stereo delay lines, colour low-pass filters, asymmetric tube-style shaping, feedback state and modulation oscillators.
- Existing parameter set is limited to delay time, feedback, drive, colour, input, LFO rate, modulation depth, mix, output, BBD range, CV source and phase invert.
- The native editor now has six tabbed workspaces with mode-linked Delay/Flanger/Ensemble tabs, dedicated Tube and Modulation control pages, and a live output/LFO monitor page. The full assignable patcher, preset browser and full stereo correlation scope remain outstanding.
- Current processor exposes one main stereo input and output bus.

These are rebuild tasks, not claims that the current plugin already supports them.
