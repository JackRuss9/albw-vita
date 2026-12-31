# A Link Between Worlds for the PS Vita

A native port of the Nintendo 3DS game (American version) to the PS Vita. Work in progress: test 5.

**No game data is here.** The program and its files are read from your own copy.

## What you need
- A PS Vita with HENkaku/Ensō and `libshacccg.suprx` installed.
- Your own copy of the American version (title 00040000000EC300), decrypted, as `.3ds`, `.cci` or `.cxi`.

## Setting it up
1. Install the VPK.
2. Put your copy in `ux0:data/albw/`.
3. Start it. The first start makes shaders and takes longer.

## Controls
Circle is A, Cross B, Triangle X and Square Y. The lower screen is touched where it is shown. SELECT and the right stick to the sides change its size. D-pad right and Square open the settings, kept in `ux0:data/albw/settings.txt`.

### All on one screen
In the settings, LOWER SCREEN: ALL ON ONE SCREEN. The picture is the upper screen, with the rupees at the bottom right and the items of the buttons at the top right.
- START: opens the map (the game stops meanwhile), and closes the map, the gear or the items.
- L and R, with one of them open: map, gear, items, and round again.
- SELECT: the game's pause menu.
- Cross closes what is open too. The map and the menus can be touched.

### Captures
L and R pressed together keep the picture in `ux0:data/albw/captures/`, and the game stops for some seconds while the GPU is measured for the log. The setting CAPTURE WITH L AND R can turn it off, or keep the last second of drawing too, for looking for errors. That file has data of the game: do not publish it.

## Logs
`albw_log.txt`, `albw_out.txt` and `albw_new_shaders.txt` in `ux0:data/albw/`.

## Thanks
ALBW-PC-Recomp (GPL-3) for where the functions begin and how the interface works, Azahar and TriAevum for what is known of the 3DS, and vitasdk and vitaShaRK. GPL-3.
