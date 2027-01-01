# Notes
The engine is that of the ports of Ocarina of Time 3D and Majora's Mask 3D. What is this game's own:
- Text and constants 0x100000-0x6FE5F8, data from 0x6FF000. It asks for 0x3AD4000 of linear memory and little else.
- `src/table.inc` (by `tools/mktab.py`) has the places of 93,449 addresses, and of the instructions with memory areas in them.
- Twenty places round an address as a number with a sign. On the Vita addresses are above 0x80000000, so they went the wrong way: those checks are taken out and the division is the unsigned one.
- The upper screen was drawn for both eyes. The jump at 0x32321C leaves out the right one.
- The program can draw the lower screen in every other picture (byte 0x18B of its framework). A setting makes it always do so.
- All vertex programs but one are in RegionBoot.szs: as DVLB files, and as lists of commands for the layouts.
- The map is cut by the PICA's scissor. GXM only cuts by tiles, so the fragment program does it.
- Lights: the edge table by light and normal (selector 3) is made. Not made: the second table with normal maps.
- `ref` and `moved` gave the same GPU lists for 26,000 frames.
- Two loops (0x504FB0, 0x504FF0) wait for the GPU looking at a byte, with no call. Our threads change only in calls,
  so the first test stopped there: `waitGpu` in `kernel.cpp` sleeps a little each time. `LATE=ticks` makes the GPU and
  the files answer late on a PC too, and `ASVITA=1` puts everything where the Vita had it.
- The programs for the layouts find a constant by a number with a fraction (`mova` with 4.625: the fraction says how the
  corner is turned). The PICA leaves the fraction out; Sony's compiler rounds instead, so every frame and button was made
  from the next one's numbers. `int(floor(x))` is what works.
- Shadows are volumes counted in the stencil, with a logical operation that writes no colour, and then one rectangle that
  darkens what was counted (what is there, times a constant). GXM has no such blend: the program gives the constant as its
  colour, and the blend is by the source's colour.
- Nearly everything says "blend: what comes, times one". It is no blend: told so, the GPU leaves out what is hidden.
- `src/hud.cpp`, `src/one.cpp`: all on one screen. *(0x7142C8) is the scene, +0x80 its lower screen: +0x176 what it shows
  (8 the place, 4 the items, 1 both can be opened), +0x9C how far it is (0; 5, 6, 7 the items; 10, 11, 12 the gear).
- A shader that is not in the list is made while playing, and what needs it is not drawn until then. The thread that makes
  them only began after a start with something to prepare: from the second start on, new things were never seen.
- The map does not stop the game. In one-screen mode it does: a hook at 0x2BEEA8 (the lower screen's turn in the place) calls
  what the game's own menus call as they come and go (see 0x43CFFC and 0x43CFA8). The gear and the items are still opened as a
  player would, by touch and SELECT, once the game goes on: calling 0x43D78C alone changes the lower screen only.
- The test console waited 11 to 20 ms a picture for the GPU, and nearly all of it is lit ground and scenery. What was made
  lighter: only one light is ever used, so its programs have no loops for more; the coordinates of the light's tables are
  worked out by vertex when there is no normal map; the alpha nobody looks at is not made; the upper screen is drawn straight
  into what is shown when it fills it; depth is only stored if the picture is gone on with. The log has the GPU's time by
  kind of picture ("gpu times").
- `vita/moment.cpp`: L and R together write the picture and, if asked, the last draws. `tools/moment.py` reads them.
- The program says in every picture that all of its memory may have been written, so every texture in use was looked at
  whole: 0.8 MB a picture in A Link Between Worlds, 1.3 MB in a menu of Majora's Mask 3D, about 15 ms of the picture's
  thread, which no measure in the log explained. Now what has been still for a while is only looked at in part (`lookSame`).
- L and R together also measure the GPU (`measure` in `vita/gxm.cpp`): a picture is made again
  and again without each of its programs in turn, and what each one costs goes to the log.

## Test 6
- The menus, one from the other at once: the button that is on the glass is told that it was touched (byte 0x5F of the button,
  which the lower screen has at +0x130 for the gear and +0x140 for the items), so the game still asks itself whether it may
  open. What its layouts do as they come and go is made sixteen times faster (0x16834C: how far a film goes in a frame), and
  the last picture stays until the new one is there. From the gear to the items it is 16 frames and was more than 30, of which the map was seen in 14.
- Behind the line of text of the gear and the items the game draws the place as it was, and the line lets some of it through
  (a flame was seen). With only that line on the screen, `hudChange` makes what is behind it black.
- The list of shaders comes from walks through all the places on a PC: `WARP=course:first:last:entrance` asks the game for a
  place as its own doors do (0x4EF418 with the course, the place and the entrance), and plays a little in each. The files
  of the game have 415 different ways of making a colour (the commands for the combiners are in them as they are sent): `tools/materials.py`
  adds those that the walks did not meet.
- The engine is the same as in Super Mario 3D Land and Majora's Mask 3D; `src/game.h` has what differs.
- ETC1 textures are only taken by GXM with `SCE_GXM_INITIALIZE_FLAG_EXTENDED_FORMAT`.
- Of `shaders.txt`, the lines with a + are made while playing: they are from the files, and nobody has seen them asked for yet.
- `sceGxmInitialize` refuses any flag: the extended formats need `sceGxmVshInitialize`. If that fails, the program begins without them and decodes ETC1.
- The scene's +0x5B8 (a message is open) is not set until the first message: until then it is whatever the memory had. It is believed only after it was seen to change.
- Mode 12 has neither gear nor items yet (the beginning of the game). Asking for them froze the picture for 2.5 s. Nothing is held for more than 0.7 s now.
- Link's data is at `*(*(0x70FB60)+0x10)`: +0x451C is the energy, a float, 600 at first.
