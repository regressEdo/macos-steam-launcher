# Test notes

Manual test of Star Trek Online through Whisky, before any installer is written.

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
| Install the game from Steam | Works, but Steam only downloads 192 MB. The launcher has to fetch the rest. |
| First-run setup (DirectX) | Works. Steam runs it by itself. |
| Launcher starts | Works |
| Launcher accepts a login and downloads the game | In progress |
| Reach the game world | Not tested |

## Findings for the installer

- `whisky install` does nothing in 3.10.7. The engine is only downloaded when the app is opened, so the
  installer has to open the app and wait.
- The command line tool is inside the app at `Whisky.app/Contents/Resources/WhiskyCmd`, so it can be used
  without the "Install Whisky CLI..." menu item.
- Homebrew's own `wine-stable` package was disabled on 2026-09-01 because it fails Apple's Gatekeeper
  check, so it is not an option.
- Bottles are stored in `~/Library/Containers/com.franke.Whisky/Bottles/<id>`.
- Starting `Steam.exe` with `steam://install/9900` opens the game's install prompt after sign-in, so
  users do not need the store page.
- macOS 27.3 can break Steam when a network filter is active. The installer should run the check from the
  troubleshooting guide and load the fix only on Macs that need it.
- The fix has to be loaded when Wine starts, so the installer needs its own way to launch Steam. Starting
  Steam from the Whisky app does not load it.
- Wine can take up to 3 minutes to start because of a slow name lookup. The installer has to say so, or people
  will think it has frozen and restart it.
