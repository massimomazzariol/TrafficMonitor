# TrafficMonitor: Massimo's fork

<p align="center">
  <a href="https://github.com/massimomazzariol/TrafficMonitor/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/massimomazzariol/TrafficMonitor?style=for-the-badge&logo=github&label=release&color=2ea44f"></a>
  <a href="https://github.com/massimomazzariol/TrafficMonitor/releases"><img alt="Downloads" src="https://img.shields.io/github/downloads/massimomazzariol/TrafficMonitor/total?style=for-the-badge&logo=github&color=blue"></a>
  <img alt="Windows 10 and 11" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6?style=for-the-badge&logo=windows">
  <a href="#requirements"><img alt="Driver: PawnIO" src="https://img.shields.io/badge/driver-PawnIO%20(signed)-success?style=for-the-badge&logo=windowsterminal&logoColor=white"></a>
  <img alt="WinRing0 removed" src="https://img.shields.io/badge/WinRing0-removed-critical?style=for-the-badge&logo=windowsdefender&logoColor=white">
  <a href="./UPSTREAM_PRS.md"><img alt="Upstream fixes merged" src="https://img.shields.io/badge/upstream%20PRs-12%20merged-blueviolet?style=for-the-badge&logo=git&logoColor=white"></a>
  <a href="./LICENSE"><img alt="License: Anti 996" src="https://img.shields.io/badge/license-Anti%20996-blue?style=for-the-badge"></a>
  <img alt="Last commit" src="https://img.shields.io/github/last-commit/massimomazzariol/TrafficMonitor?style=for-the-badge&color=orange">
</p>

<p align="center"><b>The Windows taskbar monitor, without the antivirus alerts.</b></p>

A personal fork of [zhongyang219/TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor), the Windows taskbar monitor for network speed, CPU, RAM, GPU and temperatures.

I use TrafficMonitor every day, and upstream has left a few problems open for months. This fork fixes them and adds what I was missing. Everything else works the same as the original. The original upstream documentation (features, skins, plugins) is in [README_en-us.md](./README_en-us.md).

## What this fork changes

| Change | Upstream status |
|---|---|
| **No more antivirus alerts.** LibreHardwareMonitorLib upgraded from 0.9.4 to 0.9.6. It uses the signed **PawnIO** driver instead of WinRing0, which Windows Defender blocks as `VulnerableDriver:WinNT/Winring0` | Open: [#2164](https://github.com/zhongyang219/TrafficMonitor/issues/2164), [#2308](https://github.com/zhongyang219/TrafficMonitor/issues/2308), [#2331](https://github.com/zhongyang219/TrafficMonitor/issues/2331), [#2151](https://github.com/zhongyang219/TrafficMonitor/issues/2151) and many duplicates |
| **Correct CPU temperature on Intel.** The average no longer includes the "Distance to TjMax" sensors, which pulled it far below the real value. They no longer show up in the core list either | Open: [#1580](https://github.com/zhongyang219/TrafficMonitor/issues/1580), [#1823](https://github.com/zhongyang219/TrafficMonitor/issues/1823) |
| **CPU frequency fixes.** Stale per-core values are cleared on every read, and the code no longer divides by zero when no clock sensor exists | Not reported |
| **New: RAM temperature.** Shows the hottest DIMM, read from the SPD thermal sensor on DDR4/DDR5 modules | Not available |
| **Right GPU on multi-GPU PCs.** With an integrated and a dedicated GPU, the one with the most dedicated memory is shown by default (before: always the first one found, often the iGPU). You can also pick the GPU yourself in Options → General settings → *Select the GPU to be monitored* | Open: [#1980](https://github.com/zhongyang219/TrafficMonitor/issues/1980), [#1727](https://github.com/zhongyang219/TrafficMonitor/issues/1727) |
| **Updates come from this fork.** The built-in update check reads this repository and only accepts downloads from its releases, so it never offers an upstream build that would undo these fixes | Fork only |
| **Privacy: public IP lookup via ipify.** The "public IP" row in Network info used a third-party Chinese service that also geolocated you. It now asks [ipify](https://www.ipify.org), which returns only the IP, with Cloudflare as fallback where ipify is unreachable | Fork only |

This fork also merges bug fixes from upstream pull requests that were never merged there (crashes, sleep/resume, lost history). The full list, with what was taken and what not, is in [UPSTREAM_PRS.md](./UPSTREAM_PRS.md).

## Requirements

- Windows 10/11 x64
- [.NET Framework 4.7.2+](https://dotnet.microsoft.com/download/dotnet-framework) (already part of Windows 10 1803+ and Windows 11)
- **[PawnIO](https://pawnio.eu)**, needed for temperatures. Install it once with `winget install namazso.PawnIO` or with the installer from pawnio.eu. Without it, network, CPU and RAM usage still work, but temperatures stay empty.
- Run TrafficMonitor as administrator to read the hardware sensors.

## Install

**Installer (recommended):** download `TrafficMonitor_V<version>_x64.msi` from [Releases](https://github.com/massimomazzariol/TrafficMonitor/releases/latest) and run it.

- It installs to `C:\Program Files\TrafficMonitor` and adds a Start menu entry. Uninstall it from Settings → Apps.
- Settings and traffic history are kept in `%APPDATA%\TrafficMonitor`, so they survive updates. To update, run the new MSI.
- It needs the [Visual C++ 2015-2022 runtime (x64)](https://aka.ms/vs/17/release/vc_redist.x64.exe); setup tells you if it is missing.
- Windows may show "Windows protected your PC" because the installer is not code-signed: click *More info* → *Run anyway*.

**Portable zip:** download `TrafficMonitor_V<version>_x64.zip`, extract it to **`C:\Program Files\TrafficMonitor`** and run `TrafficMonitor.exe`. To update, close TrafficMonitor and extract the new zip over the old folder.

Use `C:\Program Files` (or another folder only administrators can write to). TrafficMonitor runs as administrator, so if it sits in a folder your normal user can write to (Desktop, Downloads, `AppData`), any program running as you could replace the exe or drop a DLL into `plugins\` and get administrator rights at the next start.

## Privacy

TrafficMonitor has no telemetry and no account. It connects to the internet only in these cases:

| When | Where | What is sent |
|---|---|---|
| Update check (at start, can be turned off in Options → General settings, and from the menu) | `raw.githubusercontent.com` / `github.com`, this repository | A normal web request, nothing else |
| You open **Network info** (public IP row) | [ipify](https://www.ipify.org/) (`api.ipify.org`), and only if that fails, [Cloudflare](https://www.cloudflare.com/privacypolicy/) (`1.1.1.1`) | A normal web request: the service sees your IP address, which is what it sends back |
| Together with the update check, only if plugins are installed | Upstream plugin list on GitHub | A normal web request |

Every request goes straight from your PC to that service. The maintainer of this fork receives nothing.

## RAM temperature

1. Options → General settings → hardware monitoring: tick **Main board** (it also turns on RAM sensors)
2. Right-click the taskbar window → display settings: tick **RAM Temperature**

You only get a value if your modules have a thermal sensor. Almost every DDR5 module has one, but only some DDR4 modules do.

## Build

Visual Studio 2022 (toolset v143) builds the solution as-is. With Visual Studio 2026 (v18), override the toolset:

```
MSBuild TrafficMonitor.sln -p:Configuration=Release -p:Platform=x64 -p:PlatformToolset=v145
```

The output goes to `Bin\x64\Release\`.

The MSI needs the [WiX Toolset](https://wixtoolset.org) (5 or later). After the Release build, run `installer\build-msi.ps1`: it reads the version from `TrafficMonitor\stdafx.h` and writes `Bin\TrafficMonitor_V<version>_x64.msi`.

## Credits and license

All credit for TrafficMonitor goes to [zhongyang219](https://github.com/zhongyang219) and its contributors. Hardware monitoring is provided by [LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor) and [PawnIO](https://pawnio.eu).

Same license as upstream: [Anti 996 License](./LICENSE).
