# STO macOS Installer

An unofficial, open source installer for playing
[Star Trek Online](https://store.steampowered.com/app/9900/Star_Trek_Online/) on a Mac.
The game only ships for Windows.

> **Status: in testing. There is no installer to download yet.**
> The approach is being tried by hand first. Progress is in [docs/test-notes.md](docs/test-notes.md).

## Compatibility

| | |
|---|---|
| macOS | 27.3 |
| Mac | Apple Silicon (M5 Pro) |

This is the only setup being tested. Other macOS versions and Macs may work, but nobody has checked.

Windows games on Apple Silicon currently rely on Rosetta. Apple is reducing Rosetta in macOS 28 and
[has not said whether tools like this will keep working](https://bridgeplay.dev/guides/rosetta-after-macos-27).

If Steam does not start or its window stays empty, see [docs/troubleshooting.md](docs/troubleshooting.md).
macOS 27.3 has a bug that blocks Steam on Macs with some VPNs, firewalls or antivirus tools, and this
repository has a fix for it.

## How it will work

The installer will set up [Whisky](https://github.com/frankea/Whisky), a free app that runs Windows
programs on a Mac, then install the Windows version of Steam and the game inside it. You will need your
own Steam account and about 25 GB of free space.

This repository contains no game files, and none of Steam, Whisky or Wine.

## Licence

[MIT](LICENSE). This is a fan project. It is not affiliated with or endorsed by the makers of
Star Trek Online, Valve, Apple or the Whisky project. Trademarks belong to their owners.
