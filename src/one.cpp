// All on one screen: what the buttons do then. START opens the map, and closes whatever is open; L and R go from the map to the
// gear, to the items and round again. The game is asked as the player would (the buttons on the glass, B), and what is open is read from
// its memory: *(0x7142C8) is the scene, +0x80 its lower screen, whose +0x176 is what it shows (8: the place, 4: the items were
// or are the menu, 1: both may be opened) and +0x9C how far it is (0 the place, 5 to 7 the items come, are there and go, 10 to 12
// the gear). The first two are from ALBW-PC-Recomp's notes. The game does not stop for its map: here it does, with what its own
// menus call as they come and go (see 0x43CFFC and 0x43CFA8).
#include "ctr.h"
#include "hud.h"
volatile int gHudMode; bool gHudHold; extern u32 gPad; extern s16 gPadX, gPadY, gPadCX, gPadCY; extern bool gTouch; extern u16 gTouchX, gTouchY;
void say(const char* f, ...); static u8* object(u32 a) { return a > 0x1000000 && !(a & 3) ? (u8*)(uintptr_t)a : nullptr; }
static volatile bool gStop; static bool gStopped; enum { NOTHING, MAP, GEAR, ITEMS, CLOSE };
static volatile int gWant; // the button to be taken as touched
void (*gTurn)(); // (the walk of main_pc.cpp)
static void stop(u32* r) { // the lower screen's turn while it shows the place
    if (gTurn) gTurn(); u8* ui = object(r[0]); if (!ui) return; if (gWant && !gStopped) if (u8* b = object(*(u32*)(ui + gWant))) b[0x5F] = 1; /* (the game asks itself whether it may be) */ typedef void (*F1)(u32); typedef void (*F2)(u32, u32);
    if (gStop == gStopped) return; gStopped = gStop;
    if (gStopped) { ((F1)place(0x4EC738))(*(u32*)place(0x711F50)); ((F2)place(0x14AE1C))(*(u32*)place(0x712468), 1); *(u32*)(ui + 0x18) |= 0x40; ui[0x70] = 3; } else ((F1)place(0x43CFA8))(r[0]);
}
static volatile bool gFast; static void film(u32* r) { if (gFast && !r[2]) ((float*)r)[-17] *= 16; } // (s1 of the program, how far a film of the layouts goes in a frame, is kept just before r; r2: it goes round and round)
void oneHooks() { gHooks.push_back({0x2BEEA8, stop, true}); gHooks.push_back({0x16834C, film}); }
void oneScreen(bool on, bool dim, u32 ms) { // each 60th of a second, with gPad as the player has it
    static int goal; static bool map, eat; static u32 last, end, since, pulse, chosen; static u8* wasUi; const u32 down = gPad & ~last, up = last & ~gPad; last = gPad;
    u8* scene = object(*(u32*)place(0x7142C8)); u8* ui = scene ? object(*(u32*)(scene + 0x80)) : nullptr; if (ui != wasUi) { wasUi = ui; map = gStopped = gStop = false; goal = NOTHING; }
    if (!on || !ui) { gHudMode = HUD_OTHER; gFast = gHudHold = map = gStop = false; goal = NOTHING; return; }
    const u8 mode = ui[0x176], step = ui[0x9C]; const bool field = mode & 8, items = !field && mode & 4, both = mode & 1; // (both: the gear and the items may be opened; not at the beginning of the game)
    static u8* talks; static u8 said; static bool sure; if (scene != talks) { talks = scene; said = scene[0x5B8]; sure = false; } if (scene[0x5B8] != said) { said = scene[0x5B8]; sure = true; } const bool message = sure && said == 1; // (until the first message of a scene there is whatever the memory had: it may be 1, and START did nothing then)
    if (down & 8) say("START at %u: shows %02x, step %u, message %02x%s%s%s%s, towards %d\n", ms, mode, step, scene[0x5B8], sure ? "" : " (not yet known)", dim ? ", dim" : "", map ? ", the map" : "", gStopped ? ", stopped" : "", goal);
    if (message && !gStopped) { map = false; if (field) goal = NOTHING; }
    auto go = [&](int g) { goal = g; end = ms + 2500; since = 0; };
    if (!message && !(field && dim && !map)) { // (while something is told START skips it, and goes on from the pause)
        const int at = !field ? items ? ITEMS : GEAR : map ? MAP : NOTHING, by = down & 0x100 ? 1 : down & 0x200 ? 2 : 0; if (gPad & 8) eat = true;
        if (at && !goal) { if (down & 8 || (at == MAP && down & 2)) { if (at == MAP) map = false; else go(CLOSE); eat = true; } else if (by && (both || !field)) { go((at - 1 + by) % 3 + 1); if (goal != MAP && at == MAP) map = false; } }
        else if (!at && !goal && down & 8 && step == 0) map = true;
        if (at || goal) gPad &= ~0x300u; if (map) { gPad &= ~3u; gPadX = gPadY = 0; }
        if (field) { if (gPad & 4) { gPad &= ~4u; if (gPadCX || gPadCY) chosen = 0; else if (down & 4) chosen = 1; } if (up & 4 && chosen) { chosen = 0; if (!map && !goal) pulse = ms + 120; } } // (the game's own pause)
    }
    if (!(last & 10)) eat = false; if (eat) gPad &= ~10u;
    if (pulse) { if ((s32)(pulse - ms) > 0) gPad |= 8; else pulse = 0; }
    static bool wasField; if (field != wasField) { wasField = field; since = 0; }
    if (goal) {
        if (ms > end || (goal == GEAR && !field && !items) || (goal == ITEMS && items) || (goal == CLOSE && field)) goal = NOTHING; else if (goal == MAP && field && step == 0) { goal = NOTHING; map = true; }
        else if (field) {} // (its button: see below)
        else if (step == 11 || step == 6) { if (!since || ms > since + 160) since = ms; if (ms - since < 60) gPad |= 2; }
        else since = 0;
    }
    if (!field) gStopped = false; // (the menu does it then)
    static int calm; const bool moves = goal || (!field && step != 11 && step != 6); if (moves) calm = 4; else if (field && calm > 3) calm = 2; else if (calm) calm--; // (what was drawn is seen a little later)
    gWant = !field || step != 0 || ms % 100 >= 50 ? 0 : goal == GEAR ? 0x130 : goal == ITEMS ? 0x140 : 0;
    static u32 held; if (!(moves || calm)) held = ms; const bool late = ms - held > 700; if (late && goal && field) { say("the menu does not come: shows %02x, step %u, towards %d\n", mode, step, goal); goal = NOTHING; } // (then what there is, is seen)
    gFast = moves; gStop = map; gHudHold = (moves || calm) && !late; gHudMode = field ? map ? HUD_MAP : HUD_PLAY : HUD_MENU;
}
