# Troubleshooting

Problems found while getting Windows Steam to run in Whisky on macOS 27.3, and how to check for each one.

Tested with macOS 27.3 (26C62), Apple M5 Pro, Whisky 3.10.7 (engine 4.8.11) and Steam client 1797911173.
Commands assume the bottle is called `Steam`. Problems with a single game are in [games](games).

## Start here

| What you see | Likely cause |
|---|---|
| "steamwebhelper is not responding", error `0x3008`, or a sign-in window that never loads | [Steam rejects its own window](#steam-rejects-its-own-window) |
| Nothing happens for 1 to 3 minutes after starting Steam | [Slow name lookup](#slow-name-lookup) |
| You are signed in, but the store or other pages keep loading | [Pages keep loading](#pages-keep-loading) |
| Steam goes offline, or an online game loses its login | [Steam signs you out](#steam-signs-you-out) |
| A game ignores the mouse in full screen | Run it in a window. Seen with [Star Trek Online](games/star-trek-online.md#the-first-screen-ignores-the-mouse). |
| Games are slower than expected | [Games run at low priority](#games-run-at-low-priority) |
| The first start is slow and your antivirus is busy | [Antivirus scanning](#antivirus-scanning) |

Wait at least 3 minutes before you decide that Steam is stuck. Restarting it early hides the real problem.

## Steam rejects its own window

**Cause.** A macOS 27.3 bug. When a network filter is active, macOS can report port 0 for a new local
connection. Steam uses that port to check that its window belongs to it. The check fails, so Steam refuses the
connection and the window never loads. Filters come with VPNs, firewalls and security tools. Microsoft Defender,
LuLu and VPN apps have been reported as triggers. See [WineHQ bug 60704](https://bugs.winehq.org/show_bug.cgi?id=60704).

**Check your Mac.** This does not need Wine or Steam:

```sh
perl -MSocket -MFcntl -e 'socket(L,2,1,0); bind(L,pack_sockaddr_in(0,inet_aton("127.0.0.1"))); listen(L,9); socket(C,2,1,0); fcntl(C,F_SETFL,O_NONBLOCK); connect(C,getsockname(L)); print((unpack_sockaddr_in(getsockname(C)))[0] ? "OK\n" : "AFFECTED\n")'
```

**Check Steam.** A number above 0 means Steam has rejected its own window:

```sh
cat ~/Library/Containers/com.franke.Whisky/Bottles/*/drive_c/Program*x86*/Steam/logs/transport_steamui.txt | grep -c 'Connection rejected'
```

**List active filters:**

```sh
systemextensionsctl list | grep 'activated enabled'
```

**Fix.** Either of these:

- If the filter is a VPN or firewall that you installed yourself, turn it off while you play. Do not turn off
  security software on a Mac that your employer or school manages.
- Keep the filter on and use [`src/loopback_port.c`](../src/loopback_port.c). It reserves the port before
  connecting, so macOS has a real one to report. It only touches connections inside your own Mac, and the filter
  still sees them. You need Apple's command line tools (`xcode-select --install`).

Quit Steam, then run this from a copy of this repository:

```sh
clang -O2 -arch x86_64 -arch arm64 -dynamiclib -o loopback_port.dylib src/loopback_port.c
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Steam')"
DYLD_INSERT_LIBRARIES="$PWD/loopback_port.dylib" wine64 'C:\Program Files (x86)\Steam\Steam.exe'
```

The fix only loads if nothing else is running in the bottle. Starting Steam from the Whisky app does not use it.

**Result here.** Without the fix, Steam rejected all 87 connections and the sign-in page never loaded. With it,
the connection was accepted and the page was created in both completed starts.

## Slow name lookup

**Cause.** Each time Wine starts, it looks up your Mac's own name in DNS. If no answer comes back, each lookup
takes 30 seconds or more, and there are several. Nothing uses the processor meanwhile, so it looks frozen.

**Check.** While it seems stuck, run this. If it prints a line with `dns_res_send`, this is the cause:

```sh
sample "$(pgrep -f wineboot.exe | head -1)" 1 2>/dev/null | grep -m1 dns_res_send
```

**Fix.** None yet. Wait: it continues by itself, after 1.5 to 3 minutes here. It does not happen on every start:
some took about 20 seconds.
Setting `RES_OPTIONS="timeout:1 attempts:1"` did not help. Why the lookups go unanswered is not known.

## Pages keep loading

**Cause.** Not proven. It happened once, right after the first sign-in. Steam's browser had no web connections
open, although the same pages loaded in under half a second outside Steam.

**Fix.** Quit Steam completely and start it again. Your sign-in is remembered. If you only want to install a
game, you can skip the store page by adding `steam://install/<app ID>` to the end of the command that starts Steam.

## Steam signs you out

**Cause.** The Mac version of Steam is open too. Here Steam signed the Windows version out 7 seconds after the Mac
version was started with the same account. The Windows version does not sign in again by itself.

**Check.** A number above 0 means that it has happened:

```sh
cat ~/Library/Containers/com.franke.Whisky/Bottles/*/drive_c/Program*x86*/Steam/logs/connection_log.txt | grep -c 'Session Replaced'
```

**Fix.** Quit the Mac version and keep it closed while you play. Then quit Windows Steam and start it again.

## Games run at low priority

**Cause.** If you start Steam from Terminal with `&` at the end, zsh gives it a lower priority. Every game inherits that, so
other apps get the processor first. zsh is the default shell on a Mac.

**Check.** Run this while the game is open. The number should be 0. 5 means low priority:

```sh
ps -axo nice=,command= | grep -i 'steam\.exe' | grep -v grep | awk '{print $1}' | sort -u
```

**Fix.** Quit Steam, run `unsetopt bg_nice` in the same Terminal window, and start Steam again. How much speed this gains has
not been measured yet.

## Antivirus scanning

**Cause.** Antivirus tools can scan each file when it is first opened, and Wine opens thousands. Here the first
open of an engine file took about 2 ms and the second 0.1 ms. Microsoft Defender used up to 2.6 processor cores
while Steam started.

**Fix.** Usually nothing: later starts are faster. Excluding the Whisky engine and bottle folders lowered the
load, but it **did not fix the sign-in window**, and excluded folders are no longer checked for malware.

## Things that did not fix the sign-in window

- Turning off graphics acceleration (`-cef-disable-gpu -cef-disable-gpu-compositing`)
- Clearing Steam's browser cache (`htmlcache`)
- Whisky's recommended Steam settings, which were already on
- Antivirus folder exclusions

Turning off msync was also tried, but that test was too short to prove anything.

## Reporting a problem

Open an issue with the game and its app ID, your macOS version, Mac model, Whisky version, the result of the checks above and any VPN,
firewall or antivirus you use. Steam's logs can contain your account name, IP address and login tickets, so remove
those first.
