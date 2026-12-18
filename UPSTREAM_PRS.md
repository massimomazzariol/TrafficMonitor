# Upstream pull requests: what this fork takes and what not

Upstream ([zhongyang219/TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor)) has many open pull requests that were never merged. This fork reviews them one by one. Each PR is compared with the fork's own code: when the fork already does it better, the fork keeps its version.

Last review: December 2026, 36 open PRs.

## Taken as is

| PR | Author | What it fixes |
|---|---|---|
| [#2417](https://github.com/zhongyang219/TrafficMonitor/pull/2417) | zh0122 | Heap corruption crash when the number of network adapters changes, and the connection list being read and rebuilt by two threads at once |
| [#2425](https://github.com/zhongyang219/TrafficMonitor/pull/2425) | zh0122 | The incremental history save could drop yesterday's traffic record |
| [#2448](https://github.com/zhongyang219/TrafficMonitor/pull/2448) | codeafridi | Totals above 1000 MB were cut off in the taskbar |
| [#2412](https://github.com/zhongyang219/TrafficMonitor/pull/2412) | Will | Up/down labels did not follow "swap upload and download" |
| [#2390](https://github.com/zhongyang219/TrafficMonitor/pull/2390) | anupamme | Unbounded string copy in the crash handler |
| [#2414](https://github.com/zhongyang219/TrafficMonitor/pull/2414) | anupamme | memcpy into the draw hook without checking that the page is writable. Its null check sits after the pointer is used, so only the writable check does something |
| [#2401](https://github.com/zhongyang219/TrafficMonitor/pull/2401) | BombaxCeiba | Crash in the Direct2D text hook when a plugin draws into an empty rectangle |
| [#2294](https://github.com/zhongyang219/TrafficMonitor/pull/2294) | ycfeng | New: system uptime in the main window and taskbar tooltips (the fork added the text to all 18 languages) |
| [#2460](https://github.com/zhongyang219/TrafficMonitor/pull/2460) | CandyTek | New: "committed memory" as a memory display mode (the fork added the text to all 18 languages) |
| [#2395](https://github.com/zhongyang219/TrafficMonitor/pull/2395) | kino516 | On battery, GPU sensors are paused so a laptop's dedicated GPU can power down. GPU usage still comes from Windows counters. Its GitHub Actions workflow was left out |

## Taken with changes

| PR | Author | What the fork took | What the fork left out, and why |
|---|---|---|---|
| [#2441](https://github.com/zhongyang219/TrafficMonitor/pull/2441) | Debojyoty Datta | Network monitoring recovery after sleep and hibernate, no speed spike after resume | Added the connection lock from #2417 around its new adapter check (the PR reads the list without it). Left out its GitHub Actions workflow change |
| [#2444](https://github.com/zhongyang219/TrafficMonitor/pull/2444) | RiddMa | The idea: when sensor reading fails, log it once instead of opening a message box every second | The full PR rewrites the sensor code this fork already changed (GPU selection, RAM temperature, skipped fake sensors). Its "no clock sensor" check already exists here. Not taken: the 10 second retry with a full sensor reset, and its faster string conversion |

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

## On hold

- **Windows 11 taskbar position:** six PRs fix the same problem in different ways (#2462, #2445, #2437, #2436, #2421, #2408). Only one can go in.
- **Taskbar window on Windows 11:** show it on every monitor (#2400, #2442), reserve space next to the tray (#2454, #2387). Same area of code as the position PRs, so they wait for that choice.
- **Larger features:** network latency (ping) monitoring (#2431), configurable decimal places (#2342).
