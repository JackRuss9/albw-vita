// Cheats, each with a place in the menu (D-pad left and Circle): off unless the player wants them
#pragma once
struct Cheats { bool energy, hearts, keys, kill, rupees, text; }; extern Cheats gCheats; // kill: one hit is enough
void cheatsApply(); // each 60th of a second, on the program's thread
void cheatsHooks();
