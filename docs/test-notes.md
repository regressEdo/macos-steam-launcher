# Test notes

What was checked while setting up Whisky and Windows Steam by hand, before any launcher is written.
Each game has its own notes in [games](games).

Started 2027-01-01 on macOS 27.3 with Apple Silicon.
Whisky 3.10.7 from the `frankea/whisky` Homebrew tap.

| Step | Result |
|---|---|
| Install Whisky with Homebrew | Works. The app is notarized by Apple. |
| Install the Wine engine | Works, by opening Whisky once. No clicks were needed. |
| Create a bottle from the command line | Works |
| Install Windows Steam silently | Works, with `SteamSetup.exe /S`. Took 41 seconds. |
| Steam updates itself and starts | Works. Its interface processes stay running and it reaches Steam's servers. |
| Steam's sign-in page loads | Only with the fix in [`src/loopback_port.c`](../src/loopback_port.c) if macOS has the port bug. See [troubleshooting](troubleshooting.md#steam-rejects-its-own-window). |
| Sign in to Steam | Works, and the sign-in is remembered after a restart |
| Start a game directly with `steam://rungameid/<app ID>` | Works. Steam was signed in after 20 to 52 seconds, and the game's launcher opened about 5 seconds later. |
| Import Apple's Game Porting Toolkit 4.0 beta 4 | Works. A test program then gets DirectX 12 with feature level 12_2. See [Add DirectX 12](troubleshooting.md#add-directx-12). |

## Findings for the launcher

- `whisky install` does nothing in 3.10.7. The engine is only downloaded when the app is opened, so the
  launcher has to open the app and wait.
- The command line tool is inside the app at `Whisky.app/Contents/Resources/WhiskyCmd`, so it can be used
  without the "Install Whisky CLI..." menu item.
- That tool can also list the Steam games in a bottle (`games`), start one (`launch`) and make a Mac app icon for a
  Windows program (`shortcut`). Only `games` has been tried here.
- Homebrew's own `wine-stable` package was disabled on 2026-09-01 because it fails Apple's Gatekeeper
  check, so it is not an option.
- Bottles are stored in `~/Library/Containers/com.franke.Whisky/Bottles/<id>`.
- Whisky, its engine and a bottle with Steam take about 4.3 GB without any games.
- Steam's store says whether a game has a Mac version, without a login:
  `https://store.steampowered.com/api/appdetails?appids=<app ID>&filters=basic,platforms`.
- Starting `Steam.exe` with `steam://install/<app ID>` opens the game's install prompt after sign-in, so
  users do not need the store page.
- macOS 27.3 can break Steam when a network filter is active. The launcher should run the check from the
  troubleshooting guide and load the fix only on Macs that need it.
- The fix has to be loaded when Wine starts. Starting Steam from the Whisky app does not load it by default.
- Whisky keeps DXVK for Steam's own windows and recommends DXMT for DirectX 11 games. Its source shows that `launch` copies
  DXMT's `d3d11.dll`, `d3d10core.dll` and `dxgi.dll` next to the game's program. Starting Steam directly skips that, so
  games fall back to DXVK. The launcher should start games through `launch`, or copy the files itself. Copying them by hand
  works with Star Trek Online.
- `whisky run <bottle> <program> --command` prepares a bottle and only prints the start command. A launcher that starts Wine
  itself has to call it first. Otherwise Steam's window gets the wrong graphics files once Apple's toolkit is imported.
- Once Apple's toolkit is imported, a game's Chromium launcher needs DXVK settings of its own. Whisky writes them for Electron
  and NW.js programs, but not for Star Trek Online's launcher, which only has a `libcef.dll`.
- Clicking a game in Whisky's Library starts it at once, without the port fix. Without Apple's toolkit it also switches the
  bottle to DXVK. Importing the toolkit switched it back.
- Quitting Whisky ends Steam and the game, unless the user changes a setting (`killOnTerminate`). The launcher should not leave
  Whisky open.
- zsh starts background programs at a low priority (nice 5), and games inherit it from Steam. bash does not.
- Wine can take up to 3 minutes to start because of a slow name lookup. The launcher has to say so, or people
  will think it has frozen and restart it.
- Steam writes the full command line of each game to `gameprocess_log.txt`. For Star Trek Online that includes a login
  ticket, so the launcher must never collect Steam's logs without cleaning them.
- macOS sees a Windows game as a program called `wine` without app details, so it cannot turn on Game Mode. Starting Wine from
  an app that is marked as a game might help. Not tested, and a developer of a Java game
  [could not get that to work](https://www.developer.apple.com/forums/thread/787702).
- Frames can come in pairs: two within 5 ms, then none for about 15 ms, so the screen shows fewer than the counter says. In
  Star Trek Online that was half of the frames while standing still and 12% while playing. Turning on V-sync in the game
  fixed it. DXMT also has an option, `d3d11.preferredMaxFrameRate`, which is set through `DXMT_CONFIG`. Not tested.
- On a Retina screen, Wine draws a window at half the sharpness in each direction and macOS enlarges it. Three registry values
  [fix that](troubleshooting.md#a-game-looks-blurry-on-a-retina-screen). The launcher should offer this for each game and not turn it
  on by itself, because it makes the game slower. DXMT can also enlarge the picture itself (`d3d11.metalSpatialUpscaleFactor`),
  which should cost less. Not tested.
- Wine reads its Retina setting only for the whole bottle. Whether a program adapts to high DPI can be set for each program, with
  `dpiAwareness` under `Image File Execution Options`. The compatibility setting `HIGHDPIAWARE` had no effect.
- Apple's D3DMetal tells games that the Mac has an NVIDIA card while MetalFX is on in Whisky, which is the default, and an AMD card
  while it is off. Star Trek Online ran with the NVIDIA one.
- A terminal that is allowed to record the screen can take a picture of one Wine window, even behind others:
  `screencapture -x -o -l<window number> picture.png`. This is how the sharpness was checked.
