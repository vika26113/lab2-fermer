#ifndef SAVE_H
#define SAVE_H

#include "player.h"
#include "utils.h"

int save_game(const Player *p, int day, int hour, const char *filename);
Player* load_game(int *day, int *hour, const char *filename);

#endif