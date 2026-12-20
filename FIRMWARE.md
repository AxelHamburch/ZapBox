# Firmware Release Process (Copilot Workflow)

**⚠️ IMPORTANT: This is THE ONLY authoritative source for firmware releases. Follow these steps exactly.**

This is an automated workflow guide for GitHub Copilot to create firmware releases.

## ⚡ Quick Start - DO THIS FIRST

**ALWAYS start by getting the current Bitcoin block height:**
```powershell
Invoke-WebRequest -Uri "https://mempool.space/api/blocks/tip/height" -UseBasicParsing | Select-Object -ExpandProperty Content
```

This becomes your version number: `vBLOCKHEIGHT` (e.g., v936746)

## 📋 Release Strategy

- **Hardware Variants:**
  - **Standard** (T-Display-S3): `vBLOCKHEIGHT` format
  - **Headless** (ESP32 Dev): `vBLOCKHEIGHTh` suffix (note the 'h')
  - **Touch 3.5"** (JC3248W535C): `vBLOCKHEIGHTt` suffix (note the 't')
  - **ESP32-C3-21-1** (ESP32-C3-WROOM-02): `vBLOCKHEIGHTc` suffix (note the 'c')
- **Release Approach:** Versions can be released individually (e.g., touch3.5 only) or as a group
- **Binary files:** Copied WITHOUT any suffix (just `bootloader.bin`, `partitions.bin`, `firmware.bin`)

### ⚠️ ESP32-C3-21-1: Only release when explicitly requested!

**Do NOT automatically include the ESP32-C3-21-1 (`vBLOCKHEIGHTc`) in every release.**
The C3 variant is only built and released when the user explicitly asks for it (e.g., "also release the C3 firmware").
In a standard 3-variant release (Standard + Headless + Touch 3.5"), skip all C3 steps entirely.

## Automated Release Steps

### 1. Update Version in platformio.ini

Update the VERSION flag with the block height from step above:
```ini
-DVERSION=\"v936746\"
```

### 2. Create Firmware Directories (for the variants you are releasing)

```powershell
mkdir installer/firmware/v936746      # Standard version
mkdir installer/firmware/v936746h     # Headless version (note the 'h' suffix)
mkdir installer/firmware/v936746t     # Touch 3.5" version (note the 't' suffix)
mkdir installer/firmware/v936746c     # ESP32-C3-21-1 version (note the 'c' suffix)
```

Create only the directories needed for the current release.

### 3. Create manifest.json files (for the variants you are releasing)

**Standard version** - Create `installer/firmware/v936746/manifest.json`:
```json
{
  "name": "ZapBox",
  "version": "v936746",
  "new_install_prompt_erase": true,
  "builds": [
    {
      "chipFamily": "ESP32-S3",
      "parts": [
        { "path": "bootloader.bin", "offset": 0 },
        { "path": "partitions.bin", "offset": 32768 },
        { "path": "firmware.bin", "offset": 65536 }
      ]
    }
  ]
}
```

**Headless version** - Create `installer/firmware/v936746h/manifest.json`:
```json
{
  "name": "ZapBox Headless",
  "version": "v936746h",
  "new_install_prompt_erase": true,
  "builds": [
    {
      "chipFamily": "ESP32",
      "parts": [
        { "path": "bootloader.bin", "offset": 4096 },
        { "path": "partitions.bin", "offset": 32768 },
        { "path": "firmware.bin", "offset": 65536 }
      ]
    }
  ]
}
```

**Touch 3.5" version** - Create `installer/firmware/v936746t/manifest.json`:
```json
{
  "name": "ZapBox Touch 3.5\"",
  "version": "v936746t",
  "new_install_prompt_erase": true,
  "builds": [
    {
      "chipFamily": "ESP32-S3",
      "parts": [
        { "path": "bootloader.bin", "offset": 0 },
        { "path": "partitions.bin", "offset": 32768 },
        { "path": "firmware.bin", "offset": 65536 }
      ]
    }
  ]
}
```

**ESP32-C3-21-1 version** - Create `installer/firmware/v936746c/manifest.json`:
```json
{
  "name": "ZapBox esp32-c3-21-1",
  "version": "v936746c",
  "new_install_prompt_erase": true,
  "builds": [
    {
      "chipFamily": "ESP32-C3",
      "parts": [
        { "path": "bootloader.bin", "offset": 0 },
        { "path": "partitions.bin", "offset": 32768 },
        { "path": "firmware.bin",   "offset": 65536 }
      ]
    }
  ]
}
```

**⚠️ Important differences:**
- Headless uses `"chipFamily": "ESP32"` (not ESP32-S3)
- Headless bootloader offset is `4096` (not 0)
- Touch 3.5" uses `"chipFamily": "ESP32-S3"`
- Touch 3.5" manifest name should clearly identify the hardware
- ESP32-C3-21-1 uses `"chipFamily": "ESP32-C3"`, bootloader offset `0`

### 4. Update Web Installer (match the installer page to the released variant)

**Standard installer (`installer/index.html`) - 4 locations total**

**Location 1: Standard version dropdown (~line 68)** - Add new version at TOP:
```html
<option value="./firmware/v936746/manifest.json">v936746 (Latest - Short description)</option>
```
Remove "(Latest)" from the previous top version.

**Location 2: Standard flash button (~line 90)** - Update manifest path:
```html
<esp-web-install-button id="flash-button" manifest="./firmware/v936746/manifest.json">
```

**Location 3: Headless version dropdown (~line 101)** - Add new version at TOP:
```html
<option value="./firmware/v936746h/manifest.json">v936746h (Latest - Short description)</option>
```
Remove "(Latest)" from the previous top headless version.

**Location 4: Headless flash button (~line 107)** - Update manifest path:
```html
<esp-web-install-button id="flash-button-headless" manifest="./firmware/v936746h/manifest.json">
```

**Touch 3.5" installer (`installer/touch3.5/index.html`) - 2 locations total**

**Location 1: Touch 3.5" version dropdown** - Add new version at TOP:
```html
<option value="../firmware/v936746t/manifest.json">v936746t (Latest - Short description)</option>
```
Remove `(Latest)` from the previous top touch3.5 version.

**Location 2: Touch 3.5" flash button** - Update manifest path:
```html
<esp-web-install-button id="flash-button-touch35" manifest="../firmware/v936746t/manifest.json">
```

**C3 installer (`installer/c3/index.html`) - 2 locations total**

**Location 1: C3 version dropdown** - Add new version at TOP:
```html
<option value="../firmware/v936746c/manifest.json">v936746c (Latest - Short description)</option>
```
Remove `(Latest)` from the previous top C3 version.

**Location 2: C3 flash button** - Update manifest path:
```html
<esp-web-install-button id="flash-button-c3" manifest="../firmware/v936746c/manifest.json">
```

### 5. Compile Firmware (for the variants you are releasing)

**⚠️ MANDATORY: You MUST compile the firmware AND copy the binaries (step 6) before committing!**
**A release folder with only `manifest.json` but no `.bin` files is INCOMPLETE and broken.**

**Standard version (T-Display-S3):**
```powershell
C:\Users\Datenrettung\.platformio\penv\Scripts\platformio.exe run -e lilygo-t-display-s3
```

**Headless version (ESP32 Dev):**
```powershell
C:\Users\Datenrettung\.platformio\penv\Scripts\platformio.exe run -e esp32dev
```

**Touch 3.5" version (JC3248W535C):**
```powershell
C:\Users\Datenrettung\.platformio\penv\Scripts\platformio.exe run -e Touch3_5
```

**ESP32-C3-21-1 version (only when explicitly requested by user!):**
```powershell
C:\Users\Datenrettung\.platformio\penv\Scripts\platformio.exe run -e esp32-c3-21-1
```

### 6. Copy Binary Files

**⚠️ CRITICAL: Copy files WITHOUT any suffix! Just `bootloader.bin`, `partitions.bin`, `firmware.bin`**

**Standard version (lilygo-t-display-s3) → v936746/:**
```powershell
Copy-Item -Path ".pio\build\lilygo-t-display-s3\bootloader.bin" -Destination "installer\firmware\v936746\bootloader.bin"
Copy-Item -Path ".pio\build\lilygo-t-display-s3\partitions.bin" -Destination "installer\firmware\v936746\partitions.bin"
Copy-Item -Path ".pio\build\lilygo-t-display-s3\firmware.bin" -Destination "installer\firmware\v936746\firmware.bin"
```

**Headless version (esp32dev) → v936746h/:**
```powershell
Copy-Item -Path ".pio\build\esp32dev\bootloader.bin" -Destination "installer\firmware\v936746h\bootloader.bin"
Copy-Item -Path ".pio\build\esp32dev\partitions.bin" -Destination "installer\firmware\v936746h\partitions.bin"
Copy-Item -Path ".pio\build\esp32dev\firmware.bin" -Destination "installer\firmware\v936746h\firmware.bin"
```

**Touch 3.5" version (jc3248w535c) → v936746t/:**
```powershell
Copy-Item -Path ".pio\build\Touch3_5\bootloader.bin" -Destination "installer\firmware\v936746t\bootloader.bin"
Copy-Item -Path ".pio\build\Touch3_5\partitions.bin" -Destination "installer\firmware\v936746t\partitions.bin"
Copy-Item -Path ".pio\build\Touch3_5\firmware.bin" -Destination "installer\firmware\v936746t\firmware.bin"
```

**ESP32-C3-21-1 version (esp32-c3-21-1) → v936746c/:**
```powershell
Copy-Item -Path ".pio\build\esp32-c3-21-1\bootloader.bin" -Destination "installer\firmware\v936746c\bootloader.bin"
Copy-Item -Path ".pio\build\esp32-c3-21-1\partitions.bin" -Destination "installer\firmware\v936746c\partitions.bin"
Copy-Item -Path ".pio\build\esp32-c3-21-1\firmware.bin" -Destination "installer\firmware\v936746c\firmware.bin"
```

**Note:** The directory may have the `h`, `t`, or `c` suffix, but the filenames do NOT!

### 7. Generate Release Description

Use `git log` to get commits since last release:
```powershell
git log --oneline v936258..HEAD
```

Create a **SHORT and CONCISE** summary of all changes/commits since last firmware release:
- Group by type: Features, Bug Fixes, Visual Improvements, Technical
- 1-2 lines per change maximum
- Focus on user-visible improvements
- Include technical details only if relevant
- Write in **ENGLISH**

**Format:**
```markdown
## Changes Since v936258

### Features
- Advanced LED error diagnostic patterns for headless version
- Detection of deleted bitcoinswitch instances

### Bug Fixes  
- Fixed connection timeout handling
- Improved error recovery
```

### 8. Git Commit

```bash
git add platformio.ini installer/firmware/v936746/ installer/firmware/v936746h/ installer/index.html
git commit -m "Release v936746 & v936746h: <short description in English>"
```

**Touch 3.5" only example:**
```bash
git add platformio.ini installer/firmware/v936746t/ installer/touch3.5/index.html FIRMWARE.md
git commit -m "Release v936746t: <short description in English>"
```

**ESP32-C3-21-1 only example:**
```bash
git add platformio.ini installer/firmware/v936746c/ installer/c3/index.html FIRMWARE.md
git commit -m "Release v936746c: <short description in English>"
```

### 9. Inform User

Tell user:
- Which release variants were prepared
- Show brief changelog in English
- Provide English GitHub release description
- Next steps: Test → Tag → Push → GitHub Release

## Quick Checklist

**⚠️ Follow in this exact order:**

- [ ] **STEP 0:** Get Bitcoin block height (ALWAYS DO THIS FIRST!)
- [ ] Update platformio.ini with new version
- [ ] Create the required firmware directories (`vBLOCKHEIGHT`, `vBLOCKHEIGHTh`, `vBLOCKHEIGHTt` — **skip C3 unless user requests it**)
- [ ] Create the required manifest.json files for the selected variants
- [ ] Update the matching web installer pages:
  - `installer/index.html` for Standard (T-Display-S3)
  - `installer/headless/index.html` for Headless
  - `installer/touch3.5/index.html` for Touch 3.5"
  - `installer/c3/index.html` for C3 (only if C3 is being released)
- [ ] **Compile firmware for each variant** (pio run -e ...) — **DO NOT SKIP!**
- [ ] **Copy all 3 binary files** (bootloader.bin, partitions.bin, firmware.bin) into each firmware folder — **DO NOT SKIP!**
- [ ] Verify each firmware folder contains 4 files: `manifest.json` + 3 `.bin` files
- [ ] Generate release description from git log (in English)
- [ ] Git commit (DO NOT push yet)
- [ ] Inform user with English release notes

## Common Mistakes to Avoid

1. ❌ **DON'T** skip compiling the firmware — the folder MUST contain `bootloader.bin`, `partitions.bin`, `firmware.bin` in addition to `manifest.json`
2. ❌ **DON'T** forget to copy the `.bin` files after compiling (step 6) — creating the manifest alone is not enough
3. ❌ **DON'T** release the ESP32-C3-21-1 variant unless the user explicitly asks for it
4. ❌ **DON'T** add "-headless" suffix to binary filenames
5. ❌ **DON'T** forget the 'h' suffix in the headless directory name (v936746h)
6. ❌ **DON'T** forget the 't' suffix in the Touch 3.5" directory name (v936746t)
7. ❌ **DON'T** forget the 'c' suffix in the ESP32-C3-21-1 directory name (v936746c)
8. ❌ **DON'T** use same chipFamily for all variants (ESP32-S3 vs ESP32 vs ESP32-C3)
9. ❌ **DON'T** use same bootloader offset for headless and ESP32-S3/C3 variants (4096 vs 0)
10. ❌ **DON'T** update the wrong installer page — Headless has its own page at `installer/headless/index.html` (NOT inside `installer/index.html`)
11. ❌ **DON'T** look at HEADLESS_DEPLOYMENT.md (it's outdated/deleted)

## Binary File Locations

After `pio run`:
```
# Standard version (lilygo-t-display-s3):
.pio/build/lilygo-t-display-s3/
├── bootloader.bin
├── partitions.bin
└── firmware.bin

# Headless version (esp32dev):
.pio/build/esp32dev/
├── bootloader.bin
├── partitions.bin
└── firmware.bin

# Touch 3.5" version (jc3248w535c):
.pio/build/Touch3_5/
├── bootloader.bin
├── partitions.bin
└── firmware.bin

# ESP32-C3-21-1 version (esp32-c3-21-1):
.pio/build/esp32-c3-21-1/
├── bootloader.bin
├── partitions.bin
└── firmware.bin
```

## Final Release Structure

After completing all steps, your installer/firmware directory should look like:
```
installer/firmware/
├── v936746/                    # Standard version
│   ├── bootloader.bin          # WITHOUT -headless suffix!
│   ├── partitions.bin
│   ├── firmware.bin
│   └── manifest.json
└── v936746h/                   # Headless version (note 'h' suffix in directory)
    ├── bootloader.bin          # WITHOUT -headless suffix!
    ├── partitions.bin
    ├── firmware.bin
    └── manifest.json

# Touch 3.5" release example:
installer/firmware/
└── v936746t/                   # Touch 3.5" version (note 't' suffix in directory)
  ├── bootloader.bin
  ├── partitions.bin
  ├── firmware.bin
  └── manifest.json

# ESP32-C3-21-1 release example:
installer/firmware/
└── v936746c/                   # ESP32-C3-21-1 version (note 'c' suffix in directory)
  ├── bootloader.bin
  ├── partitions.bin
  ├── firmware.bin
  └── manifest.json
```

## Release History

### v980937 / v980937h / v980937t — 2026-12-20

```markdown
## 🎯 Release v980937 / v980937h / v980937t — 180° Servo Standstill Option

### ⚙️ 180° Servos (Standard + Headless + Touch 3.5")
- **New installer option "180° Servo standstill option":** a reset can cut off a servo control pulse midway; the servo reads the shorter pulse as a smaller angle and moves briefly.
  - **At standstill - hold position (default):** behaviour as before, the servo actively holds its position.
  - **At standstill - no power to the servo:** the control signal is switched off about 1.5 s after the servo has been sent to its start position. This greatly reduces unwanted movement on a reset, but the position is then held only by the friction of the gearbox.
- The option is shown when a 180° servo is selected. On the Touch 3.5" one setting applies to all 180° channels.
- Serial log: `180° Servo (Pin 12) at standstill: signal off`.
- 360° servos are unchanged.

### 🐛 Bug Fix (Headless)
- **Identity🫆Login with a servo now works:** the servo parameters were ignored in Identity mode, so the 180° / 360° servo never moved.
- ⚠️ After the update, a 180° servo configured in Identity mode moves to its start position at every boot. Check the configured angles first.

### 📝 Serial Log (Standard + Headless + Touch 3.5")
- The firmware version is printed as the first boot log lines.
- WiFi password, device token and threshold key are never logged.

### 🛠️ Technical Details
- Updated to Bitcoin block height 980937
- New config key `servoStandstill` (`hold` / `release`, read by name, absent = hold)
- ESP32-C3-21-1 not rebuilt — release on request only. Its installer page already shows the option, but it needs a newer C3 firmware to take effect.
```

### v979322 / v979322h / v979322t — 2026-12-08

```markdown
## 🎯 Release v979322 / v979322h / v979322t — Stable Reconnect & Reliable Touch

### 🌐 Connection fix (Standard + Headless + Touch 3.5")
- **No more endless connection-check loop:** if the WebSocket (or device channel) came up while an Internet/server check was still running in the background, the unused result kept the main loop re-entering the check on every pass. The serial log was flooded with `[INTERNET] Skipping check` and the device reacted sluggishly. Typically triggered by a WiFi failure at boot or a short connection drop. The result is now discarded.
- The misleading `Device config invalid (404)` notice no longer appears while the label fetch is simply still running.

### 👆 Touch fixes (Touch 3.5")
- **One action per tap:** holding or lifting the finger no longer triggers extra screen changes (the touch controller keeps sending gesture codes while and after a touch; these no longer count as new taps).
- **No lost taps:** short and quick taps are now always recognized, also right after a screen change.
- **Whole screen reacts in portrait:** the lower third of the display (portrait `v`/`vi`) was ignored for navigation — fixed.
- Much less serial log noise: one touch line per tap instead of dozens.

### 🛠️ Technical Details
- Updated to Bitcoin block height 979322
- AXS15231B driver latches every finger-down (also from the button task's polls) and reports it once; the main loop reads one consistent touch sample per pass
- Standard (T-Display-S3): a held finger no longer repeats the navigation every 500 ms — one action per touch, as on the Touch 3.5"
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v978896 / v978896h / v978896t — 2026-12-05

```markdown
## 🎯 Release v978896 / v978896h / v978896t — Bitcoin Switch Extension Supported Again

### 🔁 Two LNbits extensions (Standard + Headless + Touch 3.5")
- The ZapBox picks the extension from the **device string**: with `?token=` it uses the **ZapBox extension** (unchanged), without a token the original **Bitcoin Switch extension** (`/bitcoinswitch/api/v1/...`).
- **With Bitcoin Switch only paid relay triggers work:** QR code payments, multiple channels, variable price, phone tap on the NFC tag and threshold mode.
- **ZapBox extension only:** NFC Bolt Card payments, PIN pad, Identity🫆Login (LNURL-auth, Ring-Login, teach), Mini-PoS, device token, signed relay triggers and the persistent device channel.
- Bolt Card tapped with Bitcoin Switch: **"NFC not supported – use zapbox extension"** (Headless: serial log).
- Identity Login or Mini-PoS configured with Bitcoin Switch: one-time notice, then the device runs as a normal single-channel ZapBox.
- Old ZapBox device string without token (before extension v2.7.0): **"Token missing: update device string"**.

> ⚠️ **Security:** with the Bitcoin Switch extension, anyone who knows the device ID (it is in the public QR code) can trigger the relay without paying. Use it only where that does no harm. For selling goods or granting access, use the ZapBox extension.

### 🌐 Web Installer & docs
- Device string hint and troubleshooting for both extensions, with security note.
- README: new section **"Which LNbits Extension?"** with a feature comparison.

### 🛠️ Technical Details
- Updated to Bitcoin block height 978896
- ZapBox extension: **v2.7.1+** (unchanged); Bitcoin Switch extension: any current version
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v978190 / v978190t — 2026-11-30

```markdown
## 🎯 Release v978190 / v978190t — One Orange & Selectable Battery Gauge

> ⚠️ **Touch 3.5" with a battery:** the battery gauge is now off by default. Open the Web Installer, set **CH04** to **Off — GPIO 5 measures the battery 🔋** and write the config once.

### 🟠 Color themes (Standard + Touch 3.5")
- **One orange for every orange theme:** a stronger, slightly reddish orange (`#FF7700`), identical on both displays. Before, there were up to three different shades (BTC ORANGE `#FF9A00`, ORANGE `#FFA600` on Touch 3.5", `#FFB600` on T-Display-S3).
- Themes formerly named **BTC ORANGE** are now simply **ORANGE**. **BLACK & BTC ORANGE** was identical to **BLACK & ORANGE** and has been removed from the list.
- Existing configs keep working, no re-flash of settings needed.
- Touch 3.5" Mini-PoS: on orange backgrounds the locked **LAST PAY** amount uses the normal text color, so it stays readable.

### 🔋 Battery gauge (Touch 3.5")
- **CH04** now offers two "off" options: **Off (default)** and **Off — GPIO 5 measures the battery 🔋**. Without the battery option nothing is measured or displayed, so devices without a battery no longer show a charge level read from the open pin.
- Battery readings appear in the serial log every 30 s instead of every 10 s (sampling is unchanged).

### 🌐 Web Installer (Standard + Touch 3.5")
- Color themes are sorted alphabetically, **BLACK & WHITE (default)** first.
- Touch 3.5": the CH04 field is also shown in **Mini-PoS** mode; the battery note only appears when the battery option is selected.

### 🛠️ Technical Details
- Updated to Bitcoin block height 978190
- New config value `ch04Mode: "battery"` (firmware before v978190t treats it as "battery gauge off")
- Requires **zapbox_extension v2.7.1+** (unchanged)
- Headless not rebuilt (no functional changes, previous release: v977386h)
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v977386 / v977386h / v977386t / v977386c — 2026-11-24

```markdown
## 🎯 Release v977386 / v977386h / v977386t / v977386c — Legacy bitcoinswitch Fallback Removed

### 🧹 Cleanup (Standard + Headless + Touch 3.5" + ESP32-C3)
- **zapbox_extension only:** since the device token (extension v2.7.x) the legacy bitcoinswitch_extension can no longer be used. The firmware no longer probes `/bitcoinswitch/` when `/zapbox/` returns 404 or a connection error, and no longer stores a detected extension path. The label fetch asks `/zapbox/` only (one request instead of up to two on errors).
- Removed the unreachable "NFC not supported – use zapbox extension" screen and its serial warning.
- A 404 on the label fetch now logs `Device not found (404) on /zapbox/ - is zapbox_extension installed?`.

### 📚 Documentation & Web Installer
- README, operating instructions, white paper, installer pages and help graphics reference only the ZapBox extension; the "NFC Extension Mismatch" help section and bitcoinswitch links are gone.

### 🛠️ Technical Details
- Updated to Bitcoin block height 977386
- Requires **zapbox_extension v2.7.1+**
- ESP32-C3-21-1 rebuilt for this release (previous C3 release: v949844c)
```

### v977238 / v977238h / v977238t — 2026-11-23

```markdown
## 🎯 Release v977238 / v977238h / v977238t — Startup TLS Fixes, WiFi Diagnostics, Responsive Web Installer

### 🌐 Network (Standard + Headless + Touch 3.5")
- **More reliable startup on picky routers:** the device config fetch and the device channel no longer open a TLS connection right after the previous one. Some routers (e.g. FRITZ!Box 7510) drop a handshake that follows another one back-to-back; the startup now keeps the 1 s settle window between them.
- **Correct error at startup:** a network or server error during the config fetch is reported as such. "Device ID invalid or deleted" is only shown when the server really answers 404.
- **BTC ticker:** each mempool.space request (price, block height) is retried once on a network error, with the settle window in between. A failed request logs one line with duration, HTTP and TLS error.

### 📶 WiFi Diagnostics
- The WiFi status line in the serial log (every 30 s) now shows **SSID, IP address and the actual power-save state** reported by the radio: `RSSI -63 dBm, ch 6, SSID "MyWiFi", IP 192.168.1.50, PS off`. Makes it easy to check which network and address a device really uses.

### 🧹 Serial Log
- No more log flood while an error screen is shown: "Entering payment wait loop" is logged at most once per minute (one line), `[LOOP_DEBUG]` every 60 s instead of every 10 s.

### 🖥️ Web Installer (all pages)
- **No more "page unresponsive":** the serial console is capped at 2000 entries and scrolls once per frame instead of on every received chunk. Long log sessions no longer freeze the page.
- **Log export and config print** open as standalone pages, so they no longer hang together with a busy installer tab.

### 🛠️ Technical Details
- Updated to Bitcoin block height 977238
- Requires **zapbox_extension v2.7.0+** (unchanged)
- ESP32-C3-21-1 not rebuilt — release on request only (its installer page got the web installer fixes)
```

### v976483 / v976483h / v976483t — 2026-11-18

```markdown
## 🎯 Release v976483 / v976483h / v976483t — Device Token & Signed Relay Triggers

> ⚠️ **Breaking change (security).** Requires **zapbox_extension v2.7.0+**. The extension now rejects every device call without the device token, so the device string must be updated. Older firmware stops working with v2.7.0 until it is updated and gets the new device string.

### 🔐 Device token (Standard + Headless + Touch 3.5")
- **The device string now carries a secret token:** `wss://<host>/api/v1/ws/<id>?token=<token>`. Copy it from the ZapBox editor (**Copy device string**) and paste it into the Web Installer.
- The token is sent as the `X-Device-Token` header on every call to the extension (device channel, NFC payments, PIN entry, Mini-PoS, Ring-Login, LNURL-auth, teach mode). It is never sent in a URL and never logged.
- **"Token invalid" notice:** when the extension rejects the token (editor: **New token**, or a wrong string), the device stops retrying and shows *Token invalid: update device string* instead of looking like a network problem.

### 🛡️ Signed relay triggers on the core WebSocket
- The relay trigger that arrives over the LNbits core WebSocket (fallback while the device channel is down) must now carry a valid HMAC signature and a rising counter. Forged or replayed triggers are ignored, so third parties can no longer switch the relay through the unauthenticated core WebSocket route.
- Applies to devices with a token that talk to `zapbox_extension`. Devices without a token, on the legacy `bitcoinswitch` extension, or with a threshold key keep accepting plain triggers.
- The trigger counter is stored per device ID in flash and resynced from the server at boot.

### 🌐 Network
- **Single-connection mode** is only entered after the extension has confirmed the device channel (`device_channel_ready`). Before, a rejected channel could silence the core WebSocket as well.

### 🛠️ Technical Details
- Updated to Bitcoin block height 976483
- Requires **zapbox_extension v2.7.0+** and, for Ring-Login with PIN, **TagID v2.2.0+**
- ESP32-C3-21-1 not rebuilt — release on request only

### ⚠️ Older firmware (before v976483)
- Devices without token support can no longer be paid over the core WebSocket alone with **zapbox_extension v2.7.1+**. The payer's wallet shows "No active ZapBox connections." or "ZapBox device token is not valid", and no invoice is issued.
- Fix: flash v976483 (or newer), copy the **Device string** with the token from the ZapBox editor (**Copy device string**) and paste it into the Web Installer.
```

### v974282 / v974282h / v974282t — 2026-11-02

```markdown
## 🎯 Release v974282 / v974282h / v974282t — Instant Network Error Screens, No More Freezes

### 🌐 Network & Error Screens (Standard + Headless + Touch 3.5")
- **Connection loss is shown immediately:** when WiFi is up but neither the WebSocket nor the device channel is, **NO WEB SOCKET** appears after 1.5 s (a reconnect that completes at once stays invisible). The background checks then escalate it to **NO SERVER** / **NO INTERNET**. The screen stays until everything is back. Before, the error only appeared after the blocking checks had finished (up to ~30 s).
- **No more frozen screen on a flaky router:** the Internet check (up to 25 s), the server check (up to 8 s) and the Bitcoin refresh after a recovery (up to 26 s) blocked the main loop, so touch and the display did not react. They now run in the background; the WebSocket reconnect no longer blocks either.
- **No WebSocket handshakes while WiFi is down:** removes the `Host is unreachable` log spam once a second and keeps the TLS slot free for Bolt Card taps.
- Log: the device-channel message now reads "TLS handshake failed or extension too old" instead of blaming the extension only.

### 🖥️ Touch 3.5" only
- **Fixed mixed error/BTC-ticker screens:** the ticker, the keypad timers and the keypad touch painted over an active error screen (a background Bitcoin refresh could land on top of it). An error screen is now left alone until the connection is back.

### 🔩 Hardware & E-Layouts
- **New E-Layout `e974117-ExternalRelay`** (SVG + WebP): wiring diagram for an external power and standard relay with 1 channel; the `E-Layout-ZapBox-ExternalRelay` overview image is updated to it.
- **New enclosure `b974003-ExternalRelay`**: external standard relay box (1 CH) incl. cable glands (M12 box, lid, seal, label; 3MF + FreeCAD, preview images).
- `docs/hardware-assets.md`: new entries for e974117 and b974003.

### 🛠️ Technical Details
- Updated to Bitcoin block height 974282
- Requires **zapbox_extension v2.6.2+** (unchanged)
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v973831 / v973831h / v973831t — 2026-10-30

```markdown
## 🎯 Release v973831 / v973831h / v973831t — Servo: Always Home to Start at Boot

### ⚙️ 180° Servos (Standard + Headless + Touch 3.5")
- **The 180° servo now always moves to its Start position at every boot** (power-on and restart) and keeps holding it. Before, the pin was left untouched when the stored position already said "Start". An undriven servo is free-wheeling, so a servo turned by hand while the device was off (or swapped / remounted) stayed in the wrong position until the first payment.
- Applies to the 180° servo on all variants and to all six 180° channels of the Touch 3.5".
- Boot log: `180° Servo homing to start (<angle>°)`.
- Note: the servo moves at every power-up / restart, even if it is already in position.
- 360° servos are unchanged.

### 🔩 Hardware & E-Layouts
- **New E-Layout `e973091-ExternalRelay`** (SVG + WebP): wiring diagram for an external power relay with 1 channel.
- **New enclosure `b972640-ExternalRelay`**: external power relay box incl. cable glands (M12 box, lid, seal, lens; 3MF + FreeCAD).
- **New enclosure `b971104-Headless-Servo`**: headless servo mount for installation in the CardDealer (3MF + FreeCAD).
- **New enclosure `b972802-NodeShelf`**: a simple shelf for a lightning node (3MF + FreeCAD, preview images).
- **Updated `b971130-CardDealer`** (MONEY WARS): revised model, new MoneyWars-v2 STL parts.
- **Updated E-Layout `e959848-Simple`** (SVG + WebP); the T-Display-S3 installer wiring diagram and the e-layout viewer now use the updated layout.
- `docs/hardware-assets.md`: new entries for e970885 (Touch3.5-UNI), e973091, b971104, b972640, b972802; External Relay under *Miscellaneous*; operating instructions for *Simple* and *Headless Simple* linked.

### 📚 Docs & Web
- New **Card Dealer** gallery page in the lightbox (with overview card, demo video link and social preview tags); Granule Dispenser (grit) description extended.
- New Bolt Card handout (English): `assets/bolt-cards/bc-handout-en-972185.pdf`.
- Touch 3.5": the touch driver call is now unambiguous (`requestFrom` cast) — no functional change.

### 🛠️ Technical Details
- Updated to Bitcoin block height 973831
- Requires **zapbox_extension v2.6.2+** (unchanged)
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v971725 / v971725h / v971725t — 2026-10-16

```markdown
## 🎯 Release v971725 / v971725h / v971725t — Servo: No Output at Boot & Position Memory

### ⚙️ 180° Servos (Standard + Headless + Touch 3.5")
- **The 180° servo is no longer driven at boot:** the servo pin stays untouched until the first payment, so nothing twitches or moves at power-up or restart.
- **Last position is remembered** (stored in flash per servo/channel). At boot the servo is only homed to *Start* if it is not known to be there already, e.g. after a power loss in the middle of a cycle or after changing the Start angle.
- Applies to the 180° servo on all variants and to all six 180° channels of the Touch 3.5".
- Fixed: the 180° servo was not released on a servo re-init / config change.
- 360° servos are unchanged.

### 🔩 Hardware
- New enclosure `b971130-CardDealer` ("MONEY WARS" card game vending machine) added to `docs/hardware-assets.md`.

### 🛠️ Technical Details
- Updated to Bitcoin block height 971725
- Requires **zapbox_extension v2.6.2+** (unchanged)
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v970961t — 2026-10-11

```markdown
## 🎯 Release v970961t — Touch 3.5": Multi-Channel Fixes, NFC Reliability & "Display standard output"

### 🖥️ Touch 3.5" Version (v970961t)
- **Fixed the last channel missing when browsing products in multi-channel mode:** with gaps in the channel assignment (e.g. CH04 off, CH06 on) the browsing stopped one product too early, so GPIO 7 never appeared. Browsing now runs up to the highest configured channel.
- **Fixed "Pin 200 not found" on Bolt Card payments:** on the Touch 3.5 the legacy mapping "product 5–12 = I/O expander pins 200–207" wrongly sent GPIO 6 (product 5) as pin 200. The pin now comes from the channel list; expander pins stay reachable via the numeric keypad.
- **New option "Display standard output"** (Multi-channel, installer next to *Activation Options*): *No, hide GPIO14* skips CH01 when browsing products (also when returning from the BTC ticker and after the screen timeout). CH01 stays payable via LNbits and the numeric keypad. Not applied with *One for All*. Default: *Yes, show GPIO14*.
- **NFC / Bolt Card:** no false phone detection for 7-byte cards; the NTAG 424 check is retried and the RF field is reset after 2 failed reads (faster recovery).
- **BTC ticker:** full redraw when real data replaces "Loading…" — no remnant next to the Bitcoin logo anymore.

### 🌐 Web Installer
- New **Display standard output** select (Touch 3.5", right of *Activation Options*, Multi-channel only).
- Multi-channel mode text: "Multi channel — CH01 to CH06 & optional I/O expanders".
- **Mini-PoS section re-ordered:** info text, Wallet Invoice Key, Currency & Decimal separator, Activation Options, then the One-for-All note.
- *Protection circuit*: hint line "Protective circuit options." under the select (Touch 3.5", Standard and Headless installers).

### 🔩 Hardware & E-Layout
- **New E-Layout `e970885-Touch3.5-UNI`** (SVG + WebP): wiring diagram for the Touch 3.5" UNI build; added to the electrical layouts in `docs/hardware-assets.md`.

### 🛠️ Technical Details
- Updated to Bitcoin block height 970961
- New config key `displayStdOutput` (read by name, absent = show CH01)
- Standard and Headless are unaffected (installer hint text only) — not rebuilt
- Requires **zapbox_extension v2.6.2+** (unchanged)
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v970756t — 2026-10-10

```markdown
## 🎯 Release v970756t — Touch 3.5": GPIO 15 Boot Fix & New Start Screen (Patch)

### 🖥️ Touch 3.5" Version (v970756t)
- **Fixed GPIO 15 (CH02) switching on at every start:** a leftover pin definition from the T-Display-S3 (power-enable pin) drove GPIO 15 HIGH at the beginning of boot, so a relay on CH02 clicked for about a second at each power-up or restart. GPIO 15 is now left alone until its configured mode is applied.
- **Fixed a channel staying permanently on after a fresh flash:** outputs set to "off" were left floating; they are now held LOW. GPIO 14/15/16 are also pulled LOW at the very start of boot to shorten the unconfigured window.
- **New start screen in multi-channel mode** (BTC-Ticker "On - when selecting"): the "ZAPBOX / the machine / touch me.." text and the block height are replaced by the Zap⚡Box title with the touch icon, centred on the screen (landscape and portrait).
- **Multi-channel mode (BTC-Ticker "On - when selecting"): a product QR screen now times out back to the start screen** (same as the ticker) instead of jumping to the QR of the first channel (GPIO 14).

### 🛠️ Technical Details
- Updated to Bitcoin block height 970756
- Standard and Headless are unaffected (no changes) — not rebuilt
- Requires **zapbox_extension v2.6.2+** (unchanged)
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v970748 / v970748h / v970748t — 2026-10-10

```markdown
## 🎯 Release v970748 / v970748h / v970748t — Touch Phantom-Swipe Fix & WiFi Signal Log

### 🖥️ Touch 3.5" Version (v970748t)
- **Fixed endless screen flicker after the first touch:** the touch controller could report a phantom swipe with out-of-range coordinates. The device then flipped between QR and BTC ticker several times a second, hogged the CPU and flooded the USB serial port, so the web installer connection timed out. Out-of-range sensor frames are now discarded, gestures only count while a finger is really down, and an ignored swipe no longer causes a busy loop.
- Fixed a dead zone: a tap on exactly the screen centre line was ignored. Any tap now toggles QR / ticker (no left/right distinction anymore).
- Landscape BTC ticker: title line (Zap⚡Box + touch icon) centred, value rows and Bitcoin logo re-positioned.
- **E-Layout updated:** `E-Layout-ZapBox-Touch3.5-FOUR-e957556` (SVG + WebP) revised.

### 📶 WiFi (Standard + Headless + Touch 3.5")
- **WiFi signal strength (RSSI, channel) is logged every 30 seconds** in the serial log.
- Web installer pages: new *Troubleshoot → WiFi signal strength* section with a rating guide (excellent … unusable).

### 🛠️ Technical Details
- Updated to Bitcoin block height 970748
- Requires **zapbox_extension v2.6.2+** (unchanged)
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v969978 / v969978h / v969978t — 2026-10-05

```markdown
## 🎯 Release v969978 / v969978h / v969978t — Protection Circuit & WiFi Reconnect Rework

### 🛡️ Protection circuit for solenoids (Standard + Headless + Touch 3.5")
- **New installer option "Protection circuit"** (Off by default / On — maximum switching duration 2 seconds) on the Standard, Headless and Touch 3.5" installer pages. Solenoids such as those in compartment vending machines can overheat and burn out if powered for too long.
- When On, **every output set to "Relay" has a hard cap of 2 seconds**, whatever LNbits requests: GPIO relays, I/O expander channels (PCF8574 / PCF8575 / MCP23017), Threshold mode and One-For-All relay channels. Servos and ambient-light outputs are not affected.
- GPIO relays get an **independent failsafe timer** that forces the pin off even if the main loop stalls. The cap is logged as `[PROTECT] ... capped to 2000 ms`.
- Installer: the I/O-Expander section moved between Threshold Mode and Screensaver; the hint text only shows while the circuit is On; Read/Write Config and Print Config support the new setting.

### 📶 WiFi (Standard + Headless + Touch 3.5")
- **Reconnect rework:** only one connection attempt at a time, with a growing pause after failures. The old logic restarted WiFi every 5 s from two places and aborted attempts that were still in flight, which could keep a marginal link from ever coming up.
- **Better diagnostics:** every disconnect logs the reason name, the access point's BSSID and RSSI; after repeated failures an async scan logs whether the SSID is visible, on which channel/AP/signal, and the channel load.
- Regulatory domain set to Germany (channels 1-13, the AP's country IE wins) so APs on channels 12/13 are found; the previous country is logged once at boot.
- Boot log now shows the reset reason (brownout / watchdog / panic).

### 🛠️ Technical Details
- Updated to Bitcoin block height 969978
- Requires **zapbox_extension v2.6.2+** (unchanged)
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v969883 / v969883h / v969883t — 2026-10-04

```markdown
## 🎯 Release v969883 / v969883h / v969883t — Relay Failsafe, Bolt Card PIN Handling & Reliable NFC Startup

### 🔌 Relay Safety (I/O expanders: PCF8574 / PCF8575 / MCP23017)
- **Solenoid-safe switching:** the "off" write is now retried until the expander acknowledges it, and every activation arms an independent high-priority failsafe that forces the channel off at the configured time (+150 ms) even if the main loop stalls or an I²C write fails. Fixes a case where a relay could stay energised and burn out a magnet valve.
- The I²C bus mutex result is now honoured (previously a timeout let writes run unprotected against the PN532).
- A `RelayGuard: Failsafe off` log line shows when the failsafe had to step in.

### 💳 Bolt Card / NTAG 424 DNA
- **PIN-protected cards on devices without touch (Headless, non-touch boards):** the device now aborts immediately when the server asks for a PIN, instead of showing "PENDING NFC" for 3 minutes. Shows "PIN cards not supported on this device. Use a card without PIN limit." (LED blink on headless).
- **Ready only when NFC is really ready:** the startup screen now waits (max. 12 s) for the persistent NFC device channel, so an early tap no longer falls back to a fresh HTTPS connection that flaky routers drop. The first BTC ticker fetch is held back until the channel is up so both TLS handshakes don't compete.
- **Fixed ready LED staying dark** after a failed NFC payment (3× blink ended with the LED off).

### 🌐 Diagnostics & Network
- **Boot reset reason is now logged** (power-on, software, BROWNOUT, watchdog, panic) — a brownout/crash is immediately visible in the serial log.
- Every WiFi disconnect reason is logged, IP/RSSI/channel on connect, and a link snapshot (RSSI, channel, IP, gateway, DNS, heap) when the internet check fails.
- **No more wrong-extension probing on flaky networks:** a connection error/timeout during the label fetch only triggers the `bitcoinswitch` fallback while no extension path is saved yet; a 404 still always does.

### 🖥️ Touch 3.5" only
- BTC ticker screen: new "Zap-bolt-Box" title with bolt icon and a double-tap touch icon; layout/spacing tweaks.

### 🛠️ Technical Details
- Updated to Bitcoin block height 969883
- Requires **zapbox_extension v2.6.2+** (unchanged)
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v967164 / v967164h / v967164t — 2026-09-15

```markdown
## 🎯 Release v967164 / v967164h / v967164t — API Freeze Fix, zapbox-First Fallback & Ticker Ghosting

### 🐛 Bug Fixes (Standard + Headless + Touch 3.5")
- **Fixed touch/display/NFC freezing for up to ~18s**: the periodic switch-label re-fetch (every 15 min) ran synchronously in the main loop with no timeout guard on the fallback path. It no longer re-fetches on a timer once labels have loaded successfully once, and the retry-until-success path now runs as an async background task instead of blocking the main loop.
- **Fixed a fresh device trying the wrong extension first**: the default API path was the legacy `bitcoinswitch` extension, so a device without a saved path queried it before falling back to `zapbox_extension`. Flipped the default so `zapbox_extension` is tried first, with `bitcoinswitch` as fallback.

### 🖥️ Standard (T-Display-S3) only
- Fixed BTC-ticker text ghosting on first boot in single/ALWAYS ticker mode: the "Loading..." placeholder could survive under the freshly drawn value in the horizontal layout because the clear rect didn't cover the full text band. Now clears the full band and repaints the Bitcoin logo on every ticker update.

### 🔩 Hardware & E-Layout
- **New "Headless (S)imple" enclosure** (`b965887-Headless-S`): a minimal 3D-printable case for the headless variant, incl. lid, fixative and panel parts
- **New E-Layout `e965965-Headless-S`**: wiring diagram for the Headless (S)imple build
- `docs/hardware-assets.md` updated with the new housing/E-Layout entries

### 🛠️ Technical Details
- Updated to Bitcoin block height 967164
- Headless and Touch 3.5" rebuilt to carry the API freeze fix and zapbox-first fallback (no variant-specific firmware changes)
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v965053 / v965053h / v965053t — 2026-09-01

```markdown
## 🎯 Release v965053 / v965053h / v965053t — Persistent NFC Device Channel & Router Stability

### 🌐 Network Stability (Standard + Headless + Touch 3.5")
- **Persistent device WebSocket channel** for Bolt Card taps and PIN entry: payments no longer open a fresh TLS connection per tap. Fixes NFC failures on routers that intermittently drop NEW TLS connections while established connections keep working.
- **Single-connection mode:** on routers that cannot hold two persistent connections to the same host, the device now runs exactly one — the core WebSocket and the device channel take over from each other automatically depending on which is alive.
- Fixed TLS handshake timeouts silently defaulting to 120s (now bounded to 10s everywhere) — could hang the WebSocket and freeze touch input for up to two minutes.
- Exponential backoff (1/2/4/8 min) for BTC ticker fetch errors, reset on the first successful fetch — was retrying every 60s indefinitely.
- Fixed a priority bug where a stale Server-error screen could overwrite an active Internet-error screen.
- Requires **zapbox_extension v2.6.2+** for the persistent device channel and PIN-over-channel (older extensions still work via the existing HTTPS fallback — do not mix the 2.6.0/2.6.1 intermediates with this firmware).

### 🖥️ Touch 3.5" I/O Expander Support (v965053t)
- **New MCP23017 expander** (I2C 0x22): 16 additional relay channels CH400–CH415.
- **New PCF8575 expander:** 16 channels with selectable relay trigger level (active-LOW / active-HIGH).
- Detected I2C modules now listed in the ready banner.
- Fixed dropped payments for the numeric product QR after the screen returned to idle (BTC ticker) before settlement arrived.
- Fixed: LNbits' manual GPIO test-trigger feature now fires even when no product QR is currently shown (previously silently dropped).

### 🛠️ Technical Details
- Updated to Bitcoin block height 965053
- Headless rebuilt for the first time since v959791h — shares the network stability fixes
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v959791 / v959791h / v959791t — 2026-07-27

```markdown
## 🎯 Release v959791 / v959791h / v959791t — WebSocket Half-Open Reconnect Watchdog (Patch)

### 📦 Standard (v959791) + 💡 Headless (v959791h) + 🖥️ Touch 3.5" (v959791t)
- **Fixed silent payment outage after a brief router hiccup:** a short internet drop (e.g. a router NAT-table reset) could leave the WebSocket in a "half-open" state — the device kept reporting itself connected while the server had already dropped it, so the wallet got "No active ZapBox connections" and the device showed no error at all.
- The device now tracks time since the server's own WebSocket ping (normally every ~20s). If it goes quiet for 60s while the connection still looks alive, the device now assumes it's dead, disconnects, shows the existing WebSocket error screen, and auto-reconnects once the server is reachable again — falling back to the NO INTERNET screen if it isn't.
- Fixed a follow-up issue found during testing: right after a successful reconnect, the watchdog could immediately re-trigger using a stale ping timestamp from before the outage, causing a fast disconnect/reconnect loop and screen flicker. The ping timestamp is now cleared on every fresh connect.

### 🛠️ Technical Details
- Updated to Bitcoin block height 959791
- Headless rebuilt for the first time since v957859h — this fix is the only relevant change carried over (Touch 3.5-specific and display-only changes since then do not apply to headless)
- ESP32-C3-21-1 not rebuilt — release on request only
```

### v959049 / v959049t — 2026-07-21

```markdown
## 🎯 Release v959049 / v959049t — Screensaver LED Pulse & Touch 3.5 Mode-Select Fixes

### 📦 Standard Version (v959049) + 🖥️ Touch 3.5" Version (v959049t)
- **LED button pulses during screensaver**: instead of sitting at steady ON, the external LED button now slowly breathes while the device is ready to receive — a visual hint that pressing it wakes the device. Display builds only; headless and C3 keep their status blink codes.

### 🖥️ Touch 3.5" Version (v959049t) only
- Fixed: picking "Single" on the mode-selection screen no longer wrongly showed the numeric product keypad
- Fixed: a blank "Time until activation" / deep-sleep field now falls back to the documented default (5 min / 30 min) instead of clamping to 1 minute
- Fixed: single mode with BTC-ticker "always" can now be toggled back and forth between ticker and QR screen by touch (previously stuck)

### 🌐 Web Installer (all variants)
- Fixed broken "More e-layouts" link across Standard, Headless, Touch 3.5" and C3 installer pages — now points to `docs/hardware-assets.md#electrical-layouts`
- Standard installer: GPIO 10 permanently greyed out with an explanatory note (physically not connected on T-Display-S3), GPIO 4 battery ADC documented as not implemented, a few pin labels clarified to show their GPIO number directly

### 🛠️ Technical Details
- Updated to Bitcoin block height 959049
- Headless and ESP32-C3-21-1 not rebuilt — no relevant changes since v958177
```

---

### v958177 / v958177t — 2026-07-15

```markdown
## 🎯 Release v958177 / v958177t — Touch 3.5 Channel Re-map & Clearer Status Screens

### 🖥️ Touch 3.5" Version (v958177t)
- **Channel re-map:** CH01–CH06 now map to GPIO 14/15/16/5/6/7 — the primary channel (CH01) is **GPIO 14**. Each physical function stayed on its GPIO, only the CHxx label moved: the battery gauge is still on GPIO 5 (now CH04) and the vending sensors are still on GPIO 7 / GPIO 5 (now CH06 / CH04).
- ⚠️ **Breaking change:** update the pin number in your LNbits switch entries to match the new channel (e.g. the primary relay is now **pin 14**, not pin 6). The wiring itself does not change.
- **Third vending sensor:** all three ADC1-capable pins (GPIO 5/6/7 = CH04/CH05/CH06) can now be configured as sensors (stop / blockage / level) — previously only two.
- **Mini-PoS decoupled from the server:** the device now tells the extension which relay pin to fire, so `zapbox_extension` no longer hard-codes a GPIO. Requires **zapbox_extension v2.5.4+**.
- **Clearer single-channel status screens:** the old "READY 4 ZAP ACTION" demo QR is replaced by **LNBITS NOT CONFIGURED** (primary pin has no LNbits switch entry) and **LNBITS LABELS NOT LOADED** (offline / config not fetched yet).
- Fixed: portrait Identity teach screen — "Learning Identities" now sits in the label box below the QR instead of being squeezed top-left under it.

### 📦 Standard Version (v958177 — T-Display-S3)
- **Clearer single-channel status screens:** **LNBITS NOT CONFIGURED** / **LNBITS LABELS NOT LOADED** instead of the old demo-QR fallback.

### 🛠️ Technical Details
- Updated to Bitcoin block height 958177
- Documentation restructured into an overview README plus per-variant pages under `docs/`
- E-Layout diagrams updated for the new Touch 3.5 pin map
- Requires **zapbox_extension v2.5.4+** for the Mini-PoS / relay-pin decoupling
```

### v957859 / v957859h / v957859t — 2026-07-13

```markdown
## 🎯 Release v957859 / v957859h / v957859t — Battery Gauge, Vending Sensors & NFC Reliability Fix

### 🖥️ Touch 3.5" Version (v957859t)
- **Battery charge gauge** (0-100%) for devices with a LiPo battery — shown in the Mini-PoS entry screen, both portrait (top-right) and landscape (top-right of the left panel)
- Reads GPIO 5's on-board voltage divider, calibrated against two full discharge runs (1000 mAh and 3000 mAh cells) across the whole usable range
- **Vending sensors** on CH02 (GPIO 7) and CH03 (GPIO 5): Stop the advance / Monitor product blockage / Level monitoring — same behaviour as the T-Display-S3 light barrier, including the PRODUCT BLOCKED and SUPPLY BIN IS EMPTY screens
- Sensor modes that never worked on this board (they required hardware Touch 3.5 doesn't have) removed from the remaining channels
- ⚠️ **Breaking change:** the primary channel (CH01) moved from GPIO 5 to GPIO 6, freeing GPIO 5 for the battery gauge. Existing devices must re-wire CH01 to GPIO 6 and update the pin in their LNbits switch entry — a firmware-only update leaves the device silent (payments arrive, nothing switches)
- Channels renumbered: CH01=6, CH02=7, CH03=5, CH04=14, CH05=15, CH06=16
- Fixed: Identity🫆Login pin followed the old GPIO 5 default instead of the board's actual CH01 pin
- Fixed: long NFC-Auth error messages now word-wrap instead of overflowing the screen edges
- **E-Layout diagrams updated** for the new CH01=GPIO6 pin map: `E-Layout-ZapBox-Touch3.5-e950939` (prototype), `E-Layout-ZapBox-Touch3.5-FOUR-e957556`, `E-Layout-ZapBox-Touch3.5-ONE-e957575`
- **New enclosure/3D-print files**: `b956540-Touch3.5-FOUR` and `b957183-Touch3.5-ONE`, including a battery holder for the LiPo connector

### 📦 Standard (v957859) + 💡 Headless (v957859h) + 🖥️ Touch 3.5" (v957859t)
- Fixed intermittent "i2cRead Error -1" NTAG 424 DNA reads: NDEF writes from the main loop could interleave a PN532 transaction mid-frame on the shared I²C bus — now serialized with the existing bus mutex
- Fixed: a failed RF-field command on the PN532 was silently ignored instead of being treated as an error

### 🛠️ Technical Details
- Updated to Bitcoin block height 957859
```

### v956101h — 2026-06-30

```markdown
## 🎯 Release v956101h — Identity🫆Login for Headless ZapBox (NTAG 424 DNA)

### 🔌 Headless Version (v956101h — ESP32 Dev)
- **Identity🫆Login mode** (NTAG 424 DNA only) for headless ZapBox — no display, no touch, no buttons
- **LNURL-auth not available** (no screen for QR code) — NFC tap only
- **GPIO output selector**: Relay / 180° Servo / 360° Servo on GPIO 12
- **Teach mode via installer PIN** (one-shot, same as T-Display-S3): 6-digit PIN in installer → automatic teach boot → PIN erased from flash
- **LED teach status**: double-pulse (150ms/100ms/150ms/1.5s) = teach active; 6× rapid flash = enrolled; 3× fast blink = NFC rejected
- **NT3H2111 FD pin fix**: floating GPIO 34 no longer blocks PN532 when no NT3H is installed (FD polling gated on NT3H I2C probe result)
- **Pay+Password**: attach LNbits QR code physically; independent of identity trigger (separate endpoints)
- Web installer: Identity🫆Login section, servo parameter panels, teach mode PIN with LED legend
```

### v956086 — 2026-06-30

```markdown
## 🎯 Release v956086 — Identity Login for T-Display-S3 (LNURL-auth & NFC Tag)

### 🖥️ T-Display-S3 Version (v956086)
- **Identity🫆Login mode** (LNURL-auth + NT3H2111 NFC Tag) for LilyGo T-Display-S3
- **NT3H2111 NFC Tag**: stores `lightning:lnurl1…` URI so smartphones can tap-to-open a Lightning wallet directly
- **QR alphanumeric mode**: uppercase `LIGHTNING:LNURL1…` enables denser QR (v8 ECC_LOW ~511 chars vs 193 binary) for T-Display-S3 fixed-v8 renderer
- **Auto-refresh k1 every 90 s** (server TTL = 120 s, 30 s safety margin) — minimises NT3H write frequency while preventing "expired k1" errors
- **Teach mode auto-refresh**: k1 also refreshes every 90 s during teach mode (NFC enrolment session)
- **Teach mode timeout**: 180 s (reduced from 300 s)
- **Teach PIN erased on first boot**: PIN written via installer is deleted from flash immediately after teach mode starts (one-shot)
- **Web installer**: renamed mode to "Identity🫆Login — LNURL-auth & NFC Tag"; Identity section paragraphs hidden when Identity mode selected
- Fixed: vending / channel4 installer sections hidden in Identity mode
```

### v955832t — 2026-06-28

```markdown
## 🎯 Release v955832t — NTAG 424 DNA Identity Login

### 🖥️ Touch 3.5" Version (v955832t)
- **NTAG 424 DNA NFC tap** for Identity Login: Bolt Card, Bolt Ring and any NTAG 424 DNA card can now trigger a relay without payment
- **PIN pad after NFC tap**: optional 4-digit PIN entry after tap (configurable, recommended)
- **NFC card enrolment in teach mode**: tap an unknown card during teach mode to enrol it; green/red toast confirms success or failure
- **SUN tap detection** before LNURL-auth payment path — handles both `lnurlw://` and `https://` TagID URLs
- **"NFC tag unknown"** message when a card is not in the allow list (was silent before)
- **Wrong PIN overlay**: centred multi-line error with white background shown for 5 s, PIN pad closes, fresh tap required
- Fixed: IDENTITY/IDENTITY mode screen label (was "AUTHY")
- Fixed: portrait label box no longer overlaps the CANCEL button in Mini-PoS QR view
- Fixed: web installer identity section always visible (removed unnecessary ENABLE/DISABLE toggle)
- Fixed: `miniPosInvoiceKey` loaded correctly when Mini-PoS is not the startup mode
- Installer: renamed "NTAG424" → "NFC Tag"; added NTAG 424 DNA PIN option
```

### v955197 / v955197h / v955197t — 2026-06-24

```markdown
## 🎯 Release v955197 / v955197h / v955197t — LNURL-Auth Identity Login

### ✨ Features
- **LNURL-Auth identity login** (LNURL-04): the ZapBox can now display a login QR that authenticates users via their Lightning wallet — no payment required
- **Dual-page mode** (Touch 3.5): swappable tabs between Identity login and classic Payment QR on the same screen
- **IDENTITY TRIGGER start screen** with "touch to start" hint; QR appears on touch
- **Teach mode**: 6-tap gesture on the screen opens a 6-digit PIN pad to protect the identity trigger
- Dedicated CANCEL button on teach screen; configurable QR label via web installer
- Red "IDENTITY LOGIN DISABLED" hint when server returns 403

### 🖥️ Touch 3.5" Version (v955197t)
- Numeric Product Selection panel for multi-channel mode
- Live block height on the product selection screen
- Per-channel servo parameters for multi-channel mode (configurable in web installer)
- Higher-quality Bitcoin logo in BTC ticker; 6-row landscape layout
- Reject WebSocket payments addressed to the wrong PIN
- Sleep wake sources corrected (touch cannot wake device; LED button added)
- Corner button tap targets fixed for the physical-button edge strip
- Portrait/landscape layout fix for error box and ACTION TIME

### 📦 Standard (v955197) + 💡 Headless (v955197h)
- Installer config-mode fix: config-mode detection lost to mixed CDC chunks — fixed for T-Display-S3 and headless
- Config wipe on interrupted write prevented
- I/O-Expander shown in Print Config (T-Display-S3 installer)

### 🛠️ Technical Details
- Updated to Bitcoin block height 955197
- Merged branch `feature/lnurlauth`
```

---

## GitHub Release Template

Use this template for GitHub releases:
```markdown
## 🎯 Release [Version(s)] - [Title]

### ✨ Features
- Feature description

### 💡 Headless Version (vXXXXXXh) - [Special features]
- Headless-specific improvements

### 📦 Standard Version (vXXXXXX)
- Standard-specific improvements

### 🖥️ Touch 3.5" Version (vXXXXXXt)
- Touch-specific improvements

### ⚡ ESP32-C3-21-1 Version (vXXXXXXc)
- C3-specific improvements

### 🛠️ Technical Details
- Updated to Bitcoin block height XXXXXX
- Technical improvements
```

