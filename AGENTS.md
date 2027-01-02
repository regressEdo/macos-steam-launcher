# Instructions for AI assistants

Goal: get a Windows-only Steam game running on this Mac through Whisky and Windows Steam. There is no launcher yet,
so you run the steps. Do them in order. Run each "Done when" check first and skip the step if it already passes.

Each block works on its own in bash or zsh, from the root of this repository. Where a block starts with `APP=9900`,
replace 9900 (Star Trek Online) with the app ID of the user's game.

## Rules

- **Never ask for or type the user's passwords.** They sign in to Steam and to their games themselves.
- **Never turn off or work around security software**, such as an antivirus, a firewall or a company VPN.
- **Wait at least 3 minutes before you call a start stuck.** Wine can sit idle that long, then continue.
  Restarting early hides the real problem.
- **Do not stop Wine while Steam or a game is downloading.**
- You probably cannot see the windows. Ask the user for a screenshot instead of guessing.
- Steam's logs contain account names, Steam IDs, IP addresses and login tickets. Do not post them anywhere.
- Report what you checked. Only the games in [docs/games](docs/games) have been tried, so do not promise that another
  one works.

## 1. Pick the game

Ask the user for the game's Steam store link. The number after `/app/` is its app ID. If the game has a page in
[docs/games](docs/games), read that first. Then look the game up:

```sh
APP=9900
J="$(mktemp -d)/game.json"; curl -fsS -o "$J" "https://store.steampowered.com/api/appdetails?appids=$APP&filters=basic,platforms"; for k in name platforms.mac; do plutil -extract "$APP.data.$k" raw -o - "$J"; done
```

**Done when:** it prints the name of the user's game, then `false`. If it prints `true`, the game has a Mac version, so
suggest that first. Warn the user before they download if the store page asks for DirectX 12 or mentions anti-cheat.
The [README](README.md#games) says why. For DirectX 12, do [these steps](docs/troubleshooting.md#add-directx-12) after step 4.

## 2. Check the Mac

```sh
sw_vers -productVersion; uname -m; df -h /System/Volumes/Data | tail -1; command -v brew; xcode-select -p
```

**Done when:** it prints `arm64`, the last two commands each print a path, and the free space is at least 5 GB more
than the game needs. The store page lists the game's size. Only macOS 27.3 is tested. Tell the user if theirs differs,
then continue. If `brew` is missing, ask them to install it from https://brew.sh. If `xcode-select` fails, ask them to
run `xcode-select --install`.

## 3. Install Whisky

Use the full name. Plain `brew install whisky` installs an old, abandoned version.

```sh
brew tap frankea/whisky && brew install --cask frankea/whisky/whisky
open -a Whisky
```

Opening the app downloads the Wine engine, about 480 MB. `whisky install` does nothing, so do not use it.

**Done when** this prints `ready`. Repeat it until it does:

```sh
E="$HOME/Library/Application Support/com.franke.Whisky"; [ -x "$E/Libraries/Wine/bin/wine64" ] && [ -z "$(find "$E" -maxdepth 1 -name '.runtime-staging-*')" ] && echo ready
```

## 4. Create the bottle and install Steam

A bottle is Whisky's name for a separate Windows folder. All games share one bottle called `Steam`, so the user signs
in to Steam once.

```sh
W=/Applications/Whisky.app/Contents/Resources/WhiskyCmd
"$W" list | grep -q '| Steam ' || "$W" create 'Steam'
D=$(mktemp -d) && curl -fsSL -o "$D/SteamSetup.exe" https://cdn.cloudflare.steamstatic.com/client/installer/SteamSetup.exe
"$W" run 'Steam' "$D/SteamSetup.exe" /S
```

**Done when** this prints `installed`:

```sh
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Steam')"; [ -f "$WINEPREFIX/drive_c/Program Files (x86)/Steam/Steam.exe" ] && echo installed
```

## 5. Check for the macOS port bug

```sh
perl -MSocket -MFcntl -e 'socket(L,2,1,0); bind(L,pack_sockaddr_in(0,inet_aton("127.0.0.1"))); listen(L,9); socket(C,2,1,0); fcntl(C,F_SETFL,O_NONBLOCK); connect(C,getsockname(L)); print((unpack_sockaddr_in(getsockname(C)))[0] ? "OK\n" : "AFFECTED\n")'
```

If it prints `AFFECTED`, build the fix. [docs/troubleshooting.md](docs/troubleshooting.md#steam-rejects-its-own-window)
explains what it does.

```sh
clang -O2 -arch x86_64 -arch arm64 -dynamiclib -o loopback_port.dylib src/loopback_port.c
```

**Done when:** it printed `OK`, or `loopback_port.dylib` exists.

## 6. Start Steam and install the game

Ask the user to quit the Mac version of Steam and keep it closed. If both run, Steam signs the Windows version out. If
step 5 printed `OK`, leave out `DYLD_INSERT_LIBRARIES="$PWD/loopback_port.dylib"`.

```sh
APP=9900
[ -n "$ZSH_VERSION" ] && unsetopt bg_nice
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Steam')"
DYLD_INSERT_LIBRARIES="$PWD/loopback_port.dylib" wine64 'C:\Program Files (x86)\Steam\Steam.exe' "steam://install/$APP" > "$WINEPREFIX/steam-start.log" 2>&1 < /dev/null & disown
```

- Keep the `bg_nice` line. Without it, zsh starts Steam at a low priority, and every game inherits that.
- Do not put `nohup`, `env` or another system program in front of `wine64`. macOS then drops the fix silently.
- The fix only loads if no other Wine program is running in the bottle. Starting Steam or a game from the Whisky
  app does not load it.
- Quit Whisky before you start Steam. Quitting it later also closes Steam and the game.
- If Steam closes when your command ends, your tool stops background programs. Ask the user to run the block in
  Terminal.

Ask the user to sign in and accept the install prompt.

**Done when** the first number is above 0 (signed in), the second does not grow (Steam rejecting its own window), and
the game is in the list:

```sh
W=/Applications/Whisky.app/Contents/Resources/WhiskyCmd; eval "$("$W" shellenv 'Steam')"; L="$WINEPREFIX/drive_c/Program Files (x86)/Steam/logs"; grep -c 'Logged On' "$L/connection_log.txt"; grep -c 'Connection rejected' "$L/transport_steamui.txt"; "$W" games 'Steam'
```

## 7. Start the game

Ask the user to press Play in Steam once the download is finished. Some games then open a launcher of their own, which
can ask for another login and download more. If a game ignores the mouse in full screen, ask the user to run it in a
window. If the game's page in [docs/games](docs/games) has a DXMT step, do it after the download and before the game starts.
On a Retina screen the game looks blurry at first. Once it runs, offer the user
[the fix](docs/troubleshooting.md#a-game-looks-blurry-on-a-retina-screen) and say that it makes the game slower.

**Done when** the user confirms that they see the game. This shows what Steam last saw: `adding` means that the game
started, `no longer tracking` that it closed.

```sh
APP=9900
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Steam')"; grep -oE "AppID $APP (adding|no longer tracking) PID [0-9]+" "$WINEPREFIX/drive_c/Program Files (x86)/Steam/logs/gameprocess_log.txt" | tail -1
```

To play again later, quit Windows Steam and run the block from step 6 with `steam://rungameid/$APP` in place of
`steam://install/$APP`. That opens the game directly.

## If something fails

Look it up in [docs/troubleshooting.md](docs/troubleshooting.md). It also lists what has already been tried without
success. If you find a new problem or fix, add it there, with how you checked it. Notes about one game go in
[docs/games](docs/games), in the same form as the existing page, with a line in the README's table.
