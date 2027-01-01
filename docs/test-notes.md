# Test notes

What was checked while setting up Whisky and Windows Steam by hand, before any launcher is written.
Each game has its own notes in [games](games).

Started 2027-01-01 on macOS 27.3, Apple M5 Pro, 48 GB memory.
Whisky 3.10.7 from the `frankea/whisky` Homebrew tap.

| Step | Result |
|---|---|
| Install Whisky with Homebrew | Works. The app is notarized by Apple. |
| Install the Wine engine | Works, by opening Whisky once. No clicks were needed. |
| Create a bottle from the command line | Works |
| Install Windows Steam silently | Works, with `SteamSetup.exe /S`. Took 41 seconds. |
| Steam updates itself and starts | Works. Its interface processes stay running and it reaches Steam's servers. |
| Steam's sign-in page loads | Only with the fix in [`src/loopback_port.c`](../src/loopback_port.c) on this Mac. See [troubleshooting](troubleshooting.md#steam-rejects-its-own-window). |
| Sign in to Steam | Works, and the sign-in is remembered after a restart |
| Start a game directly with `steam://rungameid/<app ID>` | Works. Steam was signed in after 20 seconds and the game's launcher was open after 25. |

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
  games fall back to DXVK. The launcher should start games through `launch`, or copy the files itself.
- zsh starts background programs at a low priority (nice 5), and games inherit it from Steam. bash does not.
- Wine can take up to 3 minutes to start because of a slow name lookup. The launcher has to say so, or people
  will think it has frozen and restart it.
- Steam writes the full command line of each game to `gameprocess_log.txt`. For Star Trek Online that includes a login
  ticket, so the launcher must never collect Steam's logs without cleaning them.
