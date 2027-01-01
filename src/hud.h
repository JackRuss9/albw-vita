// Everything on one screen: while playing, what the lower screen shows is kept instead of drawn, and a few pieces of it
// are put over the picture; menus are shown large. Only draws are moved: the program does not know of it.
#pragma once
#include "render.h"
struct HudPart { int screen; float from[4], to[4]; }; // of 0 the upper or 1 the lower screen this part (0 to 1), to here on a picture of 960x544: x, y, width, height
extern int gHudOn; extern bool gHudMap, gHudHelp;
extern int gHudCut[4]; extern bool gHudCutOn; // while something is put: cut there
extern bool gHudPutting;                 // what comes now is what was kept
extern bool gHudHold;                    // the picture stays as it is: from a menu to the next one the game shows the place for a moment
bool hudTake(const Draw& d);             // a device asks before it draws: true, it is kept
void hudLower(); void hudUpper();        // that screen is complete
int hudParts(HudPart* p);                // how the picture is put together, at most 4
bool hudTouch(float x, float y, u16* tx, u16* ty); // a finger on the picture: where it is on the lower screen
bool hudBox(const Draw& d, u32 i, float* b); // the rectangle that these six corners make
enum { HUD_OTHER, HUD_PLAY, HUD_MENU, HUD_MAP }; int hudState();
extern volatile bool gHudDim;             // the lower screen is dark: the game tells something, or its own pause is there
void oneScreen(bool on, bool dim, u32 ms); void oneHooks(); // the buttons (one.cpp)
extern volatile int gHudMode;            // one of them, by the program's memory: the platform sets it
