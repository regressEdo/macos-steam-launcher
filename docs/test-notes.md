# Test notes

Manual test of Star Trek Online through Whisky, before any installer is written.

Started 2027-01-01 on macOS 27.3, Apple M5 Pro, 48 GB memory.
Whisky 3.10.7 from the `frankea/whisky` Homebrew tap.

| Step | Result |
|---|---|
| Install Whisky with Homebrew | Works. The app is notarized by Apple. |
| Install the Wine engine | Works, by opening Whisky once. No clicks were needed. |
| Create a bottle from the command line | Works |
| Install Windows Steam silently | In progress |
| Sign in to Steam | Not tested |
| Install the game | Not tested |
| Launcher opens and accepts a login | Not tested |
| Reach the game world | Not tested |

## Findings for the installer

- `whisky install` does nothing in 3.10.7. The engine is only downloaded when the app is opened, so the
  installer has to open the app and wait.
- The command line tool is inside the app at `Whisky.app/Contents/Resources/WhiskyCmd`, so it can be used
  without the "Install Whisky CLI..." menu item.
- Homebrew's own `wine-stable` package was disabled on 2026-09-01 because it fails Apple's Gatekeeper
  check, so it is not an option.
