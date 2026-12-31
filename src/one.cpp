// All on one screen: what the buttons do then. START goes through the map, the gear and the items and back to the place;
// the game's own pause menu is SELECT's. The game is asked as the player would (a touch, B, SELECT), and what is open is
// read from its memory: *(0x7142C8) is the scene, +0x80 its lower screen, whose +0x176 is what it shows (8: the place, 4:
// the items were or are the menu, 1: both may be opened) and +0x9C how far it is (0 the place, 5 to 7 the items come, are
// there and go, 10 to 12 the gear). The first two are from ALBW-PC-Recomp's notes.
#include "ctr.h"
#include "hud.h"
volatile int gHudMode; bool gHudHold; extern u32 gPad; extern s16 gPadCX, gPadCY; extern bool gTouch; extern u16 gTouchX, gTouchY;
static u8* object(u32 a) { return a > 0x1000000 && !(a & 3) ? (u8*)(uintptr_t)a : nullptr; }
void oneScreen(bool on, bool dim, u32 ms) { // each 60th of a second, with gPad as the player has it
    enum { NOTHING, GEAR, ITEMS, CLOSE }; static int goal; static bool map; static u32 last, end, since, tap, chosen; static u8* wasUi; const u32 down = gPad & ~last, up = last & ~gPad; last = gPad;
    if (!on) { gHudMode = HUD_OTHER; gHudHold = map = false; goal = NOTHING; return; }
    u8* scene = object(*(u32*)place(0x7142C8)); u8* ui = scene ? object(*(u32*)(scene + 0x80)) : nullptr; if (!ui || ui != wasUi) { wasUi = ui; map = false; goal = NOTHING; } if (!ui) { gHudMode = HUD_OTHER; gHudHold = false; return; }
    const u8 mode = ui[0x176], step = ui[0x9C]; const bool field = mode & 8, items = !field && mode & 4, message = scene[0x5B8] == 1; if (message) { map = false; if (field) goal = NOTHING; }
    if (!message && !(field && dim)) { // (while something is told START skips it, and goes on from the pause)
        if (gPad & 8) gPad &= ~8u;
        if (down & 8) { if (!field) goal = items ? CLOSE : ITEMS; else if (!map) map = true; else map = false, goal = GEAR; end = ms + 2500; since = 0; tap = 0; }
        if (field) { if (gPad & 4) { gPad &= ~4u; if (gPadCX || gPadCY) chosen = 0; else if (down & 4) chosen = 1; } if (up & 4 && chosen) { chosen = 0; since = ms + 120; goal = NOTHING; map = false; tap = 9; } }
        if (map && down & 2) { map = false; } if (map) gPad &= ~2u;
    }
    if (tap == 9) { if (ms < since) gPad |= 8; else tap = 0; }
    static bool wasField; if (field != wasField) { wasField = field; since = 0; }
    if (goal) {
        if (ms > end || (goal == GEAR && !field) || (goal == ITEMS && items) || (goal == CLOSE && field)) goal = NOTHING;
        else if (goal == GEAR || (goal == ITEMS && field)) { if (step == 0) { if (!since || ms > since + 700) since = ms; const u32 t = ms - since; if (goal == ITEMS) { if (t % 100 < 50) gPad |= 4; } /* (it does not listen yet in the first moments) */ else if (t < 60) { gTouch = true; gTouchX = 80; gTouchY = 226; } } }
        else if (step == 11 || step == 6) { if (!since || ms > since + 500) since = ms; if (ms - since < 60) gPad |= 2; if (ms - since > 60 && goal == ITEMS) since = 0; }
        else since = 0;
    }
    gHudHold = field && goal; gHudMode = field ? map ? HUD_MAP : HUD_PLAY : HUD_MENU;
}
