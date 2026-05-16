#ifndef ALLCPP_H
#define ALLCPP_H

#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <time.h>
#include <queue>
#include <cmath>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

using namespace std;
using namespace sf;

// --------------------------------- Here are some useful functions that make code shorter -------------------------------------------

template <class T>
bool tableIncludes (T *table, int length, T var) {
	bool inside = false;
	
	for (int i = 0; i < length; i++) {
		if (*table == var) inside = true;
		table++;
		
		if (inside) return true;
	}
	
	return false;
}

// ---------------------------------------------------- DRAW.H PROTOTYPES ----------------------------------------------------------------

void loadToDraw ();
void boardUpdateDoors (int x, int y, int blockID);
void boardUpdateWalls (int x, int y, int blockID);
void boardUpdate (int xStart, int xEnd, int yStart, int yEnd);

void drawDoorLike (int blockID, int x, int y, int layer);
void drawWallLike (int blockID, int x, int y, int layer);
void drawBoard (int sizeX, int sizeY, int viewCenter[]);
void partyMode (); // have fun with that one

// ---------------------------------------------------- MAZE.H PROTOTYPES ----------------------------------------------------------------

int maze (int sizeX, int sizeY, int StarterWall);
void themeEditBoard (int firstCollectionBlock1, int firstCollectionBlock2, int boardSizeX, int boardSizeY);

// ---------------------------------------------------- PROCESSING.H PROTOTYPES ---------------------------------------------------------

void preprocessing ();
void setBoard ();
void doorReaction ();
void processing ();

// ---------------------------------------------------- DOOR STRUCT --------------------------------------------------------------

struct door {
	short positionX, positionY;
	short direction;
	short state;
	bool openable, closeable;
	short key;
	
	door (short x, short y, short dir, short st, bool open, bool close, short k = -1) 
	: positionX(x), positionY(y), direction(dir), state(st), openable(open), closeable(close), key(k)
	{}
};

// ---------------------------------------------------- PLAYER CLASS --------------------------------------------------------------

class player {
	public:
		// constructor, modecheck & collision
		player ();
		void modeCheck ();
		void collision ();
		
		// character action functions
		void move ();
		void dash ();
		void jump (int viewCenter[]);
		
		// other functions
		void setPosition (int x, int y);		
		void cordControll ();		
		void shadow ();
		void drawAll ();		
		void drawAsh ();		
		
		// return functions
		sf::Vector2f getPosition();		
		string getMode ();		
		
		// public varriables
		int cords[2], ashCords[2];    // player coordinates
		char lastDir = 'd', lastBoard = '1';
		
		
	private:
		int animat = 0, frame[2] = {0, 0}, speed = 0;    // varrible for frames in animation
		int isBored = 0;    // counts, after what time character becomes bored
		bool sprint = false, stop = false, attackButton = false, hideButton = false, dashButton = false, jumpButton = false, collide[4] = {false, false, false, false};
		string mode = "move";      //  {sat, stand, sit, move, jump, protect, attack, dash, hide}
		Sprite pos, ash, pocket, sword;
		Texture skin, air, pocketTxt, swordTxt;
};

// ---------------------------------------------------- ALL THE EXTERNS ----------------------------------------------------------------

extern RenderWindow okno;
extern Event zdazenie;
extern int board[][50][50][3];
extern int board1Push, aniCyrculation, bigCellDraw, topBoard, StarterWall;
extern int drawSize[4], boardSizeX, boardSizeY;
extern RenderTexture darknessT, lightT[3];
extern View view;
extern string boardType;

extern Sprite blocks[11];
extern Texture blockTextures[11];

extern Sprite flor, shadow, door, exitt, jumper, station, stationDark, cellWide, cellHig, torchS, torchZ;
extern Texture wood, dark, archway, openDoor, crack, thing, thingDark, topWide, topHig1, topHig2, fire, bulb;

extern vector <struct door> doorList;
extern player gracz;

extern int normalFloorNumbers[2], wallNumbers[2], jumperFloorNumbers[2], doorNumbers[2], chestNumbers[2];
extern int normalFloorNumbersSize, wallNumbersSize, jumperFloorNumbersSize, doorNumbersSize, chestNumbersSize;

extern int viewCenter[2];




#endif
