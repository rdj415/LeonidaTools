<div align="center">

<img src="docs/solar-chrome-banner.png" alt="Leonida Tools — Solar Chrome" width="760" />

# Leonida Tools

**GTA VI Story-Mode Trainer · Solar Chrome Edition**

[![Version](https://img.shields.io/badge/version-0.9.1--leonida.7-ff8c24?style=for-the-badge)](src/version.h)
[![Build](https://img.shields.io/badge/target-Xbox%20Series%201.0.2.1-1f2937?style=for-the-badge)](#compatibility)
[![Hook](https://img.shields.io/badge/SDK-ViceHook%200.3.2-2563eb?style=for-the-badge)](sdk/vicehook)
[![License](https://img.shields.io/badge/license-MIT-10b981?style=for-the-badge)](LICENSE)

*Offline story-mode trainer for **GTA VI** (Xbox Series build `1.0.2.1`, timestamp `1794606036`) running via **ViceHook** across **Larp (CNF)**, **darner**, **VIctory**, **foxhound**, and **Ocean Drive**.*

</div>

---

## In-game screenshots

**Aircraft preview in Solar Chrome**

![Aircraft list with a jet preview while flying over Leonida](docs/screenshots/solar-chrome-aircraft.jpg)

**Supercar preview in Solar Chrome**

![Supercar list with a Thrax preview at night](docs/screenshots/solar-chrome-supercars.jpg)

---

## Highlights

- **Solar Chrome UI Theme (`solar_chrome.ini`)** — custom brushed metallic/amber banner, layered header logo, glassmorphic menu chrome (`0..64` px border/glow clamping), and **Midnight Gold** fallback.
- **Model & Item Preview Cards** — 440+ local vehicle, weapon, ped, and wardrobe thumbnail renders in `data/previews/`.
- **Locations & Navigation** — 1,414 named Leonida landmarks, coordinate bookmarks, waypoint teleport, and *Undo Last Teleport*.
- **Garage & Vehicles** — 329+ vehicles across 16 categories with clear-footprint placement, speedometers, tuning, paint, and repair.
- **Character & Vitals** — god mode, noclip, First Person (`1.0.2.1`), wanted controls, story-mode Cash & BuckMe inventory tools (`1.0.2.1`), vitals, plus **Body & Physique `[EXP]`** (skeleton bone scaling via `crExpressions` and attribute rank `29`).
- **Arsenal, Wardrobe & Style** — 289 weapon entries, loadouts, infinite/explosive/incendiary ammo, full Jason & Lucia wardrobe catalog, and outfit presets.
- **Director & World** — detached freecam, Ghost Observer, Clean Recording Mode (OBS hide-from-capture), ESP/Radar/Minimap blips, 1,424 scenario animations, bodyguard squads, NPC Inspector, time & weather, traffic/ped freeze, and riots.
- **Single-Instance Guard** — shared-memory election ensures only one trainer instance runs even if `ViceHook` loads a module twice.

---

## Compatibility

Leonida Tools is **loader-universal** across all **ViceHook 0.3.2+** emulators/layers:

| Layer / Emulator | Default Menu Key | Default First Person | Reserved Emulator Keys |
|---|---|---|---|
| **Larp (CNF / larp-amd / GIMZZY)** | **`F5`** | **`F12`** | `F2` (GIMZZY), `F6`, `F7`, `F9`, `F10` |
| **darner** | **`F6`** | **`F5`** | `F1`–`F3`, `F7`, `F8` |
| **VIctory / foxhound / Ocean Drive** | **`F7`** | **`F5`** | `F1` (Ocean Drive settings) |

- **Gamepad:** `RB + D-pad Left` (`R1 + Left` on PlayStation pads). PlayStation controllers work natively under Larp and via DS4Windows / Steam Input on other layers.
- **Build-specific features:** Direct memory features (`wallet`, `firstperson`, `carry`, `vehmods`, fast TLS `spawn`) verify game build `1794606036` (`1.0.2.1`) before activating and safely disable themselves on other builds without crashing.

---

## Menu Structure

1. **Locations & Fast Travel**
2. **Waypoints & Bookmarks**
3. **Garage & Vehicle Spawner**
4. **Vehicle Tuning & Options**
5. **Character & Vitals** *(includes `Body & Physique [EXP]`, Cash/BuckMe, First Person, Noclip)*
6. **Arsenal & Weapons**
7. **Wardrobe & Style**
8. **World & Environment**
9. **Time & Weather**
10. **Camera & Freecam**
11. **Visuals & Radar**
12. **Squad & Bodyguards**
13. **Peds & Morphing**
14. **NPC Director**
15. **Scenarios & Animations**
16. **Mission Control**
17. **Installed Mods**
18. **Interface & Settings**

---

## Install

### Larp (CNF / larp-amd / GIMZZY)

1. Close the game if it is running.
2. Open your `larp` folder (containing `series-x.cmd` or `play.cmd`, `options.ini`, and `bin\`).
3. Ensure `bin\xinput1_4.dll` and `mods\ViceHook.dll` (`0.3.2`) are present, then copy:
   - `build\LeonidaTools.asi` -> `larp\mods\LeonidaTools.asi`
   - `data\*` -> `larp\mods\LeonidaTools\`
4. Start the game with `series-x.cmd` and press **`F5`** (or **`RB + D-pad Left`**).

### VIctory / darner / foxhound / Ocean Drive

1. Open your emulator's `mods` folder:
   - VIctory / foxhound / Ocean Drive: `%LOCALAPPDATA%\victory\mods`
   - darner: `%LOCALAPPDATA%\darner\mods`
2. Copy `ViceHook.dll`, `LeonidaTools.asi`, and the `data\` folder as `LeonidaTools\` into `mods\`.
3. Launch the game and press **`F7`** (**`F6`** under darner).

Keep only **one** trainer `.asi` in `mods\`. If you encounter issues, inspect `mods\ViceHook.log` and `mods\ViceHookLoader.log`.

---

## Controls

| Action | Keyboard | Controller |
|---|---|---|
| Open / Close Menu | `F5` (Larp) · `F6` (darner) · `F7` (VIctory) | `RB + D-pad Left` |
| Navigate | `Up` / `Down` (`Num 8` / `2`) | `D-pad Up / Down` |
| Adjust Value / Page | `Left` / `Right` (`Num 4` / `6`) | `D-pad Left / Right` |
| Select | `Enter` (`Num 5`) | `A` / `Cross` |
| Back | `Backspace` (`Num 0`) | `B` / `Circle` |
| Ghost Observer | `F4` (Larp) · `F9` (others) | — |
| Noclip | `F11` | `WASD` / `Left Stick + Triggers` |
| Freecam | Menu / Camera | `WASD` + Mouse / Sticks, `Z` / `X` zoom |
| Clean Recording Mode | `F8` (`F10` darner) | — |

---

## Building from Source

1. Install **Visual Studio 2022+** (or **Build Tools**) with **Desktop development with C++** (`x64`).
2. Run [`build.bat`](build.bat) from the repository root:
   - Compiles `src\*.cpp` (`/std:c++17 /O2 /EHsc /MT /LD`) against [`sdk\vicehook`](sdk/vicehook).
   - Outputs `build\LeonidaTools.asi`.
3. Optionally run [`release.bat`](release.bat) (with `build\ViceHook.dll` and `build\xinput1_4.dll` placed in `build\`) to stage packages under `dist\`.

Architecture and module documentation live in [docs/DEVELOPING.md](docs/DEVELOPING.md), [docs/FEATURES.md](docs/FEATURES.md), and [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md).

---

## Credits & License

- **Upstream Base:** Built on an MIT-licensed ViceHook GTA VI trainer base ([`LICENSE`](LICENSE)).
- **Script Hook:** [ViceHook](https://github.com/0x000NULL/vicehook) (MIT), SDK headers bundled in [`sdk/vicehook`](sdk/vicehook).
- **NativeDB & Names:** ScriptHook VI GTA VI NativeDB (CC BY 4.0), ViceViewerVI / OpenVI-CE model lists (MIT), and [GTA VI Landmarks Data](https://map.gtadb.org) (CC BY 4.0).
- **Research References:** `KillianG/gta6-mod-sdk`, `letilav0/VISE`, `ChuangHoward902/first-person-native`, `ragetools/openrage`, `oakboat/gta6master` (MIT). See [`release/THIRD-PARTY.txt`](release/THIRD-PARTY.txt) for full third-party notices.

> Story mode / offline only. Not affiliated with Rockstar Games or Take-Two Interactive. No game files are included in this repository.
