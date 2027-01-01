// Cheats. Where the game keeps each thing is known from ALBW-PC-Recomp (GPL-3) and from the codes for the console; the American program.
#include "ctr.h"
#include "cheats.h"
Cheats gCheats;
static u8& b(u32 p) { return *(u8*)(uintptr_t)p; } static u32& w(u32 p) { return *(u32*)(uintptr_t)p; }
static bool in(u32 p) { const u32 a = (u32)(uintptr_t)gLinear.at; return !(p & 3) && p >= a && p + 0x8000 < a + gLinear.size; }
static void kill(u32* r) { if (gCheats.kill && (s16)r[0] > 0) r[0] = r[1] + 64; } // what a blow takes from an enemy's life, r1
static void keys(u32* r) { if (gCheats.keys && r[1]) r[1]++; } // the small keys, one less in a moment
static void text(u32* r) { if (gCheats.text) r[1] += 254; } // how many letters of a message are seen
void cheatsHooks() { gHooks.push_back({0x4F7424, kill}); gHooks.push_back({0x361564, keys}); gHooks.push_back({0x17A434, text}); }
void cheatsApply() {
    static u32 was; static float most; const u32 player = *(u32*)place(0x70FB60); if (!in(player)) { was = 0; return; } const u32 d = w(player + 0x10); if (!in(d) || w(d) != (u32)(uintptr_t)place(0x6D1A88)) { was = 0; return; }
    if (was != d) { was = d; most = 0; } float& e = *(float*)(uintptr_t)(d + 0x451C); if (e >= 0 && e <= 1000) { if (e > most) most = e; else if (gCheats.energy && e < most) e = most; } // (as full as it was ever seen: 600, and more when it has been made larger)
    if (gCheats.hearts) { const u8 full = b(d + 0x599); if (full && full <= 80 && b(d + 0x598) < full && b(d + 0x598)) b(d + 0x598) = full; }
    if (gCheats.rupees && w(d + 0x4FC) < 9999) w(d + 0x4FC) = 9999;
}
