#include "main_header.h"

// general variables
RenderWindow okno (sf::VideoMode::getDesktopMode(), "Parallel Dungeons", Style::Fullscreen);		// yeah why do I even name this window when I set Fullscreen
View view (sf::Vector2f(0, 0), sf::Vector2f(okno.getSize()));
Event zdazenie;

// well some variables 
int aniCyrculation = 0;		// yos I don't use clock I'm lazy (change it if you want)
player gracz;

// board variables
int topBoard = 1;
int board1Push = 0;
int StarterWall = 1;
int boardSizeX, boardSizeY;
string boardType = "grinder";
int drawSize[4];
int bigCellDraw = 1;


int normalFloorNumbersSize = 2;
int wallNumbersSize = 2;
int jumperFloorNumbersSize = 2;
int doorNumbersSize = 2;
int chestNumbersSize = 2;

int normalFloorNumbers[2] = {1, 6};
int wallNumbers[2] = {2, 7};
int jumperFloorNumbers[2] = {3, 8};
int doorNumbers[2] = {4, 9};
int chestNumbers[2] = {5, 10};

int viewCenter[2];

// board arrays
int board[3][50][50][3];
vector <struct door> doorList;

// all sprites and textures
Sprite flor, shadow, door, exitt, jumper, station, stationDark, cellWide, cellHig, torchS, torchZ;
Texture wood, dark, archway, openDoor, crack, thing, thingDark, topWide, topHig1, topHig2, fire, bulb;

Sprite blocks[11];
Texture blockTextures[11];

RenderTexture darknessT, lightT[3];
