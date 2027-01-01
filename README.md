# TrafficMonitor: Massimo's fork

<p align="center">
  <a href="https://github.com/massimomazzariol/TrafficMonitor/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/massimomazzariol/TrafficMonitor?style=for-the-badge&logo=github&label=release&color=2ea44f"></a>
  <a href="https://github.com/massimomazzariol/TrafficMonitor/releases"><img alt="Downloads" src="https://img.shields.io/github/downloads/massimomazzariol/TrafficMonitor/total?style=for-the-badge&logo=github&color=blue"></a>
  <img alt="Windows 10 and 11" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6?style=for-the-badge&logo=windows">
  <a href="#how-to-install"><img alt="Driver: PawnIO" src="https://img.shields.io/badge/driver-PawnIO%20(signed)-success?style=for-the-badge&logo=windowsterminal&logoColor=white"></a>
  <img alt="WinRing0 removed" src="https://img.shields.io/badge/WinRing0-removed-critical?style=for-the-badge&logo=windowsdefender&logoColor=white">
  <a href="./UPSTREAM_PRS.md"><img alt="Upstream fixes merged" src="https://img.shields.io/badge/upstream%20PRs-19%20merged-blueviolet?style=for-the-badge&logo=git&logoColor=white"></a>
  <a href="./LICENSE"><img alt="License: Anti 996" src="https://img.shields.io/badge/license-Anti%20996-blue?style=for-the-badge"></a>
  <img alt="Last commit" src="https://img.shields.io/github/last-commit/massimomazzariol/TrafficMonitor?style=for-the-badge&color=orange">
</p>

<p align="center"><b>The Windows taskbar monitor, without the antivirus alerts.</b></p>

<p align="center"><img src="./Screenshots/fork/taskbar.png" alt="TrafficMonitor in the Windows taskbar: CPU, GPU, memory and disk usage, CPU, GPU, RAM and disk temperatures, upload and download speed"></p>

A personal fork of [zhongyang219/TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor), the Windows taskbar monitor for network speed, CPU, RAM, GPU and temperatures.

I use TrafficMonitor every day, and upstream has left a few problems open for months. This fork fixes them and adds what I was missing. Everything else works the same as the original. The original upstream documentation (features, skins, plugins) is in [README_en-us.md](./README_en-us.md).

- **No Windows Defender alerts:** the signed PawnIO driver replaces WinRing0
- **Temperatures that make sense:** correct Intel CPU average, the right GPU on laptops and multi-GPU PCs, and RAM temperature
- **Fewer crashes:** fixes for AMD GPUs, network adapters, sleep/resume and settings lost on a forced restart
- **Ready to use:** one `winget` command or an MSI, and the taskbar above is the default layout

## How to install

| Way | Best for | PawnIO driver and VC++ runtime |
|---|---|---|
| [winget](#quick-install-winget) | Most people: one command, and `winget upgrade` later | Installed for you |
| [MSI](#manual-install-msi-or-zip) | No winget, or you prefer a classic installer | Install PawnIO yourself. Setup checks the runtime |
| [ZIP](#portable-zip) | A portable copy | Install both yourself |

### Quick install (winget)

Open a terminal and run:

```
winget install massimomazzariol.TrafficMonitor
```

One command installs TrafficMonitor in `C:\Program Files\TrafficMonitor`, plus what it needs: the signed **PawnIO** driver (for temperatures) and the Visual C++ runtime. Then go to [First start](#first-start).

### Manual install (MSI or ZIP)

Download from the [latest release](https://github.com/massimomazzariol/TrafficMonitor/releases/latest):

| File | What it is |
|---|---|
| `TrafficMonitor_V<version>_x64.msi` | **Installer (recommended).** Installs to `C:\Program Files\TrafficMonitor`, adds a Start menu entry, uninstalls from Settings → Apps |
| `TrafficMonitor_V<version>_x64.zip` | Portable copy, see [Portable zip](#portable-zip) |

With the MSI:

1. **Install PawnIO**, the signed driver that reads the hardware sensors: `winget install namazso.PawnIO`, or the installer from [pawnio.eu](https://pawnio.eu). Without PawnIO, network, CPU and RAM usage still work, but temperatures stay empty.
2. **Download and run the MSI.** It is not code-signed, so Windows may show "Windows protected your PC": click *More info* → *Run anyway*. If the [Visual C++ runtime](https://aka.ms/vs/17/release/vc_redist.x64.exe) is missing, setup says so and stops.

### First start

1. **Start TrafficMonitor** from the Start menu and accept the administrator prompt (it needs it to read the sensors). On a new install the taskbar shows the layout in the picture above, with the colors following the Windows light or dark theme.
2. **Start with Windows** (optional): right-click the tray icon → *Options...* → *General Settings* → tick *Auto run when Windows starts*.
3. **Change what is shown** (optional): right-click the taskbar window → *Display Settings...*. Temperatures need *Options...* → *General Settings* → *Hardware Monitoring* (**Main board** also turns on RAM temperature).

RAM temperature needs modules with a thermal sensor: almost every DDR5 module has one, only some DDR4 modules do.

### Update and uninstall

- **Update:** with winget, `winget upgrade massimomazzariol.TrafficMonitor`. Otherwise TrafficMonitor tells you when a new version is out and downloads the new MSI: run it. Settings and traffic history stay in `%APPDATA%\TrafficMonitor`.
- **Uninstall:** Settings → Apps → TrafficMonitor, or `winget uninstall massimomazzariol.TrafficMonitor`.

### Coming from the original TrafficMonitor

1. Close the old TrafficMonitor and install this one as above.
2. If the old one was a portable copy (settings next to its exe), copy `config.ini` and `history_traffic.dat` from its folder to `%APPDATA%\TrafficMonitor` before the first start. If its settings were already in `%APPDATA%\TrafficMonitor`, there is nothing to copy.
3. If the old one started with Windows: *Options...* → *General Settings* → *Reset autorun*.

### Portable zip

Prefer the MSI or winget. If you want the zip: extract `TrafficMonitor_V<version>_x64.zip` to **`C:\Program Files\TrafficMonitor`** and run `TrafficMonitor.exe`. To update, close TrafficMonitor and extract the new zip over the old folder.

Keep it in `C:\Program Files` (or another folder only administrators can write to). TrafficMonitor runs as administrator, so in a folder your normal user can write to (Desktop, Downloads, `AppData`), any program running as you could replace the exe or drop a DLL into `plugins\` and get administrator rights at the next start.

### System requirements

Windows 10/11 x64, [.NET Framework 4.7.2+](https://dotnet.microsoft.com/download/dotnet-framework) (already part of Windows 10 1803+ and Windows 11), [Visual C++ 2015-2022 runtime (x64)](https://aka.ms/vs/17/release/vc_redist.x64.exe), [PawnIO](https://pawnio.eu) for temperatures.

## What this fork changes

| Change | Upstream status |
|---|---|
| **No more antivirus alerts.** LibreHardwareMonitorLib upgraded from 0.9.4 to 0.9.6. It uses the signed **PawnIO** driver instead of WinRing0, which Windows Defender blocks as `VulnerableDriver:WinNT/Winring0` | Open: [#2164](https://github.com/zhongyang219/TrafficMonitor/issues/2164), [#2308](https://github.com/zhongyang219/TrafficMonitor/issues/2308), [#2331](https://github.com/zhongyang219/TrafficMonitor/issues/2331), [#2151](https://github.com/zhongyang219/TrafficMonitor/issues/2151) and many duplicates |
| **Correct CPU temperature on Intel.** The average no longer includes the "Distance to TjMax" sensors, which pulled it far below the real value. They no longer show up in the core list either | Open: [#1580](https://github.com/zhongyang219/TrafficMonitor/issues/1580), [#1823](https://github.com/zhongyang219/TrafficMonitor/issues/1823) |
| **CPU frequency fixes.** Stale per-core values are cleared on every read, and the code no longer divides by zero when no clock sensor exists | Not reported |
| **New: RAM temperature.** Shows the hottest DIMM, read from the SPD thermal sensor on DDR4/DDR5 modules | Not available |
| **Right GPU on multi-GPU PCs.** With an integrated and a dedicated GPU, the one with the most dedicated memory is shown by default (before: always the first one found, often the iGPU). You can also pick the GPU yourself in Options → General settings → *Select the GPU to be monitored* | Open: [#1980](https://github.com/zhongyang219/TrafficMonitor/issues/1980), [#1727](https://github.com/zhongyang219/TrafficMonitor/issues/1727) |
| **No crash on AMD GPUs after a driver reset.** When a game crashes, the AMD driver can drop the memory block LibreHardwareMonitor reads the GPU sensors from, and reading it killed TrafficMonitor. The bundled library has the fix: it starts the sensor log again, and uses the other AMD sensor API until that works | Fixed upstream: [LibreHardwareMonitor#2721](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor/issues/2721), merged in [#2722](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor/pull/2722), not in a LibreHardwareMonitor release yet |
| **Ready-made layout on a new install.** The taskbar starts with usage, temperatures and network speed, one color per item. Existing settings are never touched | Fork only |
| **Updates come from this fork.** The built-in update check reads this repository and only accepts downloads from its releases, so it never offers an upstream build that would undo these fixes | Fork only |
| **Privacy: public IP lookup via ipify.** The "public IP" row in Network info used a third-party Chinese service that also geolocated you. It now asks [ipify](https://www.ipify.org), which returns only the IP, with Cloudflare as fallback where ipify is unreachable | Fork only |
| **Skin kept on a theme change.** With "auto-switch skin" on but no skin chosen for light or dark mode, switching the Windows theme no longer resets the skin to the default one | Open: [#2485](https://github.com/zhongyang219/TrafficMonitor/issues/2485) |
| **Safer as administrator.** TrafficMonitor runs elevated, so the double-click action "open specified program" now starts the program without administrator rights, a settings folder that is a junction or link is not followed, and downloads over 1 MiB are refused | Fork only |

## Contributors

This fork also ships fixes and features that people sent to upstream as pull requests and that were never merged there. Each one goes in with its author as `Co-authored-by` on the commit, so GitHub credits them too. Thank you all:

<p align="center">
  <a href="https://github.com/zh0122" title="zh0122"><img src="https://github.com/zh0122.png?size=96" width="56" height="56" alt="zh0122"></a>
  <a href="https://github.com/LDQONJ" title="LDQONJ"><img src="https://github.com/LDQONJ.png?size=96" width="56" height="56" alt="LDQONJ"></a>
  <a href="https://github.com/DattattaD" title="DattattaD"><img src="https://github.com/DattattaD.png?size=96" width="56" height="56" alt="DattattaD"></a>
  <a href="https://github.com/kino516" title="kino516"><img src="https://github.com/kino516.png?size=96" width="56" height="56" alt="kino516"></a>
  <a href="https://github.com/RiddMa" title="RiddMa"><img src="https://github.com/RiddMa.png?size=96" width="56" height="56" alt="RiddMa"></a>
  <a href="https://github.com/BombaxCeiba" title="BombaxCeiba"><img src="https://github.com/BombaxCeiba.png?size=96" width="56" height="56" alt="BombaxCeiba"></a>
  <a href="https://github.com/anupamme" title="anupamme"><img src="https://github.com/anupamme.png?size=96" width="56" height="56" alt="anupamme"></a>
  <a href="https://github.com/ycfeng" title="ycfeng"><img src="https://github.com/ycfeng.png?size=96" width="56" height="56" alt="ycfeng"></a>
  <a href="https://github.com/CandyTek" title="CandyTek"><img src="https://github.com/CandyTek.png?size=96" width="56" height="56" alt="CandyTek"></a>
  <a href="https://github.com/codeafridi" title="codeafridi"><img src="https://github.com/codeafridi.png?size=96" width="56" height="56" alt="codeafridi"></a>
  <a href="https://github.com/yongxin-ms" title="yongxin-ms"><img src="https://github.com/yongxin-ms.png?size=96" width="56" height="56" alt="yongxin-ms"></a>
  <a href="https://github.com/ff66ccff" title="ff66ccff"><img src="https://github.com/ff66ccff.png?size=96" width="56" height="56" alt="ff66ccff"></a>
  <a href="https://github.com/eric1932" title="eric1932"><img src="https://github.com/eric1932.png?size=96" width="56" height="56" alt="eric1932"></a>
  <a href="https://github.com/kevin9327" title="kevin9327"><img src="https://github.com/kevin9327.png?size=96" width="56" height="56" alt="kevin9327"></a>
</p>

| Contributor | What they fixed or added |
|---|---|
| [zh0122](https://github.com/zh0122) | Crash when network adapters change ([#2417](https://github.com/zhongyang219/TrafficMonitor/pull/2417)), lost traffic history record ([#2425](https://github.com/zhongyang219/TrafficMonitor/pull/2425)) |
| [LDQONJ](https://github.com/LDQONJ) | Taskbar window back in place after a monitor, resolution or scaling change ([#2462](https://github.com/zhongyang219/TrafficMonitor/pull/2462)) |
| [DattattaD](https://github.com/DattattaD) | Network monitoring after sleep and hibernate ([#2441](https://github.com/zhongyang219/TrafficMonitor/pull/2441)) |
| [kino516](https://github.com/kino516) | Laptop dedicated GPU can power down on battery ([#2395](https://github.com/zhongyang219/TrafficMonitor/pull/2395)) |
| [RiddMa](https://github.com/RiddMa) | No more error popups every second when a sensor fails ([#2444](https://github.com/zhongyang219/TrafficMonitor/pull/2444)) |
| [BombaxCeiba](https://github.com/BombaxCeiba) | Direct2D drawing crash ([#2401](https://github.com/zhongyang219/TrafficMonitor/pull/2401)) |
| [anupamme](https://github.com/anupamme) | Two memory-safety fixes ([#2390](https://github.com/zhongyang219/TrafficMonitor/pull/2390), [#2414](https://github.com/zhongyang219/TrafficMonitor/pull/2414)) |
| [ycfeng](https://github.com/ycfeng) | System uptime in the tooltips ([#2294](https://github.com/zhongyang219/TrafficMonitor/pull/2294)) |
| [CandyTek](https://github.com/CandyTek) | Committed memory display ([#2460](https://github.com/zhongyang219/TrafficMonitor/pull/2460)) |
| [codeafridi](https://github.com/codeafridi) | Totals above 1000 MB fit in the taskbar ([#2448](https://github.com/zhongyang219/TrafficMonitor/pull/2448)) |
| [yongxin-ms](https://github.com/yongxin-ms) | Up/down labels follow "swap upload and download" ([#2412](https://github.com/zhongyang219/TrafficMonitor/pull/2412)) |
| [ff66ccff](https://github.com/ff66ccff) | Settings saved atomically, tooltip length crash, removed plugins, text clipping with large fonts ([#2476](https://github.com/zhongyang219/TrafficMonitor/pull/2476), [#2472](https://github.com/zhongyang219/TrafficMonitor/pull/2472), [#2471](https://github.com/zhongyang219/TrafficMonitor/pull/2471), [#2473](https://github.com/zhongyang219/TrafficMonitor/pull/2473)) |
| [eric1932](https://github.com/eric1932) | Windows shutdown no longer blocked ([#2464](https://github.com/zhongyang219/TrafficMonitor/pull/2464)) |
| [kevin9327](https://github.com/kevin9327) | Broken link to the temperature FAQ ([#2483](https://github.com/zhongyang219/TrafficMonitor/pull/2483)) |

Which pull requests went in, which did not, and why: [UPSTREAM_PRS.md](./UPSTREAM_PRS.md).

Found a bug or want something changed? [Open an issue](https://github.com/massimomazzariol/TrafficMonitor/issues) here. Fixes that belong in a library go back to it: the AMD crash fix was sent to LibreHardwareMonitor as [#2722](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor/pull/2722).

## Privacy

TrafficMonitor has no telemetry and no account. It connects to the internet only in these cases:

| When | Where | What is sent |
|---|---|---|
| Update check (at start, can be turned off in Options → General settings, and from the menu) | `raw.githubusercontent.com` / `github.com`, this repository | A normal web request, nothing else |
| You open **Network info** (public IP row) | [ipify](https://www.ipify.org/) (`api.ipify.org`), and only if that fails, [Cloudflare](https://www.cloudflare.com/privacypolicy/) (`1.1.1.1`) | A normal web request: the service sees your IP address, which is what it sends back |
| Together with the update check, only if plugins are installed | The upstream plugin list, `raw.githubusercontent.com/zhongyang219/TrafficMonitorPlugins` | A normal web request |

Every request goes straight from your PC to that service. The maintainer of this fork receives nothing.

If TrafficMonitor crashes, it writes a crash file (`.dmp`) to your temp folder and shows where it is. The file stays on your PC: nothing is uploaded.

## Build

Visual Studio 2022 (toolset v143) builds the solution as-is. With Visual Studio 2026 (v18), override the toolset:

```
MSBuild TrafficMonitor.sln -p:Configuration=Release -p:Platform=x64 -p:PlatformToolset=v145
```

The output goes to `Bin\x64\Release\`.

`OpenHardwareMonitorApi\LibreHardwareMonitorLib.dll` is LibreHardwareMonitorLib 0.9.6 with the AMD crash fix from [LibreHardwareMonitor#2722](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor/pull/2722) applied, built for net472 x64. The fix is merged upstream; once it is in an official LibreHardwareMonitor release, the stock DLL replaces it.

The MSI needs the [WiX Toolset](https://wixtoolset.org) (built with WiX 7). After the Release build, run `installer\build-msi.ps1`: it reads the version from `TrafficMonitor\stdafx.h` and writes `Bin\TrafficMonitor_V<version>_x64.msi`.

## Credits and license

- **TrafficMonitor** is by [zhongyang219](https://github.com/zhongyang219) and its contributors: all credit for the app goes to them.
- **Hardware sensors:** [LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor) and the signed [PawnIO](https://pawnio.eu) driver by [namazso](https://github.com/namazso).
- **Fixes from upstream pull requests:** the people in [Contributors](#contributors).
- **This fork** is maintained by [Massimo Mazzariol](https://github.com/massimomazzariol).

Same license as upstream: [Anti 996 License](./LICENSE). LibreHardwareMonitor is under the [MPL 2.0](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor/blob/master/LICENSE).
