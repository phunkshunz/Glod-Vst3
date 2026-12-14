# GLÖD · Tube BBD, Flanger & Stereo Chorus (VST3 + Web Prototype)

Original analog-inspired BBD delay, flanger, dual-stage tube overdrive, and stereo phase chorus — delivered with:
1. **Native JUCE 8 / CMake VST3 Plugin** (`vst3/`) for **macOS (arm64 + x86_64)**, **Windows**, and **Linux**
2. **GitHub Actions CI Workflow** (`.github/workflows/build-vst3.yml`) that builds all 3 VST3 bundles automatically on every push
3. **Interactive Web Audio Prototype** (`src/`) with SV / EN switch and 24 presets

## Automatic VST3 Builds via GitHub Actions
1. Upload all files inside this folder (including `.github/workflows/build-vst3.yml` and `vst3/`) to your GitHub repository.
2. Open the **Actions** tab in GitHub.
3. Click the latest **Build GLÖD VST3 (macOS / Windows / Linux)** run.
4. Once finished, download your compiled VST3 bundles under **Artifacts**:
   - `GLOD-macOS-VST3` (includes `install-mac.command`)
   - `GLOD-Windows-VST3` (includes `install-win.bat`)
   - `GLOD-Linux-VST3` (includes `install-linux.sh`)

## Installing into your DAW
- **macOS:** Unzip the artifact and double-click `install-mac.command` (copies to `~/Library/Audio/Plug-Ins/VST3`, removes Gatekeeper quarantine, and ad-hoc signs for Apple Silicon/Intel). If macOS asks, right-click → **Open**.
- **Windows:** Unzip the artifact and double-click `install-win.bat` (auto-elevates to Admin and copies to `C:\Program Files\Common Files\VST3`).
- **Linux:** Unzip the artifact and run `./install-linux.sh` (copies to `~/.vst3`).
- Then restart your DAW or run **Rescan VST3 plugins**.

## Local VST3 Build (Optional)
```bash
cmake -S vst3 -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target GLOD_VST3 -j 4
```

## Web Prototype Development
```bash
npm install
npm run dev
```
