#ifndef MAZE_H
#define MAZE_H

#include <iostream>
#include <algorithm>
#include <time.h>
#include <queue>

#include "player.h"
#include "torch.h"

extern int board[][50][50][3];
extern player gracz;
extern int bigCellDraw;
extern vector <torch> torches, torches2;


int maze (int size, int StarterWall);


#endif
