<h1 align="center">
  <img src="extras/livearea/pic0.png" alt="James Cameron's Avatar PS Vita Banner" width="700"><br>
  James Cameron's Avatar · PS Vita Port
</h1>

<p align="center">
  <b>Native port of James Cameron's Avatar (Gameloft) for PlayStation Vita and PlayStation TV.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-PS%20Vita%20%7C%20PS%20TV-003791.svg?style=flat-square&logo=playstation" alt="Platform" />
  <img src="https://img.shields.io/badge/Origin-iOS-000000.svg?style=flat-square&logo=apple" alt="Origin" />
  <img src="https://img.shields.io/badge/Title%20ID-PSVAVTR01-ff69b4.svg?style=flat-square" alt="Title ID" />
  <img src="https://img.shields.io/badge/Engine-Gameloft%20pig%20%2B%20Lua%205.1-brightgreen.svg?style=flat-square" alt="Engine" />
  <img src="https://img.shields.io/badge/Renderer-vitaGL%20%28GLES%201.1%20%2F%202.0%29-orange.svg?style=flat-square" alt="Renderer" />
  <img src="https://img.shields.io/badge/Status-WIP-red.svg?style=flat-square" alt="Status" />
</p>

<p align="center">
  <a href="#-description">Description</a> •
  <a href="#-features">Features</a> •
  <a href="#-controls">Controls</a> •
  <a href="#-installation">Installation</a> •
  <a href="#-known-issues">Known Issues</a> •
  <a href="#-building-from-source">Build</a> •
  <a href="#-credits">Credits</a>
</p>

---

## 📖 Description

**James Cameron's Avatar** is a Gameloft game for iOS, shipped as `AVATAR_v1.0.6_os221.ipa` (version 1.0.6,
`MinimumOSVersion` 2.2.1). The executable is a 32-bit ARM Mach-O (`AVATAR`, stripped, FairPlay `cryptid 0`).
This is **not** an Android port: there is no `.so` and no JNI. The IPA is loaded on the Vita by the project's own
**Mach-O loader** (static dyld, fixed base `MACHO_SLIDE = 0x98000000`) and a small **Objective-C / iOS runtime**,
with graphics going through [vitaGL](https://github.com/Rinnegatamante/vitaGL) (GLES 1.1 / 2.0 mapped to vitaGL).

The game itself is Gameloft's C++ engine (in-house `pig` library, uSTL containers) with **Lua 5.1** game states
(`states`, `clev` packs). Its ObjC classes are `AppController` (delegate), `EAGLView` and `Accelerometer`. There is
no MainWindow nib: `UIApplicationMain` creates the window and `EAGLView` from the delegate. The game uses no
`MPMoviePlayerController`, so it has no videos. Audio uses OpenAL plus AudioSession.

### ✨ Loader Architecture

| Component | File(s) | Role & Emulation Functionality |
|---|---|---|
| **Mach-O Loader** | `source/macho.c`, `source/macho.h` | Custom static dyld and 32-bit Mach-O executable loader with fixed base address (`MACHO_SLIDE = 0x98000000`). Applies data segment rebases, resolves import tables (`__la_symbol_ptr`, `__nl_symbol_ptr`), and binds stubs for unhandled symbols. |
| **Assembly Glue & Trampolines** | `source/asm.S` | `call_guest` and `call_guest6` (preserve `r9`). `ml_align_call` (bridges iOS 4-byte stack alignment to VitaSDK/newlib 8-byte AAPCS). `ml_unimpl_entry` (auto-logging unimplemented stub). |
| **Darwin / POSIX Subsystem** | `source/darwin.c`, `source/darwin.h` | Darwin libc, libgcc, pthreads, and sockets emulation. Thread-safe POSIX wrapper with `SceUID` tracking (prevents fatal crashes on `pthread_detach`). High-precision `mach_absolute_time()` mapped to `sceKernelGetProcessTimeWide()`. |
| **Variadic Formatter** | `source/darwin_printf.c`, `source/darwin_printf.h` | Printf engine tailored to Darwin's ARM ABI: reads 64-bit doubles and integers from unaligned word boundaries, with native support for Objective-C's `%@` specifier (`NSString*`). |
| **Mini-runtime ObjC / UIKit** | `source/objc.c`, `source/objc.h`, `source/uikit.c`, `source/foundation.c` | Fast selector-based dispatching with `objc_msgSend` and `objc_msgSend_stret`. Emulates `NSString`, `UIFont` (rendered using a FreeType glyph atlas), `NSBundle` (`resourcePath`), `NSCalendar`, `UIDevice`, and on-screen keyboard via `sceImeDialog`. |
| **OpenGL ES Graphics Backend** | `source/gles.c`, `source/gles.h`, `source/vitagl_no_splash.c` | GLES1 and GLES2 pipeline powered by vendored `vitaGL` compiled with `SOFTFP_ABI=1`. Virtual FBO supports display orientation rotation and aspect-ratio scaling (portrait/landscape to Vita's native 960x544). Converts `GL_FIXED` vertex arrays and disables blocking splashscreens. |
| **CgBI PNG Decoder** | `source/cgbi.c`, `source/cgbi.h` | Native decompressor and BGR-to-RGB byte-swap converter for Apple's proprietary CgBI-optimized PNG assets, allowing intact IPA bundles to load directly without offline conversion. |
| **CoreAudio / OpenAL Backend** | `source/coreaudio.c`, `source/openal.c`, `source/audio.c` | Emulates AudioUnit RemoteIO and AudioSession on a dedicated high-priority `sceAudioOut` audio thread. OpenAL (`alGenSources`) on top of the same backend. |
| **Input Subsystem** | `source/input.c`, `source/input.h` | Maps PS Vita physical buttons and front capacitive multitouch screen to iOS touch events (`UITouchPhaseBegan`, `Moved`, `Ended`). Tilt (`Accelerometer`) is mapped to the left stick. |
| **Logging Subsystem** | `source/log.c`, `source/log.h` | Rotating on-device file logger (`ux0:data/avatar/logs/log_001.log` .. `log_999.log`) and live stdout streaming. |
| **Options Menu** | `source/options.c`, `source/options.h` | SELECT + START menu for rotation, filter and related display options (`options.txt`). |
| **Game Patches & Glue** | `source/patch.c`, `source/port_config.h` | Game-specific memory patches, symbol redirection and per-game configuration. |

### 🔧 Critical iOS on PS Vita ABI Rules

1. **`r9` as a Scratch Register**: in Apple's Darwin ARMv6/v7 ABI, `r9` is a scratch register; in the AAPCS used by
   VitaSDK/newlib it is callee-saved or reserved. The loader is compiled with `-ffixed-r9`, and every transfer into
   the game binary goes through `call_guest` / `call_guest6` in `source/asm.S`.
2. **SoftFP Calling Convention**: iOS 32-bit binaries pass floats in integer registers (`r0..r3`). `vitaGL` is built
   with `SOFTFP_ABI=1` so internal calls and GXM commands (`sceGxmSetViewport`, etc.) keep argument alignment.
3. **4-Byte Stack Alignment**: iOS code only guarantees 4-byte stack alignment, while newlib (`printf`, `malloc`,
   math) expects 8 bytes. All C callbacks invoked by the game enter through `ml_align_call`.
4. **FairPlay DRM Decryption**: the Mach-O in the IPA must be fully decrypted (`cryptid = 0`). Binaries dumped
   from an encrypted app package crash immediately with a Data Abort when loaded.

### 🧩 Engine Facts

| | |
|---|---|
| TITLEID / slug | `PSVAVTR01` / `avatar` |
| Boot path | `UIApplicationMain` with delegate class `AppController` |
| Audio | OpenAL (`alGenSources`) + AudioSession; sound data packed in `sounds` (custom container, decoded by the game) |
| Video | None (no `MPMoviePlayerController` import) |
| Controls | Touch + tilt (`Accelerometer` delegate) → left stick; `controls.txt` for on-screen buttons |
| Drawable rotation | 1 (Info.plist has no orientation; the game calls `setStatusBarOrientation:animated:`, to be verified on console) |

---

## 🎨 LiveArea

<table>
  <tr>
    <th align="center">Icon (<code>icon0.png</code>)</th>
    <th align="center">Startup (<code>startup.png</code>)</th>
  </tr>
  <tr>
    <td align="center"><img src="extras/livearea/icon0.png" alt="James Cameron's Avatar LiveArea Icon" width="128"></td>
    <td align="center"><img src="extras/livearea/startup.png" alt="James Cameron's Avatar LiveArea Startup" width="280"></td>
  </tr>
  <tr>
    <th align="center">Background (<code>bg0.png</code>)</th>
    <th align="center">Banner (<code>pic0.png</code>)</th>
  </tr>
  <tr>
    <td align="center"><img src="extras/livearea/bg0.png" alt="James Cameron's Avatar LiveArea Background" width="420"></td>
    <td align="center"><img src="extras/livearea/pic0.png" alt="James Cameron's Avatar LiveArea Banner" width="420"></td>
  </tr>
</table>

---

## 🎮 Status & Playability

**Status: WIP (v01.00)**: the port builds and stages its data, but the last console run recorded in the repo
stops before the game's `main`. It has not been shown to reach gameplay yet.

- [x] **Build & staging**: `build/avatar.vpk` builds (`psvita-toolkit build --preset debug`); `ux0_data/avatar/`
  is staged with `tools/stage_data.sh`.
- [x] **Loader**: `rebase.bin` 23693 words, `binds.bin` 383 slots / 272 symbols; `__text` coverage 92.6%. All
  imports resolve to an implementation, an auto-generated empty class, a synthesized NSString constant, or a
  logged `unimpl` stub.
- [ ] **First console boot (gate)**: the log reaches the delegate (`applicationDidFinishLaunching` returns).
  *Not yet verified on console.*
- [ ] **Graphics (gate)**: first frame (`renderbufferStorage:fromDrawable:`, `vivo: N frames`), orientation,
  textures (PVRTC / PNG-CgBI) and geometry. *Not yet verified on console.*
- [ ] **Touch & controls**: touch reaches `touchesBegan/Moved/Ended`; `controls.txt` calibrated; accelerometer
  axis and sign. *Not yet verified on console.*
- [ ] **Audio / video**: SFX and music audible and looping. *Not yet verified on console.*
- [ ] **Saves, language, stability**: saves in `ux0:data/avatar/Documents` survive restarts; 30-minute session
  without crash. *Not yet verified on console.*

### 📌 Last Recorded Console Run

`logs/avatar_001.log` (197 lines) shows the loader working up to the start of the game: the Mach-O image is mapped
at `0x98001000`, 383 binds and 181 initializers are processed, and `objc: 3 clases del juego` is logged. It then
stops with:

```text
FATAL sin símbolo _main y no se encontró la llamada en start (0x0000E460)
```

The stripped binary has no `_main` symbol, and the loader did not find the call to `main` from the entry point.
This is the next thing to fix (see [Known Issues](#-known-issues)). The run's device is inferred from the log
path and format; <!-- TODO: confirm the device and build the log came from -->.

---

## ✨ Features

| Feature | Status | Notes |
| :--- | :---: | :--- |
| Boots to gameplay | ❌ | Last recorded run stops before `main` (`FATAL sin símbolo _main`). |
| Graphics / renderer | 🧪 | GLES1/2 → vitaGL (`SOFTFP_ABI=1`), 960x544, rotation option. First frame not yet verified. |
| Audio & music | 🧪 | OpenAL + AudioSession over `sceAudioOut`; `.ogg` music/sounds staged. Not yet heard on console. |
| Video / cutscenes | ➖ | The game does not use `MPMoviePlayerController`; no videos. |
| Physical buttons | 🧪 | Mapped to iOS touch events via `controls.txt`. Not yet tested on console. |
| Analog sticks / camera | 🧪 | Tilt (`Accelerometer`) to left stick. Not yet tested on console. |
| Touch screen | 🧪 | Front touch screen mapped to `UITouch` phases. Not yet tested on console. |
| Button remapping / port menu | 🧪 | SELECT + START options menu (`options.c`). Not yet tested on console. |
| Save data | 🧪 | Written to `ux0:data/avatar/Documents` (iOS `Documents/`). Not yet tested on console. |
| Native trophies | ➖ | Not implemented. |
| Languages | 🧪 | Follows the Vita system language (the log reports `es` on the test run). Not yet verified in-game. |
| Performance | ❌ | Not measured yet. |
| Online / IAP / ads | ➖ | ❔ <!-- TODO: verify the game's online, IAP and ad behavior --> |
| PS TV | ➖ | Not tested. |

Legend: `✅ Working (verified on console) · 🧪 Implemented, not yet verified on console · 🟡 Partial · ❌ Not working · ➖ Not applicable · ❔ Not documented yet`

---

## 🎯 Controls

| Vita input | Action |
| :--- | :--- |
| Left Analog / D-Pad | ❔ <!-- TODO: confirm in-game mapping --> |
| Touch screen | Game touch controls (`UITouch` began / moved / ended) |
| Tilt (Vita motion) | Left stick (`Accelerometer` delegate) |
| SELECT + START | Port options menu (rotation, filter, related display options) |

On-screen button layout is set in `ux0:data/avatar/controls.txt` (edit by FTP).

---

## 📋 Prerequisites

To run this port on your PS Vita or PS TV, you will need:

1. A PS Vita / PS TV console running Custom Firmware (**HENkaku** or **Enso**).
2. [**kubridge**](https://github.com/TheOfficialFloW/kubridge/releases) installed as a kernel plugin
   (`ur0:tai/config.txt` under `*KERNEL`).
3. [**libshacccg.suprx**](https://github.com/Rinnegatamante/ShaRKBR33D/releases/latest) installed in `ur0:data/`.
4. A legally obtained, **decrypted** copy of James Cameron's Avatar **v1.0.6** for iOS
   (`AVATAR_v1.0.6_os221.ipa`, `cryptid 0`).

---

## 📦 Installation

1. Install `avatar.vpk` on your console using **VitaShell**.
2. Stage the game data (`ux0_data/avatar/`) with `tools/stage_data.sh`, then copy it to the Vita with
   `python3 -I tools/deploy_data.py` (FTP, see [Building from Source](#-building-from-source)).
3. Launch the game from the LiveArea. Logs are written to `logs/`.

### Final File Structure in `ux0:data/avatar/`

```text
ux0:data/avatar/
├── game_app/          <- Extracted iOS game bundle (AVATAR.app: .png, .caf, .fsb, plist assets)
├── rebase.bin         <- Rebase relocation table generated by tools/ios_prep.py
├── binds.bin          <- Import bind table generated by tools/ios_prep.py
├── nib.txt            <- Generated by tools/nib_prep.py
├── controls.txt       <- On-screen button layout (edit by FTP)
├── Documents/         <- Game save directory (mapped to iOS Documents/)
└── logs/              <- Runtime logs (log_001.log .. log_999.log / avatar_NNN.log)
```

<!-- TODO: confirm the exact staged layout against `tools/stage_data.sh`. -->

---

## 🐛 Known Issues

- **Boot stops before `main`**: the last recorded run ends with `FATAL sin símbolo _main y no se encontró la
  llamada en start`. The binary is stripped, so crash triage relies on `otool -tV` and strings.
- **Missed rebases**: a data abort at an address below `0x02000000` means a pointer was not rebased. Look for it
  as `DUDA` in `ux0_data/avatar/report.txt` (850 candidates were rejected by the heuristic).
- **Missing binds**: imports are only reached through non-lazy pointers, so a missing bind shows up as a call to 0.
  Check `binds.bin` coverage on the first crash.
- **Logs and crash dumps**: the loader writes `ux0:data/avatar/logs/` (`log_NNN.log`). Crash dumps (`.psp2dmp`) go to
  `ux0:data/`; the repo's `logs/` folder keeps pulled copies. Pull them with `python3 -I tools/deploy_data.py --logs`.
- **Unimplemented calls**: an `objc: -[X sel] sin implementar` or `unimpl: _foo` log line means the runtime needs
  that method or function.

---

## 🔨 Building from Source

### Prerequisites

- [VitaSDK](https://vitasdk.org) (`$VITASDK`) with `kubridge`, `vitashark` and `pthread`.
- CMake 3.14+ and Make; Python 3 for the tools.
- The decrypted IPA (`AVATAR_v1.0.6_os221.ipa`) kept locally. It is not committed to the repo.
- `vitaGL` is **vendored** in `vendor/vitaGL` (see `vendor/vitaGL/VENDORED.md`) and built with `SOFTFP_ABI=1`.

### Build Steps

```bash
# Initialize a port from an IPA with psvita-port-toolkit (command as run for this repo):
psvita-toolkit init --ipa /path/to/AVATAR_v1.0.6_os221.ipa

# Validate LiveArea assets:
psvita-toolkit livearea validate

# Build vitaGL with SoftFP ABI support:
cd vendor/vitaGL && ./build_vitagl.sh && cd ../..

# Configure and compile the VPK:
cmake -B build
cmake --build build
```

Output: `build/avatar.vpk`. Day-to-day builds and deploys use `psvita-toolkit build --preset debug`.

> `psvita-toolkit` is a standalone tool kept outside this repository.

### Deploy & Debug

```bash
# Stage game data from the IPA into ux0_data/avatar/
tools/stage_data.sh

# Upload ux0_data/avatar/ to ux0:data/avatar/ (FTP, IP 192.168.3.15 in .psvita-toolkit.json)
python3 -I tools/deploy_data.py

# Pull the newest logs from the console
python3 -I tools/deploy_data.py --logs
```

Architecture and phase notes: [`PORTING_PLAN.md`](PORTING_PLAN.md). Bug-by-bug log: [`port_progress.md`](port_progress.md).

### Tools (`tools/`)

- `ios_prep.py`: analyzes the Mach-O, verifies `cryptid == 0`, and generates `rebase.bin` and `binds.bin`.
- `nib_prep.py`, `gen_cxx.py`: nib and C++ helper generation.
- `annotate.py`: disassembles functions, resolving PIC calls, ObjC selectors, classes and literal strings.
- `cgbi_check.py`: verifies and extracts Apple CgBI-compressed PNG files.
- `printf_check.py`: validates variadic format specifiers and alignment.
- `macho_prep.py`: thin/fat Mach-O analysis from the shared boilerplate.
- `stage_data.sh`: builds `ux0_data/avatar/` from the IPA.
- `deploy_data.py`: incremental FTP deployment to the Vita (VitaShell, port 1337), with `--logs` to pull logs.
- `sync_runtime.sh`: copies the shared iOS runtime from the master port (`Asphalt-Audi-RS3-iOS-vita/source`).
- `controls.example.txt`: example `controls.txt`.

---

## 📁 Project Structure

- `source/`: loader, runtime and game glue (`main.c`, `macho.c`, `asm.S`, `objc.c`, `gles.c`, `audio.c`,
  `input.c`, `options.c`, `patch.c`, `port_config.h`). The shared runtime is synced from the master port.
- `tools/`: Mach-O preparation, staging and FTP deployment scripts.
- `extras/livearea/`: LiveArea assets (`icon0.png`, `pic0.png`, `startup.png`, `bg0.png`, `template.xml`).
  These are copied into `sce_sys/` by `vita_create_vpk` in `CMakeLists.txt`.
- `vendor/vitaGL/`: vitaGL built from source.
- `decompiled/`: local analysis dumps (git-ignored).
- `PORTING_PLAN.md`: living port plan and phases. `port_progress.md`: progress log.

---

## 📜 Disclaimer

**James Cameron's Avatar** is a trademark of its respective owners. The work presented in this repository is unofficial
and is not produced, endorsed, or sanctioned by them, by Gameloft, or by any affiliated entities.

This software does NOT contain original game code, binaries, copyrighted graphics, or game assets. The authors do
not promote or condone piracy in any way. To play, you must provide your own legally obtained, decrypted copy of
the game (`.ipa`).

---

## ☕ Support My Work

This project is **free** and will stay free. If you enjoy it, a tip from **$1** helps me keep porting games to the PS Vita:

<p align="center">
  <a href="https://ko-fi.com/metalsyntax"><img src="https://ko-fi.com/img/githubbutton_sm.svg" alt="Support me on Ko-fi"></a>
</p>

- **Ko-fi:** [ko-fi.com/metalsyntax](https://ko-fi.com/metalsyntax)
- **PayPal:** [paypal.me/MetalSyntax](https://paypal.me/MetalSyntax)
- **Bitcoin (BTC):** `133HdCsaWxdjTfmwpgGVykByhNBV338uRc`

**Ko-fi supporters get:**
- **Early access** to new ports before their public release (test builds of upcoming projects).
- **Data preparation scripts and step-by-step guides** to set up your own game files for each new port.
- A say in which games I port next.

> Game files are never distributed. You always need your own legally obtained copy of the game.

---

## 👥 Credits

- **Gameloft**: original developer of James Cameron's Avatar (iOS).
- **James Cameron / Lightstorm Entertainment**: the film the game is based on.
- **MetalSyntax**: this port.
- **Rinnegatamante**: for [`vitaGL`](https://github.com/Rinnegatamante/vitaGL) and the PS Vita porting scene.
- **TheFloW**: for `kubridge` and foundational techniques for loading executables on PS Vita.
- **Bythos**: for [`kubridge`](https://github.com/bythos14/kubridge).
- **Vita Community**: to all developers and enthusiasts in the PS Vita homebrew community.

---

## 📄 License

<!-- TODO: this repository has no LICENSE file. Add one or state the license here. -->

`vendor/vitaGL` is licensed under LGPL-3.0 (see `vendor/vitaGL/COPYING.LESSER`). The game, its assets and its
binaries remain the property of their owners and are not distributed with this project.
