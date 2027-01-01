// What is this game's own in the parts that all of these ports have alike (pica, render, shader, gxm, moment)
#pragma once
#define GAME_LOWER_FIRST 0     // the lower screen is drawn before the upper one: a picture is complete only with the upper one
#define GAME_LOWER_AS_UPPER 0  // something on the lower screen is drawn as if it were the upper one
#define GAME_KEEP_DEPTH 0      // the upper screen is often gone on with after something was drawn elsewhere
#define GAME_HUD_CHANGE 1      // hud.cpp changes some of what is drawn
#define GAME_SMALLS 0          // the last pictures, small, are kept to be looked at (17 MB)
