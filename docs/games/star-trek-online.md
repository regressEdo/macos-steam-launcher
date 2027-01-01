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
| Speed | [Being tested](#speed) |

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

Measured while playing in a 1512x949 window, with the game on its LOW preset:

- The busiest processor thread used about 95% of a core, and the graphics chip was about 75% busy. So the processor is the
  limit, and lowering the graphics settings may not help much.
- The game ran through DXVK. Whisky recommends DXMT for DirectX 11 games, but only sets it up when it starts the game
  itself. See [test notes](../test-notes.md#findings-for-the-launcher). The two have not been compared yet.
- Steam had been started at a lower priority by accident. See
  [troubleshooting](../troubleshooting.md#games-run-at-low-priority). The effect has not been measured yet.
- When another app is in front, the game slows itself down to 5 frames per second. Do not measure then.
