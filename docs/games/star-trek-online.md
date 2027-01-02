# Star Trek Online

Steam app ID 9900, [store page](https://store.steampowered.com/app/9900/Star_Trek_Online/). Windows only.

Tested on 2027-01-01 and 2027-01-02 on macOS 27.3 with Apple Silicon and Whisky 3.10.7.

**Result: runs in a window, and the game world loads.** Full screen does not work on a large monitor.

| Step | Result |
|---|---|
| Install from Steam | Works, but Steam only downloads 192 MB. The game's own launcher fetches the rest. |
| First-run setup (DirectX) | Works. Steam runs it by itself. |
| Launcher | Works. It updates itself and restarts once, which is normal. |
| Log in to the launcher and download | Works. About 22 GB. |
| Start the game with Engage | Works |
| Play in full screen | Does not work, [see below](#the-first-screen-ignores-the-mouse) |
| Play in a window | Works |
| Sharp picture on a Retina screen | Works after [one change](#the-picture-is-blurry-on-a-retina-screen) |
| Log in to the game's servers | Works, if you are [quick on the first screen](#connection-to-the-account-server-timed-out) |
| Reach the game world | Works |
| Speed | About 100 frames per second while playing. [Details](#speed) |

You need about 25 GB of free space for the game.

## The download looks stuck near the end

Leave it running. Here the launcher wrote nothing for almost 6 minutes at 22 GB, then finished by itself.

## The first screen ignores the mouse

**Cause.** The game starts in full screen and first shows a brightness screen. On a large monitor it drew a
picture half as wide and high as the screen, and clicks had no effect. Wine's log shows the picture being rebuilt about 70
times per second the whole time.

**Fix.** Run the game in a window. The picture then has the same size as the window, clicks work and the rebuilding
stops. Here the game changed to a window during its second start, and it is not known yet what triggered that. The
setting is `GfxSettings.Fullscreen` in `Star Trek Online/Live/localdata/Gameprefs.Pref`, inside the game's folder. 0 means
window.

## Connection to the account server timed out

**Cause.** The login begins while the brightness screen is still open, and it gives up after 3 minutes. Both failed
logins here ended 3 minutes after they began, with that screen open. Once it was closed, the game tried again and got in.

**Fix.** Click OK on the brightness screen straight away. You can change brightness later. If clicks do nothing, see the
section above.

To see why a login failed, look at the end of the newest `CLIENTSERVERCOMM` file in
`Star Trek Online/Live/logs/GameClient`, inside the game's folder. It contains IP addresses and your character's name, so
do not post it as it is.

## Speed

Measured while playing in a window on a 120 Hz screen, with the game's LOW preset, DXMT and normal priority, before the change for
Retina screens. Your speed depends on your Mac. To measure it, see [troubleshooting](../troubleshooting.md#measure-the-frame-rate).

- **About 108 frames per second.** The slowest 1% of frames took 24 ms or more, which shows as short hitches.
- **The processor is the limit.** The game's main thread was busy 88% of the time, almost all of it in translated Windows
  code. The graphics chip was 65% busy.
- DXMT preparing new effects did not cause the hitches. None of 54 slow frames came at such a moment.
- A second recording had 28 hitches in 70 seconds. In 8 of the 18 that could be examined, the game's main thread stood still
  for 8 ms or more, which happened in none of 1010 normal moments. Reading from disk explained only a few.
- When another app is in front, the game slows itself down to 5 frames per second. Do not measure then.

### Turn on V-sync

In the game's options, open the Display tab, set Monitor Vertical Sync to On and click Apply. The frames come more evenly and
the Mac has less to do:

| | Without | With V-sync |
|---|---|---|
| Frames drawn per second | 142 | 108 |
| Frames that a 120 Hz screen can show per second (estimate) | 107 | 108 |
| Frames in step with the screen | 23% | 98% |
| Graphics chip, used by the game | 65% | 51% |
| Processor power used by the game | 14.4 W | 11.6 W |

It does not remove the short hitches, and their cause is not known yet.

### Use DXMT

The game uses DirectX 11. Started from Steam it runs through DXVK, and DXVK's busiest thread used 86% of a processor core
here. DXMT's used 41%. The frame rate with DXVK was not measured, so the exact gain is not known.

Close the game, then run this. It puts DXMT's files next to the game and does not replace anything:

```sh
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Steam')"
cp -n "$HOME/Library/Application Support/com.franke.Whisky/Libraries/DXMT/x64/"{d3d11,d3d10core,dxgi}.dll "$WINEPREFIX/drive_c/Program Files (x86)/Steam/steamapps/common/Star Trek Online/Star Trek Online/Live/x64/"
```

To go back to DXVK, delete those three files.

This game does not need DirectX 12. If you have [added it](../troubleshooting.md#add-directx-12) for another one, the game keeps
DXMT, but its launcher needs the extra step described there.

The game's [licence](https://store.steampowered.com/eula/9900_eula_0) forbids using other software to modify the game.
These files stand in for parts of Windows and leave the game's own files alone, but no statement from the publisher about
this was found. Decide for yourself.

### Or use Apple's D3DMetal

If you have [imported Apple's toolkit](../troubleshooting.md#add-directx-12), deleting the three DXMT files moves the game to Apple's
translator. It ran for 28 minutes without a problem, and the Mac had less to do:

| | DXMT | D3DMetal |
|---|---|---|
| Frames per second | 91 | 103 |
| Short hitches per minute | 46 | 39 |
| Processor, where 100% is one core | 411% | 262% |
| Processor power used by the game | 11.6 W | 8.9 W |
| Graphics chip, used by the game | 51% | 58% |

Both with V-sync. The two sessions took place in different parts of the game, so this is **not a fair comparison yet**.

## The picture is blurry on a Retina screen

The game draws only a quarter of the pixels of a Retina screen, and macOS enlarges the result. The **resolution scale** in the
options, on the Display tab, works, but only inside that small picture. That is why it seemed to change nothing here.

**Fix.**

1. Follow [these steps](../troubleshooting.md#a-game-looks-blurry-on-a-retina-screen). The program is `GameClient.exe`.
2. The window now opens half as wide and high. Before you start the game, double the values of `GfxSettings.Windowedwidth`,
   `Windowedheight`, `Screenxpos` and `Screenypos` in `Star Trek Online/Live/localdata/Gameprefs.Pref`, inside the game's folder.
3. The interface is half as big too. In the options, open the Basic tab and raise
   [Interface Scale](https://steamcommunity.com/app/9900/discussions/0/864969953544708602).
4. If the game is too slow, lower the resolution scale on the Display tab. At 0.5 the game draws its world with as many pixels as
   before the change, while the interface stays sharp.

With a scale of 0.83 to 0.9, 8x MSAA and Apple's D3DMetal the game ran at about 100 frames per second. The graphics chip was then 89%
busy, so 1 will be slower. This was a short test of 37 seconds.

The scale was checked in screenshots: an enlarged picture has a regular pattern that shows how far it was enlarged. It matched
the setting exactly, at 0.83 and at 0.9.

**Fullscreen resolution is greyed out.** That is normal while the display mode is Windowed. The resolution is then the size of the
window, and the resolution scale is the setting to change.
