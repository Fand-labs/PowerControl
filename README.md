# PowerControl

[![Release](https://img.shields.io/github/v/release/Fand-labs/PowerControl?color=e5484d)](https://github.com/Fand-labs/PowerControl/releases)
[![License](https://img.shields.io/badge/license-MIT-e5484d)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%2010%2F11%20x86-23252a)](#requirements)

**English** · [Português (Brasil)](README.pt-BR.md)

**PowerControl** is a free, open-source Windows utility to switch between minimum power and maximum performance CPU modes. It runs from the system tray and restores the original power plan on exit.

## Features

- **Minimum mode** (Baixo Consumo): lowest CPU performance/energy.
- **Maximum mode** (Alto Desempenho): high performance, Precision Boost preserved.
- **System tray** icon with context menu.
- **Single instance** (mutex protected).
- **Restores original power plan** on exit.

## Requirements

- Windows 10/11 (x86).
- Administrator privileges (UAC).

## Download

See [Releases](https://github.com/Fand-labs/PowerControl/releases).

## Build

```bat
rc app.rc
cl /O2 /FePowerControl.exe src\main.c user32.lib gdi32.lib shell32.lib app.res /link /SUBSYSTEM:WINDOWS /MACHINE:X86
```

Or run `build-release.ps1` from a Developer Command Prompt.

## Project structure

```
src\main.c          Win32 application
assets\             icons
app.rc              resources
app.manifest        UAC manifest
```

## License

[MIT](LICENSE) © Fand-labs

---

Part of **[Fand-labs](https://github.com/Fand-labs)**.
