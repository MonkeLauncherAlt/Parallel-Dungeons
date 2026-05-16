#ifndef CONTROLL_H
#define CONTROLL_H

#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <time.h>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

#include "board_gen.h"
#include "player.h"


extern player gracz;
extern int aniCyrculation, bigCellDraw, boardSize, StarterWall;
extern string boardType;


void setBoard (int board[][50][50][3]);


#endif
