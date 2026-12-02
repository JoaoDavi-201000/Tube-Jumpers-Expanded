<div align="center">

<img src="artwork/logo.png" alt="Tube Jumpers: Expanded — two characters jumping above a red boat on the ocean" width="240" />

# Tube Jumpers: Expanded

### ONE BUTTON · FOUR PLAYERS · ENDLESS WAVES

[![Animated project introduction](https://readme-typing-svg.demolab.com/?font=Pixelify+Sans&weight=600&size=25&duration=3000&pause=1000&color=27C4D3&center=true&vCenter=true&width=740&height=65&lines=Jump.+Balance.+Survive.%3BThree+game+modes.+31+achievements.%3BOne+game.+Four+platforms.)](https://github.com/DenverCoder1/readme-typing-svg)

**Expanded edition developed by 𝕵𝕵(𝕵𝖔𝖆̃𝖔)**

[![Download releases](https://img.shields.io/badge/DOWNLOAD-RELEASES-0868D7?style=for-the-badge&logo=github&logoColor=white)](../../releases)
[![Installation guide](https://img.shields.io/badge/HOW_TO-PLAY-20AAB8?style=for-the-badge)](#installation)
[![Build guide](https://img.shields.io/badge/BUILD-FROM_SOURCE-25384B?style=for-the-badge)](#building-from-source)

![Version](https://img.shields.io/badge/version-1.0.0-0868D7?style=flat-square)
![Players](https://img.shields.io/badge/local_players-1--4-28A745?style=flat-square)
![Game modes](https://img.shields.io/badge/game_modes-3-F29D20?style=flat-square)
![Achievements](https://img.shields.io/badge/achievements-31-E53935?style=flat-square)
![Game type](https://img.shields.io/badge/multiplayer-local-25384B?style=flat-square)

![Windows](https://img.shields.io/badge/Windows-x64-0078D4?style=flat-square)
![Linux](https://img.shields.io/badge/Linux-x64-FCC624?style=flat-square&logo=linux&logoColor=black)
![Android](https://img.shields.io/badge/Android-8.0%2B-3DDC84?style=flat-square&logo=android&logoColor=white)
![Nintendo Switch](https://img.shields.io/badge/Nintendo_Switch-homebrew-E60012?style=flat-square&logo=nintendoswitch&logoColor=white)

*An expanded reconstruction of the original Tube Jumpers — a physics-driven local party game where one button is all you need, but staying aboard is another story.*

[About](#about) · [Game modes](#game-modes) · [Features](#features) · [Downloads](#downloads) · [Installation](#installation) · [Controls](#controls) · [Source code](#architecture) · [Credits](#credits-and-licensing)

</div>

---

## About

**Tube Jumpers: Expanded** is an independent, expanded reconstruction of the original *Tube Jumpers* by New Eich Games. Its objective is simple: stay on the floating boats as waves and hazards make the ocean increasingly unpredictable.

The original game's recognizable pixel-art characters, colorful shorts, red floating platforms and one-button physics-based gameplay form the foundation of this edition. Expanded builds on that foundation with additional local modes, computer-controlled opponents, achievements, player customization and platform-specific controls.

The project began with a web-native reconstruction of the original Unity/WebGL game in HTML, CSS and JavaScript, followed by a native C++ implementation for Nintendo Switch homebrew. The same game design is now distributed for Windows, Linux, Android and Nintendo Switch, with browser-playable HTML editions also available in the source packages.

No account, game server, matchmaking service or internet connection is required to play. This release is focused on local play.

## Game modes

| Mode | How it works |
| --- | --- |
| **Classic** | The original competitive survival experience. Two floating boats, rising difficulty and chaotic physics. Stay aboard and outlast the other participants. Solo play challenges you to survive as long as possible. |
| **One Boat** | All participants share a single floating boat, bringing the competition into a smaller space. Balance, timing and collisions become especially important. |
| **Fast** | A faster cooperative survival challenge with two boats. Eliminated players can respawn after 30 seconds while the round is still active. The round ends when nobody remains alive. |

Every mode uses the same recognizable one-button action mechanic. Timing, momentum, collisions and environmental changes determine the outcome rather than a conventional movement controller.

## Features

- One to four local participants, with configurable human and AI players.
- Three complete game modes with solo, competitive and cooperative survival experiences.
- Physics-driven jumping, moving boats, waves, collisions and environmental hazards.
- Progressive difficulty, including sharks, flying hazards and falling objects.
- Player names, customizable clothing and skin colors, and configurable AI difficulty.
- **31 in-game achievements**, with local progress tracking.
- English, Brazilian Portuguese and Spanish localization.
- Independent master, music and sound-effect volume settings.
- Persistent local preferences and achievement data, stored by each platform.
- Configurable touch-button layout on Mobile and configurable controller actions on Nintendo Switch.
- Standalone HTML editions and native application distributions; required game resources are local.

## Version 1.0.0

The 1.0.0 distribution brings together the desktop, mobile and native console implementations under a consistent public name and icon.

| Platform | Implementation | Distribution |
| --- | --- | --- |
| Windows | HTML/CSS/JavaScript + Electron | Portable x64 application (`.exe`) |
| Linux | HTML/CSS/JavaScript + Electron | Portable x86-64 application |
| Android | HTML/CSS/JavaScript + Android WebView | Signed APK, landscape orientation |
| Nintendo Switch | Native C++ / SDL2 | Homebrew executable (`.nro`) |
| Web | HTML5 Canvas + Planck.js | Self-contained `index.html` editions |

The official display name is **Tube Jumpers: Expanded**. Where a platform cannot accept a colon in a display name, the fallback is **Tube Jumpers Expanded**. Technical filenames may omit spaces and punctuation.

---

## Downloads

<div align="center">

[![Download Tube Jumpers Expanded](https://img.shields.io/badge/GET_THE_GAME-GitHub_Releases-0868D7?style=for-the-badge&logo=github&logoColor=white)](../../releases)

</div>

Open the published [version 1.0.0 release](https://github.com/JoaoDavi-201000/Tube-Jumpers-Expanded/releases/tag/1.0.0) and select the appropriate package from its **Assets** section. Extract the ZIP before running or installing the application.

| Release package | Contents |
| --- | --- |
| `TubeJumpers_Expanded_1.0.0_Windows.zip` | Windows x64 portable executable and required runtime files |
| `TubeJumpers_Expanded_1.0.0_Linux.zip` | Linux x86-64 portable executable and runtime |
| `TubeJumpers_Expanded_1.0.0_Android.zip` | Android APK |
| `TubeJumpers_Expanded_1.0.0_Switch.zip` | Nintendo Switch NRO and notices |
| `TubeJumpers_Expanded_1.0.0_PC_Source.zip` | Desktop and web source code |
| `TubeJumpers_Expanded_1.0.0_Mobile_Source.zip` | Mobile web and Android source code |
| `TubeJumpers_Expanded_1.0.0_Switch_Source.zip` | Native C++ source and Switch build configuration |

The SHA-256 manifest is available directly in the repository: [`SHA256SUMS.txt`](SHA256SUMS.txt).

### Repository source and documentation

The combined GitHub source and complete documentation are published directly in the `main` branch, rather than duplicated as release attachments.

| Original archive | Published location |
| --- | --- |
| `TubeJumpers_Expanded_1.0.0_GitHub_Source.zip` | Repository root: [`pc/`](pc/), [`mobile/`](mobile/), [`switch/`](switch/), [`artwork/`](artwork/) and [`LICENSES/`](LICENSES/) |
| `TubeJumpers_Expanded_1.0.0_Documentacao.zip` | [`doc/`](doc/) — build guides, release report and recorded test evidence |

Both archive contents are incorporated into the repository. Their omission from the Release Assets is intentional. Use the repository's **Code → Download ZIP** option or clone the `main` branch to obtain the current combined source and documentation. The repository archive may include subsequent documentation updates and is not byte-identical to the original archived packages.

The separate source archives are intended for developers and preservation. Normal players only need the application package for their platform.

## Installation

### Windows

1. Download the Windows package from [Releases](../../releases).
2. Extract the entire archive to a folder of your choice.
3. Open `TubeJumpers.exe` inside the `TubeJumpers_Windows` directory.

This release is **portable**, not a Setup installer. Keep the executable, DLLs, `resources/` and other runtime files together. Node.js is not required to play. The executable is not Authenticode-signed; Windows may display an unrecognized-publisher warning. Obtain the archive from the intended release and verify its hash before running it.

### Linux

Download and extract the Linux package on an x86-64 Linux system with a graphical desktop session. Open a terminal in the extracted `TubeJumpers_Linux` directory and run:

```bash
chmod +x TubeJumpers
./TubeJumpers
```

Keep the accompanying runtime and library directories intact. The recorded build was tested on Ubuntu 26.04 through WSLg; compatibility with other Linux distributions is not guaranteed.

### Android

1. Download and extract the Android package.
2. Transfer `TubeJumpers.apk` to your Android device.
3. Open the APK using the system package installer. If prompted, authorize installation from the specific trusted source you are using.
4. Launch **Tube Jumpers: Expanded** from your app launcher.

The application requires **Android 8.0 (API 26) or later** and a compatible Android System WebView. It is categorized as a game and uses landscape orientation. Touch controls can be repositioned and resized in the Mobile edition.

The APK uses a deliberately shared community signing key. Because anyone with that key can sign a compatible update, it does not establish exclusive publisher identity. Download only from sources you trust and verify release hashes. Builds signed with a different key generally cannot update the existing installation in place; preserve your game data before uninstalling or changing signatures.

### Nintendo Switch

A Nintendo Switch with an existing compatible homebrew environment and an SD card is required.

1. Download and extract the Switch package.
2. Copy `TubeJumpers.nro` into the `switch` directory on your SD card.
3. Open the Homebrew Menu and launch the game.

```text
SD card root (sdmc:/)
└── switch/
    └── TubeJumpers.nro
```

The game is a native homebrew NRO, not an NSP installation package. Preserve the game's existing save directory when updating. The NRO contains the required game resources; no external Unity runtime or original game executable is needed.

### Browser / HTML editions

Clone or extract the complete repository source tree and open one of the following files in a compatible browser:

| Edition | Entry point |
| --- | --- |
| PC | [`pc/web/index.html`](pc/web/index.html) |
| Mobile | [`mobile/web/index.html`](mobile/web/index.html) |

The generated HTML files contain the resources necessary for local play. The modular source is retained alongside them for development. No separate server or internet connection is required. Browser storage permissions and profiles may affect save persistence.

> [!TIP]
> The desktop application, Android application, Nintendo Switch edition and browser editions use separate local storage environments. Progress does not automatically synchronize between platforms. Back up important saves before replacing or uninstalling an existing build.

---

## Controls

The central action is a single player-specific button. Use it to jump and control your character's movement through physics rather than direct directional movement.

### PC and Linux

| Input | Action |
| --- | --- |
| W | Player 1 action |
| I | Player 2 action |
| Z | Player 3 action |
| M | Player 4 action |
| Esc | Pause / return according to the active screen |
| Mouse | Menu interaction and configuration |

The default keyboard bindings can be changed in Settings. The PC web input layer also recognizes compatible browser gamepads; mappings and controller availability depend on the host and device.

### Android / Mobile

Use the on-screen player-specific action buttons and pause button. The Mobile layout editor allows the touch controls to be repositioned and resized. External-controller and Android TV compatibility are not certified by the recorded tests.

### Nintendo Switch

| Input | Action |
| --- | --- |
| D-pad / left stick | Navigate supported menus |
| A | Confirm |
| B | Back / cancel |
| Plus | Pause / resume in supported contexts |
| Configured action button | Jump / player action |

Use the game's Controls settings to assign and configure actions for local participants. The implementation includes separate controller slots and Nintendo-style button navigation; consult the release status below for the limits of physical validation.

## Architecture

```mermaid
flowchart TD
    G[Tube Jumpers: Expanded] --> W[Web game implementations]
    G --> N[Native C++ implementation]
    W --> P[PC HTML / CSS / JavaScript]
    W --> M[Mobile HTML / CSS / JavaScript]
    P --> E[Electron]
    E --> WIN[Windows x64]
    E --> LINUX[Linux x86-64]
    P --> B[Browser]
    M --> B
    M --> A[Android WebView]
    P --> WP[Planck.js physics]
    M --> WP
    A --> APK[Android APK]
    N --> PH[Modified Box2D physics]
    N --> SDL[SDL2 / SDL2_ttf / libnx]
    SDL --> SW[Nintendo Switch NRO]
```

The PC and Mobile implementations retain separate platform-specific presentation and input layers. Both use Canvas 2D and locally bundled Planck.js. The Switch edition implements the game natively in C++ with a modified Box2D compatibility layer and SDL-based rendering, audio and input. It is not a browser wrapper or a Unity runtime port.

The native physics implementation was compared against the JavaScript reference through deterministic host-side scenarios. These comparisons provide bounded behavioral evidence; they do not guarantee parity in every possible match.

## Repository layout

```text
TubeJumpers-Expanded/
├── README.md
├── .gitignore
├── artwork/          Official project PNG and ICO artwork
├── pc/
│   ├── web/          PC HTML, CSS, JavaScript and local game assets
│   ├── desktop/      Electron application and packaging scripts
│   └── BUILD.md
├── mobile/
│   ├── web/          Mobile HTML, CSS, JavaScript and touch controls
│   ├── android/      Android project, Gradle wrapper and signing materials
│   └── BUILD.md
├── switch/          Native C++, assets, dependencies and Switch build tools
│   └── BUILD.md
├── doc/             Build documentation, release report and test evidence
└── LICENSES/         Component notices and attribution information
```

GitHub Releases provides the four application packages and the three platform-specific source archives. The combined source and complete documentation are maintained directly in the `main` branch without duplicate ZIP attachments.

## Building from source

<details>
<summary><strong>Windows and Linux — Electron</strong></summary>

Use Node.js 22 or later. The recorded release pins Electron 42.11.18 and `@electron/packager` 19.0.2.

From the repository root:

```bash
cd pc/desktop
npm ci
npm run build:windows
```

Run the Windows packaging command on Windows. On Linux use `npm run build:linux` instead. The generated desktop bundles are portable distributions.

See [`pc/BUILD.md`](pc/BUILD.md) for the complete procedure, including regeneration of the self-contained HTML from its modular source.

</details>

<details>
<summary><strong>Android — Gradle / WebView</strong></summary>

Install JDK 17 or 21, Android SDK API 35 and Android Build Tools 35.0.0. Gradle 8.11.1 and Android Gradle Plugin 8.9.3 are specified by the project.

```bash
cd mobile/android
./gradlew :app:assembleRelease
```

On Windows use `gradlew.bat :app:assembleRelease`. The output is placed under `app/build/outputs/apk/release/`.

Application ID: `com.tubejumpers.expanded`. The first public build uses version code `1` and version name `1.0.0`.

See [`mobile/BUILD.md`](mobile/BUILD.md) for signing configuration, HTML regeneration and certificate verification.

</details>

<details>
<summary><strong>Nintendo Switch — devkitPro / C++</strong></summary>

Use the official devkitPro environment, devkitA64, libnx and the required Switch SDL2/SDL2_ttf portlibs. The recorded reference toolchain uses GCC 16.1.0, libnx 4.12.0, SDL2 2.28.5 and SDL2_ttf 2.22.0.

Prepare the required ICU 76.1 Switch build, validate its source checksum and set `DEVKITPRO` and `TJ_SWITCH_ICU` as described in [`switch/BUILD.md`](switch/BUILD.md).

After configuring the dependencies, from the repository root:

```bash
cd switch
sh platform/switch/build_game.sh build-switch
python3 tools/verify_switch_romfs.py build-switch/TubeJumpers.nro
```

The generated executable is `switch/build-switch/TubeJumpers.nro`. A successful compilation and RomFS verification do not replace testing on physical Nintendo Switch hardware.

</details>

## Release status and known limits

The following summarizes the original 1.0.0 build and test evidence together with the subsequent physical-device validation reported by the project owner.

| Target | Recorded validation |
| --- | --- |
| Windows | Real Windows x64 launch, menu, keyboard gameplay and preference persistence |
| Linux | Ubuntu 26.04 x86-64 under WSLg; basic gameplay and preference persistence |
| Android | Android 15 API 35 emulator; landscape launch, airplane-mode operation, touch gameplay, persistence and same-key update. **Physical Android device: approved by the project owner.** |
| Web | Edge with network access blocked; 67 local tests per edition recorded |
| Nintendo Switch | AArch64 release build, NRO metadata and RomFS resource checks. **Physical Nintendo Switch: approved by the project owner.** |
| Native gameplay tests | 6 host CTest tests, 24 exact physics comparison scenarios, 79 interface checks and 31 achievement comparisons recorded |

The project owner subsequently tested version 1.0.0 on both a physical Nintendo Switch and a physical Android device and reported successful operation, approving both platforms. This owner-reported validation supplements the original build-session evidence. Device-specific measurements, detailed feature-by-feature results and performance benchmarks were not provided. No universal compatibility or fixed-FPS guarantee is made.

### Reporting problems

Open an [issue](../../issues) with the version, platform, device or OS, game mode, number of players, input method and steps to reproduce. Describe the expected and actual behavior and include screenshots or sanitized logs when useful. Do not attach private saves or account information.

## Documentation

| Document | Contents |
| --- | --- |
| [`pc/BUILD.md`](pc/BUILD.md) | PC HTML regeneration and Electron packaging |
| [`mobile/BUILD.md`](mobile/BUILD.md) | Mobile HTML, Android build and signing |
| [`switch/BUILD.md`](switch/BUILD.md) | Native Switch toolchain and NRO compilation |
| [`doc/PUBLICAR_GITHUB.md`](doc/PUBLICAR_GITHUB.md) | Repository and release publication workflow |
| [`doc/RELATORIO.md`](doc/RELATORIO.md) | Release report and owner-approved physical-device validation |
| [`doc/evidencias/BUILD_RESULT.json`](doc/evidencias/BUILD_RESULT.json) | Build results and hardware validation record |
| [`doc/ARTEFATOS.md`](doc/ARTEFATOS.md) | Original archive checksums and distribution locations |
| [`LICENSES/README.md`](LICENSES/README.md) | Component licensing overview |
| [`LICENSES/HTML.md`](LICENSES/HTML.md) | Web implementation and asset notices |
| [`LICENSES/Switch.md`](LICENSES/Switch.md) | Native implementation notices |
| [`switch/LICENSES_AND_ATTRIBUTION.md`](switch/LICENSES_AND_ATTRIBUTION.md) | Switch dependency and original asset attribution |

The [documentation directory](doc/) contains the current release report, build results, test evidence and artifact records, including the owner's subsequent approval of the Android and Nintendo Switch physical-device tests. Download published application and platform-source packages from [Release 1.0.0](https://github.com/JoaoDavi-201000/Tube-Jumpers-Expanded/releases/tag/1.0.0). Verify the original distributed ZIPs against [`SHA256SUMS.txt`](SHA256SUMS.txt).

---

## Credits and licensing

**Original Tube Jumpers:** New Eich Games  
**Expanded reconstruction and multiplatform project:** 𝕵𝕵(𝕵𝖔𝖆̃𝖔)

This project preserves the attribution of the original game and builds on the work of the Planck.js, Box2D, SDL, Electron, Chromium, Android and devkitPro/libnx communities, together with the other components listed in the respective license notices.

The repository is intended for public source-code access. The supplied release does not establish a single blanket open-source license covering all project code, original artwork, audio, fonts or other assets. Component-specific licenses remain applicable. Consult [`LICENSES/README.md`](LICENSES/README.md) and the accompanying notices for the actual terms. The project's own code license and permissions for redistributing original game resources must be established by the relevant rights holders before public redistribution; access to the files alone does not grant those rights.

The historical asset notices may refer to earlier implementations. They are retained for attribution and provenance, not as a description of active online functionality in version 1.0.0.

This independent expanded edition is not affiliated with, approved by or endorsed by Nintendo or the original game's rights holders. Platform names and trademarks belong to their respective owners.

---

<div align="center">

**Tube Jumpers: Expanded · 1.0.0**

**Jump together. Stay aboard. Survive the waves.**

[Download](../../releases) · [How to play](#installation) · [Report a problem](../../issues) · [Back to top](#tube-jumpers-expanded)

<sub>Built for local play, across platforms.</sub>

</div>
