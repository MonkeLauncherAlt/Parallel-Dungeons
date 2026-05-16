#ifndef DRAW_H
#define DRAW_H

#include <iostream>
#include <cstdlib>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

#include "player.h"
#include "torch.h"


using namespace std;
using namespace sf;

extern RenderWindow okno;
extern int board[][50][50][3];
extern player gracz;
extern int board1Push, aniCyrculation, bigCellDraw, topBoard;
extern int drawSize[4], boardSize;
extern RenderTexture darknessT, lightT[3];

extern Sprite block, blockDark, celling, cellingDark, flor, shadow, wallBottom, wallBottomDark, door, exitt, jumper, station, stationDark, cellWide, cellHig, torchS, torchZ;
extern Texture wall, wallDark, top, topDark, wood, dark, brickFloor, brickFloorDark, archway, openDoor, crack, thing, thingDark, topWide, topHig1, topHig2, fire, bulb;

extern vector <torch> torches, torches2;


void drawBoard (int size);
void boardUpdate ();
void loadToDraw ();
void partyMode ();


#endif




// codng for the fifth month.
// took a short break
// now i have to read it all again
// ...
// *pain*
