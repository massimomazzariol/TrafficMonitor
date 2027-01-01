# Upstream pull requests: what this fork takes and what not

Upstream ([zhongyang219/TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor)) has many open pull requests that were never merged. This fork reviews them one by one. Each PR is compared with the fork's own code: when the fork already does it better, the fork keeps its version.

Last review: 1 January 2027.

## Taken as is

| PR | Author | What it fixes |
|---|---|---|
| [#2417](https://github.com/zhongyang219/TrafficMonitor/pull/2417) | [zh0122](https://github.com/zh0122) | Heap corruption crash when the number of network adapters changes, and the connection list being read and rebuilt by two threads at once |
| [#2425](https://github.com/zhongyang219/TrafficMonitor/pull/2425) | [zh0122](https://github.com/zh0122) | The incremental history save could drop yesterday's traffic record |
| [#2448](https://github.com/zhongyang219/TrafficMonitor/pull/2448) | [codeafridi](https://github.com/codeafridi) | Totals above 1000 MB were cut off in the taskbar |
| [#2412](https://github.com/zhongyang219/TrafficMonitor/pull/2412) | [yongxin-ms](https://github.com/yongxin-ms) | Up/down labels did not follow "swap upload and download" |
| [#2390](https://github.com/zhongyang219/TrafficMonitor/pull/2390) | [anupamme](https://github.com/anupamme) | Unbounded string copy in the crash handler |
| [#2414](https://github.com/zhongyang219/TrafficMonitor/pull/2414) | [anupamme](https://github.com/anupamme) | memcpy into the draw hook without checking that the page is writable. Its null check sits after the pointer is used, so only the writable check does something |
| [#2401](https://github.com/zhongyang219/TrafficMonitor/pull/2401) | [BombaxCeiba](https://github.com/BombaxCeiba) | Crash in the Direct2D text hook when a plugin draws into an empty rectangle |
| [#2294](https://github.com/zhongyang219/TrafficMonitor/pull/2294) | [ycfeng](https://github.com/ycfeng) | New: system uptime in the main window and taskbar tooltips (the fork added the text to all 18 languages) |
| [#2460](https://github.com/zhongyang219/TrafficMonitor/pull/2460) | [CandyTek](https://github.com/CandyTek) | New: "committed memory" as a memory display mode (the fork added the text to all 18 languages) |
| [#2395](https://github.com/zhongyang219/TrafficMonitor/pull/2395) | [kino516](https://github.com/kino516) | On battery, GPU sensors are paused so a laptop's dedicated GPU can power down. GPU usage still comes from Windows counters. Its GitHub Actions workflow was left out |
| [#2462](https://github.com/zhongyang219/TrafficMonitor/pull/2462) | [LDQONJ](https://github.com/LDQONJ) | The taskbar window goes back to the right place after a monitor switch, a resolution change or a display scaling change, on Windows 10 and 11 (before: it stayed where it was until you pressed OK in the options) |
| [#2476](https://github.com/zhongyang219/TrafficMonitor/pull/2476) | [ff66ccff](https://github.com/ff66ccff) | config.ini is written to a temporary file and then swapped in, so a crash or forced restart while saving no longer leaves it empty or cut short |
| [#2464](https://github.com/zhongyang219/TrafficMonitor/pull/2464) | [eric1932](https://github.com/eric1932) | Windows shutdown could be blocked, and settings and traffic history are now saved when the session really ends |
| [#2472](https://github.com/zhongyang219/TrafficMonitor/pull/2472) | [ff66ccff](https://github.com/ff66ccff) | Crash when a tooltip is longer than the 1024 characters MFC accepts (this fork adds many lines to the tooltip) |
| [#2471](https://github.com/zhongyang219/TrafficMonitor/pull/2471) | [ff66ccff](https://github.com/ff66ccff) | The taskbar window disappeared when a plugin item that no longer exists was still selected |
| [#2473](https://github.com/zhongyang219/TrafficMonitor/pull/2473) | [ff66ccff](https://github.com/ff66ccff) | Text was cut off in the taskbar window with larger fonts. Nothing changes at the default size |
| [#2483](https://github.com/zhongyang219/TrafficMonitor/pull/2483) | [kevin9327](https://github.com/kevin9327) | Broken link to the temperature FAQ in README_en-us.md (only that file: the fork has its own README.md) |

## Taken with changes

| PR | Author | What the fork took | What the fork left out, and why |
|---|---|---|---|
| [#2441](https://github.com/zhongyang219/TrafficMonitor/pull/2441) | [DattattaD](https://github.com/DattattaD) | Network monitoring recovery after sleep and hibernate, no speed spike after resume | Added the connection lock from #2417 around its new adapter check (the PR reads the list without it). Left out its GitHub Actions workflow change |
| [#2444](https://github.com/zhongyang219/TrafficMonitor/pull/2444) | [RiddMa](https://github.com/RiddMa) | The idea: when sensor reading fails, log it once instead of opening a message box every second | The full PR rewrites the sensor code this fork already changed (GPU selection, RAM temperature, skipped fake sensors). Its "no clock sensor" check already exists here. Not taken: the 10 second retry with a full sensor reset, and its faster string conversion |

## Not taken

| PR | Why |
|---|---|
| [#2452](https://github.com/zhongyang219/TrafficMonitor/pull/2452) | Same crash as #2417, smaller fix. #2417 covers it |
| [#2453](https://github.com/zhongyang219/TrafficMonitor/pull/2453) | +142,000 lines in 986 files. Too large to review, so it is not trusted |
| #2457, #2428, #2240 | Typo fixes, a README badge and a CI workflow: nothing for users |
| #2430, #2419 | Translation updates |
| #2125, #1326, #1212 | Old skin, old feature and CMake build: out of date with the current code |
| [#2450](https://github.com/zhongyang219/TrafficMonitor/pull/2450) | Changes the plugin interface to serve one specific plugin |
| [#2451](https://github.com/zhongyang219/TrafficMonitor/pull/2451) | ARM64 build, +883 lines: no ARM64 PC to test it on |
| [#2437](https://github.com/zhongyang219/TrafficMonitor/pull/2437) | Same problem as #2462 (position after a monitor or resolution change), Windows 11 only. #2462 also covers scaling changes and Windows 10 |
| [#2436](https://github.com/zhongyang219/TrafficMonitor/pull/2436), [#2421](https://github.com/zhongyang219/TrafficMonitor/pull/2421), [#2408](https://github.com/zhongyang219/TrafficMonitor/pull/2408) | Taskbar on the left or right side of the screen: Windows 11 only allows it with third-party tools, they conflict with #2462, and it cannot be tested here |
| [#2387](https://github.com/zhongyang219/TrafficMonitor/pull/2387) | Reserve taskbar space next to the tray: +1,921 lines in 22 files, too large for what it does |
| [#2454](https://github.com/zhongyang219/TrafficMonitor/pull/2454) | Same idea as #2387, still a draft |
| [#2465](https://github.com/zhongyang219/TrafficMonitor/pull/2465) | Not a pull request for this project: 390 files from another fork, already closed |

## On hold

- **Multiple monitors:** better monitor picker for the taskbar window (#2445), taskbar window on every monitor (#2400, #2442). Useful only with more than one monitor.
- **Decimal places** for network speed (#2342): it also turns KB values from 1 to 2 decimals by default and does not widen the taskbar window, so long values get cut off. Needs rework first.
- **Width estimates** for memory and CPU frequency ([#2474](https://github.com/zhongyang219/TrafficMonitor/pull/2474)): conflicts with the committed memory display (#2460). Needs a manual merge.
- **Windows 11 taskbar position** when the tray windows are empty or recreated ([#2475](https://github.com/zhongyang219/TrafficMonitor/pull/2475)): overlaps with #2462, already taken. To compare with it first.
- **Network speed read per connection** ([#2467](https://github.com/zhongyang219/TrafficMonitor/pull/2467)): conflicts with the sleep/resume fix (#2441) and turns off the check that notices when the selected connection changes.
- **Direct2D fixes** ([#2468](https://github.com/zhongyang219/TrafficMonitor/pull/2468), [#2469](https://github.com/zhongyang219/TrafficMonitor/pull/2469)): only for the Direct2D drawing mode, which this fork cannot test here.
- **Dashed box without graphs** ([#2470](https://github.com/zhongyang219/TrafficMonitor/pull/2470)): small feature, no request for it in this fork yet.
- **Network speed graph that scrolls on its own** ([#2478](https://github.com/zhongyang219/TrafficMonitor/pull/2478)): small feature, no request for it in this fork yet.
- **Ukrainian translation and five completed translations** ([#2482](https://github.com/zhongyang219/TrafficMonitor/pull/2482)): 1,700 lines across the language files, where the fork added its own strings. Needs a manual merge.
- **Network latency (ping)** (#2431): by default it pings a Chinese DNS server (223.5.5.5) every 15 seconds. It would need to be off by default with a neutral target.
