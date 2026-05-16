
// Well ... it appears that you see this code
// I have a warning for you:
// If you want to read it
// Don't do it.

// you will end up with scrambled eggs instead of your brain
// it is painful to read.
// Even for me.

// Have fun!

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

#include <cstdlib>
#include <iostream>
#include <algorithm>
#include <time.h>
#include <vector>

#include "code/player.h"
#include "code/board_gen.h"
#include "code/draw.h"
#include "code/controll.h"

using namespace sf;
using namespace std;


// general variables
RenderWindow okno (sf::VideoMode::getDesktopMode(), "Parallel Dungeons", Style::Fullscreen);		// yeah why do I even name this window when I set Fullscreen
View view (sf::Vector2f(0, 0), sf::Vector2f(okno.getSize()));

// well some variables 
int aniCyrculation = 0;		// yos I don't use clock I'm lazy (change it if you want)
player gracz;    			// player declaration

// board variables
int topBoard = 1;
int board1Push = 0;
int StarterWall = 1;
int boardSize;
string boardType = "grinder";
int drawSize[4];
int bigCellDraw = 1;

// board arrays
int board[3][50][50][3];
vector <torch> torches, torches2;

// all sprites and textures
Sprite block, blockDark, celling, cellingDark, flor, shadow, wallBottom, wallBottomDark, door, exitt, jumper, station, stationDark, cellWide, cellHig, torchS, torchZ;
Texture wall, wallDark, top, topDark, wood, dark, brickFloor, brickFloorDark, archway, openDoor, crack, thing, thingDark, topWide, topHig1, topHig2, fire, bulb;

RenderTexture darknessT, lightT[3];



// -----===== Int Main =====-----
int main () {

    // ---=== Creating the window ===---
    Event zdazenie;
    okno.setFramerateLimit(60);
    okno.setVerticalSyncEnabled(true);
    
    srand(time(NULL));
    
    gracz.cords[0] = -2;
    StarterWall = rand() % 4;
    loadToDraw();


    // -----===== programe loop =====-----
    while (okno.isOpen()) {


        // --== if there is an event ==--
        while (okno.pollEvent(zdazenie)) {

            // ---=== closing window ===---
            if (zdazenie.type == zdazenie.Closed) okno.close();
            if (Keyboard::isKeyPressed(Keyboard::Escape)) okno.close();
        }
        
        
        aniCyrculation++;
        aniCyrculation %= 5040;
        
        
        
        
        // ---=== set of functions that have to run when we generate the new board ===---
        
	    
		setBoard (board);		
		
		
        // ---=== character actions ===---
        
        view.setCenter(gracz.getPosition().x + 38, gracz.getPosition().y - 74);
        
        gracz.modeCheck();
        gracz.cordControll();
        gracz.collision();

        if (gracz.getMode() == "move")
            gracz.move();
        else if (gracz.getMode() == "dash")
            gracz.dash();
        else if (gracz.getMode() == "jump")
        	gracz.jump();

        gracz.shadow ();


        // ---=== drawing ===---
        okno.clear(Color::Black);
        okno.setView(view);
        
        drawBoard(boardSize);
//		partyMode();
        
        okno.display();
    }
}


// ps
// you are not even crazy enough to go into maze.cpp
