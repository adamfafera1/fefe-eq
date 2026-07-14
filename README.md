# FefeEQ

A 5-band equalizer Audio Unit plugin for Logic Pro on macOS.

## Download

Get the latest macOS installer from the [Releases](https://github.com/adamfafera1/fefe-eq/releases) page:

**[Download FefeEQ for macOS](https://github.com/adamfafera1/fefe-eq/releases/latest)**

## Install

1. Open `FefeEQ-1.0.0-macOS.pkg`
2. If macOS warns about an unidentified developer, right-click the file and choose **Open**
3. In Logic Pro, go to **Settings → Plug-in Manager** and **Reset & Rescan Selection**
4. Insert on a track: **Audio FX → Audio Units → FefeSound → FefeEQ**

## Features

- 5 fixed peaking bands: 80 Hz, 250 Hz, 1 kHz, 4 kHz, 12 kHz
- Per-band gain from -12 dB to +12 dB (0 dB at center)
- Output trim (-12 dB to +12 dB)
- Live input/output waveform display
- Reset button (all bands + output to 0 dB)
- Standalone test app included (`/Applications/FefeEQ.app`)

## Build from source

```bash
cmake --preset default
cmake --build --preset default
```

Create the installer:

```bash
chmod +x scripts/build-installer.sh
./scripts/build-installer.sh
```

Validate the AU:

```bash
auval -v aufx FEq5 Fefe
```

## Requirements

- macOS (Apple Silicon)
- Logic Pro or any AU-compatible host
