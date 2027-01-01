// Everything on one screen, for A Link Between Worlds. While playing, what the lower screen shows is kept instead of
// drawn: the count of rupees and the rings of the buttons go over the finished upper screen, the rest is not drawn at
// all. The gear, the items and the map are the lower screen itself, large. Its pictures are nw::lyt's: rectangles that
// are among the constants (`boxOf`).
#include "hud.h"
#include <cstring>
#include <cmath>
#include <unordered_map>
#include <vector>
int gHudCut[4]; bool gHudCutOn; int gHudOn; bool gHudMap, gHudHelp, gHudPutting; volatile bool gHudDim;
struct Box { float x0, y0, x1, y1; };
struct Kept { Draw d; float c[96][4], fixed[12][4]; std::vector<u8> data; std::vector<u16> index; std::vector<Box> quad; };
struct List { std::vector<Kept*> all; size_t n = 0; void clear() { n = 0; } Kept& next() { if (n == all.size()) all.push_back(new Kept()); return *all[n++]; } };
static List gLow[2]; static int gNow; static bool gDone, gCorner, gCornerNow; static float gShade[2]; static std::unordered_map<u64, Recipe> gRecipe; static u32 gLowDraws, gLowCount;
static u32 indexOf(const Draw& d, u32 i) { return d.indices ? (d.wide ? ((const u16*)d.indices)[i] : ((const u8*)d.indices)[i]) : i; }
static bool squares(const Draw& d) { return d.attributes == 1 && d.stream[0].stride == 16 && d.attribute[0].type == 3 && d.prim == 0 && d.count % 6 == 0; }
// where a corner comes to, in the 3DS's pixels, as the program for the layouts has it: v = number, 0, x, y; c[9 + number]
// is what the thing is (backwards: w z y x): its matrix is the first, its size and place the second
static bool corner(const Draw& d, u32 i, float W, float& X, float& Y) {
    const float* v = (const float*)(d.stream[0].at + indexOf(d, i) * 16); const int n = (int)v[0]; if (n < 0 || n > 86) return false; const float* t = d.c[9 + n]; const int m = (int)t[3], s = (int)t[2]; if (m < 0 || m > 61 || s < 0 || s > 63) return false;
    const float* z = d.c[s + 32]; const float x = v[2] * z[3] + z[1], y = v[3] * z[2] + z[0]; float p[4] = {0, 0, 0, 1}; for (int k = 0; k < 3; k++) { const float* q = d.c[m + 32 + k]; p[k] = q[3] * x + q[2] * y + q[0]; } // (z is c[5]'s first: nothing)
    float o[4]; for (int k = 0; k < 4; k++) { const float* q = d.c[k]; o[k] = q[3] * p[0] + q[2] * p[1] + q[1] * p[2] + q[0] * p[3]; } if (fabsf(o[3]) < 1e-6f) return false; X = (1 - o[1] / o[3]) / 2 * W; Y = (1 - o[0] / o[3]) / 2 * 240; return true;
}
static bool boxOf(const Draw& d, u32 i, float W, Box& b) { b = {1e9f, 1e9f, -1e9f, -1e9f}; for (u32 k = 0; k < 6; k++) { float x, y; if (!corner(d, i + k, W, x, y)) return false; b.x0 = fminf(b.x0, x); b.x1 = fmaxf(b.x1, x); b.y0 = fminf(b.y0, y); b.y1 = fmaxf(b.y1, y); } return true; }
bool hudBox(const Draw& d, u32 i, float* b) { Box q; if (!squares(d) || !boxOf(d, i, d.target ? 320 : 400, q)) return false; memcpy(b, &q, 16); return true; }
int hudState() { return gHudOn ? gHudMode : HUD_OTHER; }
static bool within(const Box& b, float x0, float y0, float x1, float y1) { const float x = (b.x0 + b.x1) / 2, y = (b.y0 + b.y1) / 2; return b.x1 - b.x0 < 70 && b.y1 - b.y0 < 70 && x >= x0 && x < x1 && y >= y0 && y < y1; }
struct Piece { float x0, y0, x1, y1, size, x, y; bool rupees; }; // a part of the lower screen, how large, and where its corner x0, y0 comes to
static const Piece kPlay[] = {{256, 0, 320, 27, 2.2f, 960 - 62 * 2.2f, 544 - 28 * 2.2f, true}, {256, 42, 320, 107, 1.5f, 960 - 64 * 1.5f, 0, false}, {256, 107, 320, 169, 1.5f, 960 - 64 * 1.5f - 80, 0, false}, {270, 169, 320, 211, 1.5f, 960 - 64 * 1.5f + 18, 92, false}};
static void keep(List& l, const Draw& d, const std::vector<Box>& quads) {
    Kept& k = l.next(); k.d = d; memcpy(k.c, d.c, sizeof k.c); memcpy(k.fixed, d.fixed, sizeof k.fixed); k.d.c = k.c; k.d.fixed = k.fixed; k.quad = quads;
    size_t n = 0; for (int i = 0; i < d.streams; i++) n += (d.stream[i].size + 15) & ~15u; k.data.resize(n); n = 0; for (int i = 0; i < d.streams; i++) { memcpy(k.data.data() + n, d.stream[i].at, d.stream[i].size); k.d.stream[i].at = k.data.data() + n; n += (d.stream[i].size + 15) & ~15u; }
    k.index.resize(d.count); for (u32 i = 0; i < d.count; i++) k.index[i] = (u16)indexOf(d, i); k.d.indices = k.index.data(); k.d.wide = true; k.d.own = true;
    if (!gRecipe.count(d.vsKey)) gRecipe[d.vsKey] = recipeNow(true); if (!gRecipe.count(d.fsKey)) gRecipe[d.fsKey] = recipeNow(false);
}
bool hudTake(const Draw& d) {
    if (!gHudOn || gHudPutting || d.off >= 0) return false; const int s = gHudMode;
    if (d.target == 0) { // what the picture has in the corner of the rupees
        if (d.depthTest == 1 && squares(d) && d.count <= 96) { Box b; for (u32 i = 0; i < d.count; i += 6) if (boxOf(d, i, 400, b) && b.x1 - b.x0 < 200 && b.x1 > 330 && b.y1 > 208 && b.x0 < 400 && b.y0 < 240) gCornerNow = true; } return false; }
    gLowDraws++; if (s != HUD_PLAY) return false; static std::vector<Box> quads; quads.clear(); if (!squares(d)) return true; bool some = false; List& l = gLow[gNow];
    for (u32 i = 0; i < d.count; i += 6) { Box b; if (!boxOf(d, i, 320, b)) return true; quads.push_back(b); for (const Piece& p : kPlay) some |= within(b, p.x0, p.y0, p.x1, p.y1);
        if (d.count == 6 && b.x0 > -1 && b.x0 < 1 && b.x1 > 319 && b.x1 < 321 && b.y0 > -1 && b.y0 < 1 && b.y1 > 239 && b.y1 < 241 && l.n) { gShade[gNow] = 1; } } // (over what was there: a shade)
    if (some) keep(l, d, quads); return true;
}
void hudChange(Draw& d) { // with the gear and the items the place is drawn as it was seen, and the line of text over it lets some of it through: here only that line is shown, so what is behind it is black
    if (gHudOn && gHudMode == HUD_MENU && d.target == 0 && d.off < 0 && d.depthTest == 1 && !squares(d)) { d.blend = true; d.blendFunc = 0; }
}
static void put(const Draw& d) { recipeSet(gRecipe[d.vsKey], gRecipe[d.fsKey]); gHudPutting = true; devDraw(d); gHudPutting = false; }
static void place(Draw& d, float W, float x, float y, float sx, float sy) { d.target = 0; d.depthTest = 1; d.depthWrite = 0; d.clipped = false; const float w = W * sx / 960, h = 240 * sy / 544; d.view[3] = w; d.view[1] = 1 - x / 960 - w; d.view[2] = h; d.view[0] = 1 - y / 544 - h; }
void hudLower() { if (!gHudOn) return; static int none; if (!gLowDraws && ++none < 4) return; none = 0; gDone = true; /* (it is shown again and again with nothing new) */ gLowCount = gLowDraws; gLowDraws = 0; gNow ^= 1; gLow[gNow].clear(); gShade[gNow] = 0; }
void hudUpper() {
    if (!gHudOn) return; gCorner = gCornerNow; gCornerNow = false; gHudDim = gShade[gNow ^ 1]; if (gHudMode != HUD_PLAY || !gDone) return; List& l = gLow[gNow ^ 1]; if (gShade[gNow ^ 1]) return;
    static u16 at[6144]; for (const Piece& p : kPlay) for (size_t i = 0; i < l.n; i++) {
        Kept& k = *l.all[i]; if (k.index.size() > 6144) continue; u32 n = 0; for (size_t j = 0; j < k.quad.size(); j++) if (within(k.quad[j], p.x0, p.y0, p.x1, p.y1)) { memcpy(at + n, &k.index[j * 6], 12); n += 6; } if (!n) continue;
        Draw d = k.d; d.indices = at; d.count = n; place(d, 320, p.x - p.x0 * p.size, p.y - p.y0 * p.size - (p.rupees && gCorner ? 70 : 0), p.size, p.size); put(d); }
}
int hudParts(HudPart* p) {
    int n = 0; const int s = hudState();
    if (s == HUD_MENU) { p[n++] = {1, {0, 0, 1, 212 / 240.f}, {124, 0, 712, 472}}; p[n++] = {0, {0, 208 / 240.f, 1, 32 / 240.f}, {0, 472, 960, 72}}; }
    else if (s == HUD_MAP) { p[n++] = {1, {0, 0, 1, 212 / 240.f}, {69, 0, 822, 544}}; }
    else if (s == HUD_OTHER && gLowCount > 6) { p[n++] = {0, {0, 0, 1, 1}, {0, 170, 340, 204}}; p[n++] = {1, {0, 0, 1, 1}, {340, 40, 620, 465}}; }
    else p[n++] = {0, {0, 0, 1, 1}, {0, 0, 960, 544}};
    return n;
}
bool hudTouch(float x, float y, u16* tx, u16* ty) {
    HudPart p[4]; const int n = hudParts(p); for (int i = 0; i < n; i++) if (p[i].screen == 1) { const float X = (p[i].from[0] + (x - p[i].to[0]) / p[i].to[2] * p[i].from[2]) * 320, Y = (p[i].from[1] + (y - p[i].to[1]) / p[i].to[3] * p[i].from[3]) * 240; if (X < 0 || Y < 0 || X >= 320 || Y >= 240) return false; *tx = (u16)X; *ty = (u16)Y; return true; }
    return false;
}
