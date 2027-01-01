# Instructions for AI assistants

Goal: get Star Trek Online running on this Mac through Whisky and Windows Steam. There is no installer yet, so
you run the steps. Do them in order. Run each "Done when" check first and skip the step if it already passes.

Each block works on its own in bash or zsh, from the root of this repository.

## Rules

- **Never ask for or type the user's passwords.** They sign in to Steam and to the game themselves.
- **Never turn off or work around security software**, such as an antivirus, a firewall or a company VPN.
- **Wait at least 3 minutes before you call a start stuck.** Wine can sit idle that long, then continue.
  Restarting early hides the real problem.
- **Do not stop Wine while Steam or the game is downloading.**
- You probably cannot see the windows. Ask the user for a screenshot instead of guessing.
- Steam's logs contain account names, Steam IDs and IP addresses. Do not post them anywhere.
- Report what you checked. Whether the game itself runs is recorded in [docs/test-notes.md](docs/test-notes.md).

## 1. Check the Mac

```sh
sw_vers -productVersion; uname -m; df -h /System/Volumes/Data | tail -1; command -v brew; xcode-select -p
```

**Done when:** it prints `arm64`, at least 30 GB is free, and the last two commands each print a path. Only macOS
27.3 is tested. Tell the user if theirs differs, then continue. If `brew` is missing, ask them to install it from
https://brew.sh. If `xcode-select` fails, ask them to run `xcode-select --install`.

## 2. Install Whisky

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

## 3. Create the bottle and install Steam

```sh
W=/Applications/Whisky.app/Contents/Resources/WhiskyCmd
"$W" list | grep -q 'Star Trek Online' || "$W" create 'Star Trek Online'
D=$(mktemp -d) && curl -fsSL -o "$D/SteamSetup.exe" https://cdn.cloudflare.steamstatic.com/client/installer/SteamSetup.exe
"$W" run 'Star Trek Online' "$D/SteamSetup.exe" /S
```

**Done when** this prints `installed`:

```sh
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Star Trek Online')"; [ -f "$WINEPREFIX/drive_c/Program Files (x86)/Steam/Steam.exe" ] && echo installed
```

## 4. Check for the macOS port bug

```sh
perl -MSocket -MFcntl -e 'socket(L,2,1,0); bind(L,pack_sockaddr_in(0,inet_aton("127.0.0.1"))); listen(L,9); socket(C,2,1,0); fcntl(C,F_SETFL,O_NONBLOCK); connect(C,getsockname(L)); print((unpack_sockaddr_in(getsockname(C)))[0] ? "OK\n" : "AFFECTED\n")'
```

If it prints `AFFECTED`, build the fix. [docs/troubleshooting.md](docs/troubleshooting.md#steam-rejects-its-own-window)
explains what it does.

```sh
clang -O2 -arch x86_64 -arch arm64 -dynamiclib -o loopback_port.dylib src/loopback_port.c
```

**Done when:** it printed `OK`, or `loopback_port.dylib` exists.

## 5. Start Steam

Ask the user to quit the Mac version of Steam first, because the two look alike. If step 4 printed `OK`, leave out
`DYLD_INSERT_LIBRARIES="$PWD/loopback_port.dylib"`.

```sh
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Star Trek Online')"
DYLD_INSERT_LIBRARIES="$PWD/loopback_port.dylib" wine64 'C:\Program Files (x86)\Steam\Steam.exe' steam://install/9900 > "$WINEPREFIX/steam-start.log" 2>&1 < /dev/null & disown
```

- Do not put `nohup`, `env` or another system program in front of `wine64`. macOS then drops the fix silently.
- The fix only loads if no other Wine program is running in the bottle. Starting Steam from the Whisky app does not
  load it.
- If Steam closes when your command ends, your tool stops background programs. Ask the user to run the block in
  Terminal.

Then ask the user to sign in and accept the install prompt for Star Trek Online.

**Done when** the first number is above 0 (signed in) and the second does not grow (Steam rejecting its own window):

```sh
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Star Trek Online')"; L="$WINEPREFIX/drive_c/Program Files (x86)/Steam/logs"; grep -c 'Logged On' "$L/connection_log.txt"; grep -c 'Connection rejected' "$L/transport_steamui.txt"
```

## 6. Download and start the game

Steam only fetches about 200 MB. The game's launcher downloads the rest, about 22 GB. Ask the user to:

1. Press Play in Steam. The launcher updates and restarts itself once, which is normal.
2. Log in and wait for the download.
3. Press Engage.

**Done when** this prints a number above 0 and the user confirms that they see the game:

```sh
ps -axo command= | grep -c '[G]ameClient.exe'
```

## If something fails

Look it up in [docs/troubleshooting.md](docs/troubleshooting.md). It also lists what has already been tried without
success. If you find a new problem or fix, add it there, with how you checked it.
