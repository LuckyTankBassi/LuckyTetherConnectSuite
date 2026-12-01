<p align="center">
  <img src="docs/assets/icon.png" width="128" alt="Lucky TetherConnect Suite logo">
</p>

<h1 align="center">Lucky TetherConnect Suite</h1>

<p align="center">
  <b>Use your Android phone's USB tethering on macOS — seamlessly and securely.</b><br>
  No kernel extensions, no Recovery Mode changes, and no SIP disabling required.
</p>

<p align="center">
  <sub>Built by <b>Krishnova Technologies</b> (Lucky Tank) · Release <code>v1.0.0</code></sub>
</p>

<p align="center">
  <a href="https://github.com/LuckyTankBassi/LuckyTetherConnectSuit/releases/latest">
    <img src="https://img.shields.io/badge/Download-DMG%20v1.0.0-0A84FF?style=for-the-badge&logo=apple&logoColor=white" alt="Download DMG v1.0.0">
  </a>
</p>

---

## Overview

macOS does not natively support Android's USB tethering protocol (RNDIS). When you plug in an Android phone and enable USB tethering, macOS normally ignores the interface.

**Lucky TetherConnect Suite** solves this completely in **user space**. It communicates with your phone over USB via `libusb` and exposes a standard macOS virtual network interface (`feth` + Darwin BPF), giving your Mac a fast, reliable internet connection through your phone's mobile data or Wi-Fi.

### Key Features

- **Developed by Krishnova Technologies**: Branded, packaged, and maintained for clean macOS integration.
- **Zero System Compromises**: Runs 100% in user space — no legacy kernel extensions (kexts), no disabling System Integrity Protection (SIP), and no Recovery Mode tweaks.
- **Universal Mac Support**: Native support for both **Apple Silicon** (`arm64`) and **Intel** (`x86_64`) Macs on **macOS 14 Sonoma** or later (CLI supports macOS 13.3+).
- **One-Click Connection & Menu Bar UI**: Connect with a single click from the main SwiftUI window or monitor live upload/download throughput from the menu bar.
- **High-Speed Data Path**: Lock-free C++23 core capable of near-line-rate USB 2.0 throughput (~325 Mbps download / 240–300 Mbps upload in real-world testing).
- **Command-Line Tool Included**: Ships with `luckytetherconnectsuite-cli` for terminal workflows and automation.
- **Multilingual Interface**: Supports 6 languages — English, Spanish, Chinese (Simplified), Japanese, German, and Korean.

---

## Installation

### Option 1: One-Line Terminal Install (Recommended)

Run this in **Terminal** — it downloads the latest release, installs the app into **Applications**, and opens it cleanly without Gatekeeper warnings:

```bash
curl -fsSL https://raw.githubusercontent.com/LuckyTankBassi/LuckyTetherConnectSuit/main/install.sh | bash
```

### Option 2: Manual DMG Install

1. Download the latest **Lucky TetherConnect Suite `.dmg`** from the [Releases page](https://github.com/LuckyTankBassi/LuckyTetherConnectSuit/releases).
2. Open the disk image and drag **Lucky TetherConnect Suite** into your **Applications** folder.
3. Launch **Lucky TetherConnect Suite** from **Applications**.
4. Click **Enable Background Component**, then approve it once in **System Settings › General › Login Items & Extensions**.

> [!NOTE]
> If a build is ad-hoc signed (not notarized with an Apple Developer ID), macOS Gatekeeper may block it on first launch. After copying the app to **Applications**, run:
> ```bash
> xattr -dr com.apple.quarantine /Applications/LuckyTetherConnectSuite.app
> ```

---

## Usage

1. Connect your Android phone to your Mac with a USB data cable.
2. On your phone, enable **USB Tethering** in Settings (Network & Internet / Hotspot & Tethering).
3. Open **Lucky TetherConnect Suite** and click **Connect**.
4. macOS will automatically configure IP/DHCP on the virtual network interface and route traffic through your phone.

You can close the main window at any time — the app stays active in the macOS menu bar while connected.

### Command-Line Tool (`luckytetherconnectsuite-cli`)

You can install the CLI symlink into `/usr/local/bin` from inside the app's **Settings** page, or invoke it directly from the app bundle:

```bash
sudo /Applications/LuckyTetherConnectSuite.app/Contents/MacOS/luckytetherconnectsuite-cli
```

---

## Building from Source

### Prerequisites

- macOS with **Xcode** (Swift 6.2 / macOS SDK)
- **CMake** (`>= 3.24`)
- **pkg-config** & **autoconf/automake/libtool** (for building universal `libusb` via `scripts/build-libusb.sh`)

### One-Shot Release Build (App + DMG)

```bash
./scripts/build-release.sh
```

This builds universal `libusb`, compiles the C++23 core and CLI, runs C++ unit tests, builds the SwiftUI app and privileged helper, and packages `dist/LuckyTetherConnectSuite.app` and `dist/LuckyTetherConnectSuite-1.0.0.dmg`.

### C++ Core & Tests Only

```bash
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

---

## Architecture

```text
Android Phone ──(USB / RNDIS)──▶ Lucky TetherConnect Suite ──(feth + BPF)──▶ macOS Network Stack
```

- **C++23 Core (`src/`)**: `libusb` bulk/control transfers, RNDIS protocol state machine, lock-free SPSC frame rings, and Darwin BPF + `feth` virtual NIC management.
- **C ABI (`include/luckytetherconnectsuite/capi/`)**: Clean `extern "C"` boundary (`libluckytetherconnectsuite.dylib`) consumed by Swift.
- **SwiftUI App & Privileged Helper (`gui/`)**: Unprivileged UI app communicating over XPC with a `SMAppService` LaunchDaemon (`luckytetherconnectsuite-helper`).

---

## Credits & License

- **Lucky TetherConnect Suite** (`v1.0.0`) — Developed and maintained by **Krishnova Technologies** (**Lucky Tank**).
- Licensed under the **MIT License** — see [LICENSE](LICENSE) and [NOTICE.md](NOTICE.md). Includes `libusb` under LGPL-2.1.
