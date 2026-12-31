# A Link Between Worlds for the PS Vita

A native port of the Nintendo 3DS game (American version) to the PS Vita. Work in progress: test 3.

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
- START: the map, then the gear, then the items, and back.
- SELECT: the game's pause menu.
- Circle's neighbour Cross closes what is open. The map and the menus can be touched too.

## Logs
`albw_log.txt`, `albw_out.txt` and `albw_new_shaders.txt` in `ux0:data/albw/`.

## Thanks
ALBW-PC-Recomp (GPL-3) for where the functions begin and how the interface works, Azahar and TriAevum for what is known of the 3DS, and vitasdk and vitaShaRK. GPL-3.
