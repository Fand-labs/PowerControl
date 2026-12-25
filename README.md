# PowerControl

[![Release](https://img.shields.io/github/v/release/Fand-labs/PowerControl?color=e5484d)](https://github.com/Fand-labs/PowerControl/releases)
[![License](https://img.shields.io/badge/license-MIT-e5484d)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%2010%2F11%20x86-242426)](#requirements)
[![C](https://img.shields.io/badge/C-Win32-242426)](#build-from-source)

**English** · [Português (Brasil)](README.pt-BR.md)

<p align="center">
  <img src="assets/social-preview.png" alt="PowerControl — CPU power mode switcher for Windows" width="800">
</p>

**PowerControl is a free, open-source Windows tray utility** that switches the CPU between a
minimum power mode and a maximum performance mode. It restores the original power plan when it
exits.

Project page: **https://fand-labs.github.io/#powercontrol**

## Features

- **Minimum mode** (Baixo Consumo): lowest CPU performance and energy use.
- **Maximum mode** (Alto Desempenho): high performance, Precision Boost preserved.
- **System tray icon** with a context menu.
- **Single instance** (mutex protected).
- **Restores the original power plan** on exit.
- **Native Win32 app**: one executable, UAC manifest, settings in `PowerControl.ini`.

## Requirements

- Windows 10/11 x86.
- Administrator rights (UAC) to change the power plan.

## Download

Package on the [Releases](https://github.com/Fand-labs/PowerControl/releases) page:

- **Portable**: download `PowerControl.exe`, put it in any folder and run it. Accept the UAC
  prompt.

Direct link for the current version (1.0.0):

| File | Download | SHA-256 |
|---|---|---|
| PowerControl.exe | [download](https://github.com/Fand-labs/PowerControl/releases/download/v1.0.0/PowerControl.exe) | `73bfb99bb4ed1554f928661ce8c98280990c719f90a1b5b56de4828e2eb66c63` |

Verify before running:

```powershell
Get-FileHash .\PowerControl.exe -Algorithm SHA256
```

The executable is **not code-signed** yet, so Windows SmartScreen may show a warning. Earlier
versions remain on their release tags.

## Build from source

```bat
rc app.rc
cl /O2 /FePowerControl.exe src\main.c user32.lib gdi32.lib shell32.lib app.res /link /SUBSYSTEM:WINDOWS /MACHINE:X86
```

Or run `build-release.ps1` from a Developer Command Prompt.

### Icon

The canonical icon is `assets\icon.svg`. `assets\icon.ico` holds the sizes used by the
executable and the tray.

## Project structure

```
PowerControl\
├── src\main.c          Win32 application
├── assets\             icon.svg, icon.ico, tray icons and social preview
├── app.rc              resources
├── app.manifest        UAC manifest
├── PowerControl.ini    settings
└── build-release.ps1
```

## Contributing

Ideas, bug reports and PRs are welcome: see [CONTRIBUTING.md](CONTRIBUTING.md) and
[SECURITY.md](SECURITY.md) for vulnerability reports. See [CHANGELOG.md](CHANGELOG.md) for the
version history.

## License

[MIT](LICENSE) © Fand-labs

---

Part of **[Fand-labs](https://github.com/Fand-labs)** — an independent open-source software lab
building practical desktop applications, Windows utilities, hardware monitoring tools and
developer resources. Project hub: [fand-labs.github.io](https://fand-labs.github.io/). More
projects: [RedCore](https://github.com/Fand-labs/RedCore),
[VeloCopy](https://github.com/Fand-labs/VeloCopy) and
[Net Speed Monitor](https://github.com/Fand-labs/NetSpeedMonitor).
