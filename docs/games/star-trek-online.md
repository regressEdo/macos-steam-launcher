# Star Trek Online

Steam app ID 9900, [store page](https://store.steampowered.com/app/9900/Star_Trek_Online/). Windows only.

Tested 2027-01-01 on macOS 27.3, Apple M5 Pro, 48 GB memory, Whisky 3.10.7.

**Result: runs in a window, and the game world loads.** Full screen does not work on a large monitor.

| Step | Result |
|---|---|
| Install from Steam | Works, but Steam only downloads 192 MB. The game's own launcher fetches the rest. |
| First-run setup (DirectX) | Works. Steam runs it by itself. |
| Launcher | Works. It updates itself and restarts once, which is normal. |
| Log in to the launcher and download | Works. 22 GB in about 17 minutes. |
| Start the game with Engage | Works |
| Play in full screen | Does not work, [see below](#the-first-screen-ignores-the-mouse) |
| Play in a window | Works |
| Log in to the game's servers | Works, if you are [quick on the first screen](#connection-to-the-account-server-timed-out) |
| Reach the game world | Works |
| Speed | About 108 frames per second while playing. [Details](#speed) |

You need about 25 GB of free space for the game.

## The download looks stuck near the end

Leave it running. Here the launcher wrote nothing for almost 6 minutes at 22 GB, then finished by itself.

## The first screen ignores the mouse

**Cause.** The game starts in full screen and first shows a brightness screen. On a 5120x2160 monitor it drew a
2560x1080 picture, and clicks on that screen had no effect. Wine's log shows the picture being rebuilt about 70 times
per second the whole time.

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

Measured while playing in a 1512x949 window on the laptop's 120 Hz screen, with the game's LOW preset, DXMT and normal
priority. To measure it yourself, see [troubleshooting](../troubleshooting.md#measure-the-frame-rate).

- **About 108 frames per second.** The slowest 1% of frames took 24 ms or more, which shows as short hitches.
- **The processor is the limit.** The game's main thread was busy 88% of the time, almost all of it in translated Windows
  code. The graphics chip was 65% busy.
- DXMT preparing new effects did not cause the hitches. None of 54 slow frames came at such a moment.
- When another app is in front, the game slows itself down to 5 frames per second. Do not measure then.

### Use DXMT

The game uses DirectX 11. Started from Steam it runs through DXVK, and DXVK's busiest thread used 86% of a processor core
here. DXMT's used 41%. The frame rate with DXVK was not measured, so the exact gain is not known.

Close the game, then run this. It puts DXMT's files next to the game and does not replace anything:

```sh
eval "$(/Applications/Whisky.app/Contents/Resources/WhiskyCmd shellenv 'Steam')"
cp -n "$HOME/Library/Application Support/com.franke.Whisky/Libraries/DXMT/x64/"{d3d11,d3d10core,dxgi}.dll "$WINEPREFIX/drive_c/Program Files (x86)/Steam/steamapps/common/Star Trek Online/Star Trek Online/Live/x64/"
```

To go back to DXVK, delete those three files.

The game's [licence](https://store.steampowered.com/eula/9900_eula_0) forbids using other software to modify the game.
These files stand in for parts of Windows and leave the game's own files alone, but no statement from the publisher about
this was found. Decide for yourself.

## The resolution scale option does nothing

Set it in the game's chat instead: `/renderscale 0.5` for half size, `/renderscale 1` for full size. It works straight away.
Standing still, 0.5 gave 134 frames per second here and 1 gave 118.

Why the option fails is not known yet. About 30 seconds after the test the scale was back near 0.8, so type the command again
if the picture changes.
