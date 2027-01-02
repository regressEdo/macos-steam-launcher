# Troubleshooting

Problems found while getting Windows Steam to run in Whisky on macOS 27.3, and how to check for each one.

Tested with macOS 27.3 on Apple Silicon, Whisky 3.10.7 (engine 4.8.11) and Steam client 1797911173.
Commands assume the bottle is called `Steam`. Problems with a single game are in [games](games).

## Start here

| What you see | Likely cause |
|---|---|
| "steamwebhelper is not responding", error `0x3008`, or a sign-in window that never loads | [Steam rejects its own window](#steam-rejects-its-own-window) |
| Nothing happens for 1 to 3 minutes after starting Steam | [Slow name lookup](#slow-name-lookup) |
| You are signed in, but the store or other pages keep loading | [Pages keep loading](#pages-keep-loading) |
| Steam goes offline, or an online game loses its login | [Steam signs you out](#steam-signs-you-out) |
| A game ignores the mouse in full screen | Run it in a window. Seen with [Star Trek Online](games/star-trek-online.md#the-first-screen-ignores-the-mouse). |
| Games are slower than expected | [Measure the frame rate](#measure-the-frame-rate), then check for [DXVK](#games-run-on-dxvk) and [low priority](#games-run-at-low-priority) |
| A game looks blurry on a Retina screen | [It only gets a quarter of the pixels](#a-game-looks-blurry-on-a-retina-screen) |
| Game Mode does not turn on | [macOS does not see a game](#game-mode-does-not-turn-on) |
| Steam or the game closes without an error | [Whisky was closed](#steam-and-the-game-close-by-themselves) |
| A game asks for DirectX 12 | [Add DirectX 12](#add-directx-12) |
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

The fix only loads if nothing else is running in the bottle. Starting Steam from the Whisky app does not use it, and neither does
clicking a game in its Library.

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

**Fix.** Quit Steam, run `unsetopt bg_nice` in the same Terminal window, and start Steam again. With little else running
it made no clear difference here: the game's threads waited slightly less for a free core. The frame rate was not compared.

## Games run on DXVK

**Cause.** Whisky recommends DXMT for DirectX 11 games, but only sets it up when it starts the game itself. If Steam starts the
game, it falls back to DXVK. In Star Trek Online, DXVK's busiest thread used twice as much processor time as DXMT's.

**Check.** Look for `d3d11.dll` next to the game's program file. If it is not there, the game uses DXVK.

**Fix.** Copy DXMT's files there. [Star Trek Online's page](games/star-trek-online.md#use-dxmt) has the command. For another game,
change the folder at the end. DXMT was slower in part of
[one benchmark](https://xenospectrum.com/en/fx-steam-launcher-steamos-mac-silicon-graphics-pipeline/), so measure both.

## Steam and the game close by themselves

Quitting Whisky also ends everything that runs in its bottles, and closing its window quits it. Steam's logs then just stop,
without an error. Keep Whisky closed while you play, or open its settings and turn off **Terminate Wine processes when Whisky
closes**. Found in Whisky's source code, and the Mac's log showed it here: Steam ended in the same seconds as Whisky.

## Add DirectX 12

Only games that ask for DirectX 12 need this. Tested with Game Porting Toolkit 4.0 beta 4 and a small test program. No
DirectX 12 game has been tried yet.

1. Close your games and Windows Steam.
2. Sign in to [Apple's download page](https://developer.apple.com/download/all/?q=game%20porting%20toolkit) with your Apple
   Account and download the Game Porting Toolkit. You do not need to open the file.
3. In Whisky, press Command and comma to open the settings. Scroll down to Game Porting Toolkit, click **Import from Game
   Porting Toolkit…** and choose the `.dmg` file. Beta 4 needs Whisky 3.10.6 or newer.
4. Let Whisky prepare the bottle. This does not start Steam. It gives Steam its own copy of a file that the toolkit replaces,
   because Steam's window cannot work with Apple's version, according to Whisky's source code.

```sh
/Applications/Whisky.app/Contents/Resources/WhiskyCmd run 'Steam' 'C:\Program Files (x86)\Steam\Steam.exe' --command > /dev/null
```

If the game has its own launcher with a `libcef.dll` next to it, as Star Trek Online does, the same applies to that launcher. It
is built on Chromium like Steam's window, but Whisky does not recognise it. Copy Steam's settings to it, with the name of the
launcher's program in place of `Star Trek Online.exe`:

```sh
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Steam')"
wine64 reg copy 'HKCU\Software\Wine\AppDefaults\steamwebhelper.exe\DllOverrides' 'HKCU\Software\Wine\AppDefaults\Star Trek Online.exe\DllOverrides' /s /f
```

**Done when** this prints `ready`. Wait 10 seconds so that Wine can stop, then start Steam as usual.

```sh
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Steam')"; [ -n "$CX_APPLEGPTK_LIBD3DSHARED_PATH" ] && ! head -c 128 "$WINEPREFIX/drive_c/windows/system32/dxgi.dll" | grep -aq 'Wine builtin DLL' && echo ready
```

The test program filled a picture with one colour through DirectX 12 and read it back. That worked before the import too, but
with Wine's own translator, which offers games much less:

| | Before | After |
|---|---|---|
| Highest feature level | 11_0 | 12_2 |
| Highest shader model | 6.0 | 6.8 |

DirectX 11 games then also use Apple's translator, called D3DMetal, instead of DXVK. Games with DXMT's files next to them keep
DXMT. Both were checked with a small test program.

## Measure the frame rate

Apple's Metal overlay can show it and write it to a log. Quit Steam, then use the start command from
[AGENTS.md](../AGENTS.md#6-start-steam-and-install-the-game) with `MTL_HUD_ENABLED=1 MTL_HUD_LOG_ENABLED=1` added at the start of
its last line. The overlay then appears in the windows of Steam and its games.

Do not use it for Steam together with [full resolution](#a-game-looks-blurry-on-a-retina-screen). Steam's window stayed black when
both were on and the overlay had been moved to the left with `MTL_HUD_ALIGNMENT`. The overlay had crashed the program that draws the
window, and the log said `MTLTextureDescriptor has width (38400) greater than the maximum allowed size of 32768`. In the game itself
the overlay kept working.

Play for a minute, then run this. It reads roughly the last minute, and may list Steam's own windows too:

```sh
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Steam')"
grep 'metal-HUD: ' "$WINEPREFIX/steam-start.log" | tail -60 | awk -F'metal-HUD: ' '{p=$1; sub(/.*wine\[/,"",p); sub(/:.*/,"",p); n=split($2,v,","); for(i=4;i<=n;i+=2){t[p]+=v[i]; c[p]++}} END {for(p in t) if(t[p]) printf "process %s: %.0f frames per second\n", p, c[p]*1000/t[p]}'
```

## A game looks blurry on a Retina screen

**Cause.** Wine tells a game that a Retina screen is half as wide and half as high as it really is. macOS then enlarges every
pixel of the game to 2x2 pixels of the screen. A resolution scale inside the game cannot make up for that.

**Check.** Take a screenshot and zoom in on small text in the game. If it is made of 2x2 blocks, this is the cause.

**Fix.** Quit the game and Windows Steam, then run this. In the first line, put the name of your game's program:

```sh
GAME=GameClient.exe
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Steam')"
wine64 reg add 'HKCU\Software\Wine\Mac Driver' /v RetinaMode /t REG_SZ /d y /f
wine64 reg add 'HKCU\Control Panel\Desktop' /v LogPixels /t REG_DWORD /d 192 /f
wine64 reg add 'HKLM\Software\Microsoft\Windows NT\CurrentVersion\Image File Execution Options\'"$GAME" /v dpiAwareness /t REG_DWORD /d 2 /f
wineserver -w
```

The last line waits until Wine has stopped, which took 45 seconds here. Then start Steam as usual.

The first setting gives the bottle all pixels of the screen, the second makes Steam draw itself at 200% so that it keeps its
size, and the third stops Wine from enlarging the game. This is what a test window with one-pixel lines showed, with DXMT and
with Apple's D3DMetal:

| Settings | One pixel of the game covers |
|---|---|
| None | 2x2 pixels of the screen |
| Retina mode | 1 pixel, but programs that do not adapt become half as big |
| Retina mode and 192 DPI | 2x2 pixels, no gain |
| All three | 1 pixel |

What changes:

- **The game gets slower**, because it draws four times as many pixels. Lower its resolution scale or its antialiasing.
- **Its window and interface are half as big at first.** Change both in the game.
- **It counts for all screens.** On one that is not Retina, the game then draws four times as many pixels as the screen shows, so
  it gets slower there without looking better.

To undo it, quit the game and Steam, then run this and start Steam again:

```sh
GAME=GameClient.exe
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Steam')"
wine64 reg add 'HKCU\Software\Wine\Mac Driver' /v RetinaMode /t REG_SZ /d n /f
wine64 reg add 'HKCU\Control Panel\Desktop' /v LogPixels /t REG_DWORD /d 96 /f
wine64 reg delete 'HKLM\Software\Microsoft\Windows NT\CurrentVersion\Image File Execution Options\'"$GAME" /v dpiAwareness /f
wineserver -w
```

## Game Mode does not turn on

**Cause.** macOS turns it on for [full-screen apps](https://support.apple.com/en-us/105118) that it knows are games. It sees a
Windows game only as a program called `wine`, without any app details.

**Check.** Run this while the game is open. `NULL` means that macOS has no app details:

```sh
lsappinfo list | grep -A1 '"wine"' | grep bundleID
```

**Fix.** None tested yet. A CrossOver user [suggests](https://www.codeweavers.com/support/forums/general?t=27&msg=361553) forcing
it for the whole Mac with `gamepolicyctl game-mode set on`, which comes with Xcode, and switching it back after playing. CrossOver
users report mixed results, so do not expect much.

## Antivirus scanning

**Cause.** Antivirus tools can scan each file when it is first opened, and Wine opens thousands. Here the first
open of an engine file took about 2 ms and the second 0.1 ms. An antivirus used up to 2.6 processor cores while Steam
started.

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
