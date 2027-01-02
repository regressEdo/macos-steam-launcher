# macOS Steam Launcher

An unofficial, open source way to play Windows-only [Steam](https://store.steampowered.com/) games on a Mac.

> **Status: in testing. There is no launcher to download yet.**
> You can already set it up [with an AI assistant](#set-it-up-now-with-an-ai-assistant), or by hand with the steps
> in [AGENTS.md](AGENTS.md).

## Games

| Game | Steam app ID | Result |
|---|---|---|
| [Star Trek Online](docs/games/star-trek-online.md) | 9900 | Runs in a window at a good speed, and sharp on a Retina screen after one change. Full screen does not work on a large monitor. |

No other game has been checked. You can try one by following the same steps with its app ID. Please open an issue to
say how it went.

What to expect before you download a game:

- **DirectX 10 and 11:** Whisky includes two translators for these, and Apple's toolkit adds a third. Star Trek Online runs on all
  three.
- **DirectX 12:** Whisky needs Apple's Game Porting Toolkit for this. You download it from Apple and import it in
  Whisky's settings, [step by step here](docs/troubleshooting.md#add-directx-12). A small test program works, but no
  DirectX 12 game has been tried yet.
- **Anti-cheat:** online games that use it often refuse to run outside Windows.

## Compatibility

| | |
|---|---|
| macOS | 27.3 |
| Mac | Apple Silicon |

This is the only setup being tested. Other macOS versions and Macs may work, but nobody has checked.

Windows games on Apple Silicon currently rely on Rosetta. Apple is reducing Rosetta in macOS 28 and
[has not said whether tools like this will keep working](https://bridgeplay.dev/guides/rosetta-after-macos-27).

If Steam does not start or its window stays empty, see [docs/troubleshooting.md](docs/troubleshooting.md).
macOS 27.3 has a bug that blocks Windows Steam on Macs with some VPNs, firewalls or antivirus tools, and this
repository has a fix for it.

## Set it up now with an AI assistant

Until the launcher exists, an AI assistant that can run commands on your Mac can do the setup. Put the store link of
your game in the first line and paste this:

```text
I want to play https://store.steampowered.com/app/9900/ on this Mac.
Clone https://github.com/regressEdo/macos-steam-launcher, read AGENTS.md and follow it.
Stop and ask me whenever it says that I have to do something.
```

You sign in to Steam and your games yourself.

## How it will work

The launcher will set up [Whisky](https://github.com/frankea/Whisky), a free app that runs Windows programs on a Mac,
and install the Windows version of Steam in it. All your games share that one Steam. You will need your own Steam
account, and about 5 GB of free space on top of the size of your games.

This repository contains no game files, and none of Steam, Whisky or Wine.

## Licence

[MIT](LICENSE). This is a fan project. It is not affiliated with or endorsed by Valve, Apple, the Whisky project or
the makers of any game. Trademarks belong to their owners.
