#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

#include "draw.h"
#include "player.h"
#include "torch.h"

void loadToDraw () {
	
	// setting textures etc.
	wall.loadFromFile("obrazy/bloki/brick_base.png");
	wallDark.loadFromFile("obrazy/bloki/brick_base_dark.png");
	top.loadFromFile("obrazy/bloki/brick_top_base.png");
	topDark.loadFromFile("obrazy/bloki/brick_top_base_dark.png");
	wood.loadFromFile("obrazy/bloki/floor_base.png");
	dark.loadFromFile("obrazy/bloki/shadow.png");
	brickFloor.loadFromFile("obrazy/bloki/wall_bottom_base.png");
	brickFloorDark.loadFromFile("obrazy/bloki/wall_bottom_base_dark.png");
	archway.loadFromFile("obrazy/bloki/door_closed_base.png");
	openDoor.loadFromFile("obrazy/bloki/door_open_base.png");
	crack.loadFromFile("obrazy/bloki/floor_cracked_base.png");
	thing.loadFromFile("obrazy/bloki/the_station.png");
	thingDark.loadFromFile("obrazy/bloki/the_station_dark.png");
	topWide.loadFromFile("obrazy/bloki/big_celling_up.png");
	topHig1.loadFromFile("obrazy/bloki/big_celling_side.png");
	topHig2.loadFromFile("obrazy/bloki/big_celling_side_dark.png");
	fire.loadFromFile("obrazy/bloki/torch.png");
	bulb.loadFromFile("obrazy/bloki/lamp.png");
	
	
	block.setTexture(wall);
	block.setScale(sf::Vector2f(4, 4));
	block.setOrigin(0, block.getLocalBounds().height);
	
	blockDark.setTexture(wallDark);
	blockDark.setScale(sf::Vector2f(4, 4));
	blockDark.setOrigin(0, blockDark.getLocalBounds().height);
	
	celling.setTexture(top);
	celling.setScale(sf::Vector2f(4, 4));
	celling.setOrigin(0, celling.getLocalBounds().height);
	
	cellingDark.setTexture(topDark);
	cellingDark.setScale(sf::Vector2f(4, 4));
	cellingDark.setOrigin(0, cellingDark.getLocalBounds().height);
	
	flor.setTexture(wood);
	flor.setScale(sf::Vector2f(4, 4));
	flor.setOrigin(0, (flor.getLocalBounds().height) / 2);
	
	shadow.setTexture(dark);
	shadow.setScale(sf::Vector2f(4, 4));
	shadow.setOrigin(0, shadow.getLocalBounds().height);
	
	wallBottom.setTexture(brickFloor);
	wallBottom.setScale(sf::Vector2f(4, 4));
	wallBottom.setOrigin(0, wallBottom.getLocalBounds().height);
	
	wallBottomDark.setTexture(brickFloorDark);
	wallBottomDark.setScale(sf::Vector2f(4, 4));
	wallBottomDark.setOrigin(0, wallBottomDark.getLocalBounds().height);
	
	door.setTexture(archway);
	door.setScale(sf::Vector2f(4, 4));
	door.setOrigin(0, (door.getLocalBounds().height) / 2);
	
	exitt.setTexture(openDoor);
	exitt.setScale(sf::Vector2f(4, 4));
	exitt.setOrigin(0, (exitt.getLocalBounds().height) / 2);
	
	jumper.setTexture(crack);
	jumper.setScale(sf::Vector2f(4, 4));
	jumper.setOrigin(0, (jumper.getLocalBounds().height) / 2);
	
	station.setTexture(thing);
	station.setScale(sf::Vector2f(4, 4));
	station.setOrigin(0, station.getLocalBounds().height);
	
	stationDark.setTexture(thingDark);
	stationDark.setScale(sf::Vector2f(4, 4));
	stationDark.setOrigin(0, stationDark.getLocalBounds().height);
	
	cellWide.setTexture(topWide);
	cellWide.setScale(sf::Vector2f(18, 18));
	cellWide.setOrigin(0, cellWide.getLocalBounds().height);
	
	torchS.setTexture(fire);
	torchS.setScale(sf::Vector2f(4, 4));
	torchS.setOrigin(0, (torchS.getLocalBounds().height) / 3);
	
	torchZ.setTexture(bulb);
	torchZ.setScale(sf::Vector2f(4, 4));
	torchZ.setOrigin(0, (torchZ.getLocalBounds().height) / 4);
	
	
	darknessT.create (okno.getSize().x, okno.getSize().y);
	lightT[0].create (okno.getSize().x, okno.getSize().y);
	lightT[1].create (okno.getSize().x, okno.getSize().y);
	lightT[2].create (okno.getSize().x, okno.getSize().y);
}

int boardUpdateWalls (int x, int y, int blockID) {
	
	bool boki[4], rogi[4];
	int sumaBokow, sumaRogow;
	int bokiInBinary, rogiInBinary;
	int k, output;
	
	int bor0, bor1, eqBor;
	
	
	// the for loop for all the 3 boards
	for (int l = 0; l < 3; l++) {
		
		if (k == 0) {
			bor0 = 0;
			bor1 = 1;
		}
		else if (k == 1) {
			bor0 = 1;
			bor1 = 0;
		}
		else {
			bor0 = 2;
			bor1 = 2;
		}
		eqBor = k / 2 + 1;
		
		
		// the actual calculating
		if (board[bor1][x][y][0] == blockID) {
			
			
			for (int i = 0; i < 4; i++) {
				boki[i] = false;
				rogi[i] = false;
			}
			
			// checking if there are walls around
			if (y > 1) {
				if (!(board[bor0][x][y - 1][0] == blockID || (topBoard == eqBor && board[bor1][x][y - 1][0] == blockID))) {
					rogi[0] = true;
					rogi[1] = true; 
					boki[0] = true;
				}	
			}
			if (x < boardSize - 2) {
				if (!(board[bor0][x + 1][y][0] == blockID || (topBoard == eqBor && board[bor1][x + 1][y][0] == blockID))) {
					rogi[1] = true;
					rogi[2] = true; 
					boki[1] = true;
				}	
			}
			if (y < boardSize - 2) {
				if (!(board[bor0][x][y + 1][0] == blockID || (topBoard == eqBor && board[bor1][x][y + 1][0] == blockID))) {
					rogi[2] = true;
					rogi[3] = true; 
					boki[2] = true;
				}	
			}
			if (x > 1) {
				if (!(board[bor0][x - 1][y][0] == blockID || (topBoard == eqBor && board[bor1][x - 1][y][0] == blockID))) {
					rogi[3] = true;
					rogi[0] = true; 
					boki[3] = true;
				}	
			}
			
			if (x > 1 && y > 1) {
				if (!(board[bor0][x - 1][y - 1][0] == blockID || (topBoard == eqBor && board[bor1][x - 1][y - 1][0] == blockID))) 
					rogi[0] = true;
			}
			if (y > 1 && x < boardSize - 2) {
				if (!(board[bor0][x + 1][y - 1][0] == blockID || (topBoard == eqBor && board[bor1][x + 1][y - 1][0] == blockID))) 
					rogi[1] = true;
			}
			if (x < boardSize - 2 && y < boardSize - 2) {
				if (!(board[bor0][x + 1][y + 1][0] == blockID || (topBoard == eqBor && board[bor1][x + 1][y + 1][0] == blockID))) 
					rogi[2] = true;
			}
			if (y < boardSize - 2 && x > 1) {
				if (!(board[bor0][x - 1][y + 1][0] == blockID || (topBoard == eqBor && board[bor1][x - 1][y + 1][0] == blockID))) 
					rogi[3] = true;
			}
			
			
			sumaRogow = rogi[0] + rogi[1] + rogi[2] + rogi[3];
			sumaBokow = boki[0] + boki[1] + boki[2] + boki[3];
			
			bokiInBinary = boki[0] + 2 * (boki[1]) + 4 * (boki[2]) + 8 * (boki[3]);
			rogiInBinary = rogi[0] + 2 * (rogi[1]) + 4 * (rogi[2]) + 8 * (rogi[3]);
			
			
			if (sumaBokow == 0) output = rogiInBinary;
			else if (sumaRogow == 4) output = 31 + bokiInBinary;
			else if (sumaBokow == 1 && sumaRogow == 2) output = 15 + boki[0] + 2 * (boki[1]) + 3 * (boki[2]) + 4 * (boki[3]);
			else if (sumaRogow == 3 && sumaBokow != 0) {
				k = (!rogi[1]) + 2 * (!rogi[2]) + 3 * (!rogi[3]);
				output = 19 + 3 * k + boki[(k + 1) % 4] + 2 * (boki[(k + 2) % 4]);
			}
			
			// setting the wall output
			if (y >= boardSize - 2) output += 400;
			
			else if (board[bor0][x][y + 1][0] == blockID || (topBoard == eqBor && board[bor1][x][y + 1][0] == blockID)) output += 400;
			
			else {
				if (x > 1) {
					if (!(board[bor0][x - 1][y][0] == blockID || (topBoard == eqBor && board[bor1][x - 1][y][0] == blockID)) || 
						(board[bor0][x - 1][y + 1][0] == blockID || (topBoard == eqBor && board[bor1][x - 1][y + 1][0] == blockID)))
						output += 100;
				}
				
				if (x < boardSize - 2) {
					if (!(board[bor0][x + 1][y][0] == blockID || (topBoard == eqBor && board[bor1][x + 1][y][0] == blockID)) || 
						(board[bor0][x + 1][y + 1][0] == blockID || (topBoard == eqBor && board[bor1][x + 1][y + 1][0] == blockID)))
						output += 200;
				}
			}
			
			
			board[bor1][x][y][1] = output;
		}
		
		
	}
}

void boardUpdate (int xStart, int xEnd, int yStart, int yEnd) {
	
	/* 
		This function is created to make the game run faster.
		
		This function tells the draw() function which texture
		to choose depending on the position of the specific block 
		and position of the blocks near by. 
	 	
	 	You can call this part of code when changing the topBoard
	 	and when generating the new map.
	*/
	
	
	
	// ---=== THE MAIN I AND J LOOPS ===---
	
	for (int i = yStart; i <= yEnd; i++) {
		for (int j = xStart; j <= xEnd; j++) {
			
			
			
			// --== THE REGULAR WALLS BOARD 0 ==--
			
			if (board[0][j][i][0] == 2) {
				
				bool boki[4], rogi[4];
				int sumaBokow, sumaRogow;
				int bokiInBinary, rogiInBinary;
				int k, output;
				
				
				for (int i = 0; i < 4; i++) {
					boki[i] = false;
					rogi[i] = false;
				}
				
				// checking if there are walls around
				if (i > 1) {
					if (!(board[0][j][i - 1][0] == 2 || (topBoard == 1 && board[0][j][i - 1][0] == 2))) {
						rogi[0] = true;
						rogi[1] = true; 
						boki[0] = true;
					}	
				}
				
				if (j < boardSize - 2) {
					if (!(board[0][j + 1][i][0] == 2 || (topBoard == 1 && board[0][j + 1][i][0] == 2))) {
						rogi[1] = true;
						rogi[2] = true; 
						boki[1] = true;
					}	
				}
				
				if (i < boardSize - 2) {
					if (!(board[0][j][i + 1][0] == 2 || (topBoard == 1 && board[0][j][i + 1][0] == 2))) {
						rogi[2] = true;
						rogi[3] = true; 
						boki[2] = true;
					}	
				}
				
				if (j > 1) {
					if (!(board[0][j][i - 1][0] == 2 || (topBoard == 1 && board[0][j][i - 1][0] == 2))) {
						rogi[0] = true;
						rogi[1] = true; 
						boki[0] = true;
					}	
				}
				
				
				
				
				
			}
		}
	}
}

void drawBoard (int size) {
	
	/*
		Before we get Into the drawing
		
		what I tried to achieve is drawing everything layer by layer
		not only from the blocks in the distance to these on the very bottom
		but also based on the height etc
		means i'm drawing the floor forst, than player, torches and finally walls
		
		also as you will see soon
		I'm not trying to make the code easy to read
		I know what is written
		(no I don't)
		so the only thing I care about is length of the whole file
		
		Enjoy!
	*/
	
	
	// -----===== DRAWING THE board =====-----
	
	int xStart, xEnd, yStart, yEnd;
	bool cellDraw [8];
	bool wallChoose[8];
	int a;
	int frameChoose[2];
	static int topPush;
	
	int whTor[2];
	CircleShape light, light2;
	Sprite lightS, darknessS;
	
	int tempBoard1Push;
	int bor1, bor2;
	int notEqTopBoard, eqTopBoard;
	int mobBor;
	Sprite wallPtr, wallBottomPtr, wallCellingPtr, doorPtr;
	bool stIf, ndIf, rdIf;
	
	
	darknessT.clear (Color::Black);
	
	light.setFillColor (Color (200, 112, 15, 15));
	light2.setFillColor (Color (230, 202, 109, 9));
	
	
	// preparing size for drawing
	drawSize[0] = gracz.cords[0] - ((okno.getSize().x / 120 + 2) / 2);
    drawSize[1] = gracz.cords[0] + ((okno.getSize().x / 120 + 2) / 2);
    drawSize[2] = gracz.cords[1] - ((okno.getSize().y / 120 + 4) / 2);
    drawSize[3] = gracz.cords[1] + ((okno.getSize().y / 120 + 6) / 2);
    
    for (int i = 0; i < 4; i++) {
    	if (drawSize[i] < 0) drawSize[i] = 0;
    	if (drawSize[i] > boardSize - 1) drawSize[i] = boardSize - 1;
	}
	
	xStart = drawSize[0];
	xEnd = drawSize[1];
	yStart = drawSize[2];
	yEnd = drawSize[3];
	
	
	// ----=== THE MAIN J AND I LOOPS ===---
	for (int i = yStart; i < yEnd + 1; i++) {
		for (int j = xStart; j < xEnd + 1; j++) {
			
			
			
			// --== Drawing All The floor ==--
			if ((board[0][j][i + 1][2] != 0 && board[0][j][i + 1][0] == 2) || board[0][j][i + 1][0] != 2 || (board[1][j][i + 1][2] != 0 && board[2][j][i + 1][0] == 2) || board[2][j][i + 1][0] != 2) {
				
				
				// setting proper textuers
				if (topBoard == 2) {
					flor.setTextureRect(IntRect(0, 30, 30, 30));
					jumper.setTextureRect(IntRect(0, 30, 30, 30));
				}
				
				else {
					flor.setTextureRect(IntRect(0, 0, 30, 30));
					jumper.setTextureRect(IntRect(0, 0, 30, 30));
				}				
				
				
				// drawing normal flor
				if (board[0][j][i][0] == 1 || board[0][j][i][0] == 5 || board[0][j][i][0] == 4) {
					flor.setPosition(j * 120, (i + 3) * 120);
					okno.draw(flor);
				}
				
				
				// drawing cracked flor
				if (board[0][j][i][0] == 3) {
					jumper.setPosition(j * 120, (i + 3) * 120);
					okno.draw(jumper);
				}
				
				
				// generaly adding some shade between walls and flor. This is where pope will hide
				if (((board[0][j][i - 1][0] == 2 || (board[1][j][i - 1][0] == 2 && board1Push < 240)) || (board[1][j][i - 1][0] == 6 && (topBoard == 0 || topBoard == 1) && board1Push < 240) || (((board[2][j][i - 1][0] == 2 || board[2][j][i - 1][0] == 6) && (topBoard == 2 || topBoard == 0) && board1Push > 120)) || (board[0][j][i - 1][0] == 4 || board[0][j][i - 1][0] == 5)) && (board[0][j][i][0] == 1 || board[0][j][i][0] == 3) && !(topBoard == 2 && board[2][j][i][0] == 2) && !(topBoard == 1 && board[1][j][i][0] == 2)) {
					shadow.setPosition(j * 120, (i + 3) * 120 - 60);
					if (board[0][j][i - 1][0] == 4 || board[0][j][i - 1][0] == 5) 
						shadow.move (0, -60);
						
					okno.draw(shadow);
				}
			}
			
			
			// ---=== drawing exit and entrance ===---
			
			for (int l = 0; l < 2; l++) {
				if (l == 0) {
					doorPtr = door;
					a = 5;
				}
				
				else {
					doorPtr = exitt;
					a = 4;
				}
				
				
				if (board[0][j][i][0] == a) {
					doorPtr.setPosition(j * 120, (i + 3) * 120);
					
					if (topBoard == 2) 
						frameChoose[1] = 1;
					else
						frameChoose[1] = 0;
					
					if (i == yStart) 
						frameChoose[0] = 0;
					if (j == xEnd) 
						frameChoose[0] = 3;
					if (i == yEnd)
						frameChoose[0] = 2;				
					if (j == xStart) 
						frameChoose[0] = 1;
					
					doorPtr.setTextureRect(IntRect((frameChoose[0]) * 30, (frameChoose[1]) * 90, 30, 90));
					okno.draw(doorPtr);
				} 
			}
			
			
			// drawing o-stations (maybe chests in the future or some sort of altars of source code)
			
			if (board[1][j][i][0] == 6 && topBoard != 2) {
				station.setPosition(j * 120, (i + 3) * 120 + board1Push);
				okno.draw(station);
			}
			
			if (board[2][j][i][0] == 6 && (topBoard != 1 && !(topBoard == 0 && i == yEnd))) {
				stationDark.setPosition(j * 120, (i + 6) * 120 - board1Push);
				okno.draw(stationDark);
			}
			
			
			
			
			
			
			
			
			
			// --== controlling trancsparency on mobBoard[0] ==--
			if (topBoard != 2) {
				if ((gracz.cords[0] == j && i - 1 == gracz.cords[1] && j != size - 1) || (gracz.cords[0] == j - 1 && i - 1 == gracz.cords[1] && (board[0][j - 1][i][0] == 2 || board[1][j - 1][i][0] == 2) && board[0][j][i - 1][0] != 2 && board[1][j][i - 1][0] != 2 && j != size - 1) || (gracz.cords[1] == i - 2 && (gracz.cords[0] == j || gracz.cords[0] == j - 1) && board[0][j][i - 1][2] != 0 && (board[0][j][i - 1][0] == 2 || board[1][j][i - 1][0] == 2))) {
					if (board[0][j][i][2] < 5 && aniCyrculation % 2 == 0) board[0][j][i][2]++;
				}
				
				else {
					if (board[0][j][i][2] > 0 && aniCyrculation % 2 == 0) board[0][j][i][2]--;
				}
			}
				
			
			
			// controlling trancsparency on mobBoard[1]
			if (topBoard != 1) {
				if ((gracz.cords[0] == j && i - 1 == gracz.cords[1] && j != size - 1) || (gracz.cords[0] == j - 1 && i - 1 == gracz.cords[1] && board[2][j - 1][i][0] == 2 && board[2][j][i - 1][0] != 2 && j != size - 1) || (gracz.cords[1] == i - 2 && (gracz.cords[0] == j || gracz.cords[0] == j - 1) && board[1][j][i - 1][2] != 0 && board[2][j][i - 1][0] == 2)) {
					if (board[1][j][i][2] < 5 && aniCyrculation % 2 == 0) board[1][j][i][2]++;
				}
				
				else {
					if (board[1][j][i][2] > 0 && aniCyrculation % 2 == 0) board[1][j][i][2]--;
				}
			}
			
			
			
			// this is wall drawing (it is messy but at least shorter than before - I don't care whether this is clear, but I want to make it easier to go through the whole file)
			
			for (int l = 0; l < 3; l++) {
				
				// setting the variables to propper situations
				if (l == 0) {
					tempBoard1Push = 0;
					bor1 = 0;
					bor2 = 1;
					eqTopBoard = 1;
					notEqTopBoard = 2;
					wallPtr = block;
					wallBottomPtr = wallBottom;
					wallCellingPtr = celling;
					
					stIf = (true);
					ndIf = (((board[0][j][i + 1][0] != 2 && (board[1][j][i + 1][0] != 2 || topBoard == 0)) || i == yEnd) && xStart < j);
					rdIf = (true);
				}
				
				else if (l == 1) {
					tempBoard1Push = board1Push;
					bor1 = 1;
					bor2 = 0;
					eqTopBoard = 1;
					notEqTopBoard = 2;
					
					stIf = (true);
					ndIf = (((board[0][j][i + 1][0] != 2 && board[1][j][i + 1][0] != 2) || i == yEnd) && xStart < j);
					rdIf = (!(board1Push > 239 && (board[0][j][i][0] == 1 || board[0][j][i][0] == 3)));
				}
				
				else if (l == 2) {
					tempBoard1Push = 360 - board1Push;
					bor1 = 2;
					bor2 = 2;
					eqTopBoard = 2;
					notEqTopBoard = 1;
					wallPtr = blockDark;
					wallBottomPtr = wallBottomDark;
					wallCellingPtr = cellingDark;
					
					stIf = (!(topBoard == 0 && i == yEnd));
					ndIf = (!(board[2][j][i + 1][0] == 2 && board[0][j][i + 1][2] == 0 && board[1][j][i + 1][2] == 0) || i == yEnd);
					rdIf = (!(topBoard != 2 && board[0][j][i][0] == 2) && board1Push > 120);
				}
				
				mobBor = bor1 / 2;
				
				
				// actual drawing everything
				if (stIf) {
					if (board[bor1][j][i][0] == 2 && topBoard != notEqTopBoard) {
						wallPtr.setPosition(j * 120, (i + 3) * 120 + tempBoard1Push);
						wallBottomPtr.setPosition(j * 120, (i + 3) * 120 + tempBoard1Push);
				
						// drawing under te wall
						if (board[mobBor][j][i][2] != 0)
							okno.draw(wallBottomPtr);
						
						// setting transparency
						if (0 < j) {
							wallPtr.setColor(Color (255, 255, 255, 255 - (28 * (board[mobBor][j][i][2]))));
							wallCellingPtr.setColor(Color (255, 255, 255, 255 - (28 * (board[mobBor][j][i][2]))));
						}
						
						// the actual wall drawing (only wall not celling)
						if (ndIf) {
							
							for (int k = 0; k < 8; k++)
								wallChoose[k] = false;
							
							// checking neighbouring walls
							if (board[bor1][j - 1][i][0] == 2) wallChoose[0] = true;
							if (board[bor1][j - 1][i + 1][0] == 2) wallChoose[1] = true;
							if (board[bor1][j + 1][i][0] == 2) wallChoose[2] = true;
							
							if (board[bor2][j - 1][i][0] == 2) wallChoose[4] = true;
							if (board[bor2][j - 1][i + 1][0] == 2) wallChoose[5] = true;
							if (board[bor2][j + 1][i][0] == 2) wallChoose[6] = true;
							
							// picking the propper wall
							if (i >= yEnd) 
								wallPtr.setTextureRect(IntRect(120, 0, 30, 60));
							else if (((wallChoose[0] || (topBoard == eqTopBoard && wallChoose[4])) && !(wallChoose[1] || (topBoard == eqTopBoard && wallChoose[5]))) && ((wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) && !(board[bor1][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[bor2][j + 1][i + 1][0] == 2)))))
								wallPtr.setTextureRect(IntRect(0, 0, 30, 60));
							else if (((wallChoose[0] || (topBoard == eqTopBoard && wallChoose[4])) && !(wallChoose[1] || (topBoard == eqTopBoard && wallChoose[5]))) && (!(wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) || (board[bor1][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[bor2][j + 1][i + 1][0] == 2)))))
								wallPtr.setTextureRect(IntRect(30, 0, 30, 60));
							else if ((!(wallChoose[0] || (topBoard == eqTopBoard && wallChoose[4])) || (wallChoose[1] || (topBoard == eqTopBoard && wallChoose[5]))) && ((wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) && !(board[bor1][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[bor2][j + 1][i + 1][0] == 2)))))
								wallPtr.setTextureRect(IntRect(60, 0, 30, 60));
							else if ((!(wallChoose[0] || (topBoard == eqTopBoard && wallChoose[4])) || (wallChoose[1] || (topBoard == eqTopBoard && wallChoose[5]))) && (!(wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) || (board[bor1][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[bor2][j + 1][i + 1][0] == 2)))))
								wallPtr.setTextureRect(IntRect(90, 0, 30, 60));
								
							
							okno.draw(wallPtr);
						}
						
						
						else if (board[bor1][j][i + 1][0] != 2 && j == xStart) {
					
							for (int k = 0; k < 8; k++)
								wallChoose[k] = false;
							
							if (board[bor1][j + 1][i][0] == 2) wallChoose[2] = true;
							
							if (board[bor2][j + 1][i][0] == 2) wallChoose[6] = true;
							
							// picking propper wall (but if j == 0 then j - 1 breaks the board0)
							if (i == yEnd)
								wallPtr.setTextureRect(IntRect(120, 0, 30, 60));
							else if ((wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) && !(board[bor1][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[bor2][j + 1][i + 1][0] == 2))))
								wallPtr.setTextureRect(IntRect(60, 0, 30, 60));
							else if (!(wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) || (board[bor1][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[bor2][j + 1][i + 1][0] == 2))))
								wallPtr.setTextureRect(IntRect(90, 0, 30, 60));
							
							okno.draw(wallPtr);
						}
						
						
						
						// the whole drawing - celling thing .. idk I just hate school to much (yeah lol the code
						
						if (rdIf) {
							
							wallPtr.setTextureRect(IntRect(120, 0, 30, 30));
							wallPtr.move(0, -120);
							okno.draw(wallPtr);
							
							for (int k = 0; k < 8; k++) {
								cellDraw[k] = false;
							}
							
							
							// setting to true if variables don't cross the board "walls" (would mess up the whole memory)
							
							// (walls)
							if (i > yStart) {
								if (!(board[bor1][j][i - 1][0] == 2 || (topBoard == eqTopBoard && board[bor2][j][i - 1][0] == 2))) {
									cellDraw[1] = true;
									cellDraw[0] = true;
									cellDraw[2] = true;
								}
							}
							
							if (i < yEnd) {
								if (!(board[bor1][j][i + 1][0] == 2 || (topBoard == eqTopBoard && board[bor2][j][i + 1][0] == 2))) {
									cellDraw[6] = true;
									cellDraw[5] = true;
									cellDraw[7] = true;
								}
							}
							
							if (j > xStart) {
								if (!(board[bor1][j - 1][i][0] == 2 || (topBoard == eqTopBoard && board[bor2][j - 1][i][0] == 2))) {
									cellDraw[0] = true;
									cellDraw[3] = true;
									cellDraw[5] = true;
								}
							}
							
							if (j < xEnd) {
								if (!(board[bor1][j + 1][i][0] == 2 || (topBoard == eqTopBoard && board[bor2][j + 1][i][0] == 2))) {
									cellDraw[2] = true;
									cellDraw[4] = true;
									cellDraw[7] = true;
								}
							}
							
							// (corners)
							if (j > xStart && i > yStart) {
								if (!(board[bor1][j - 1][i - 1][0] == 2 || (topBoard == eqTopBoard && board[bor2][j - 1][i - 1][0] == 2)))
									cellDraw[0] = true;
							} 
							
							if (j < xEnd && i > yStart) {
								if (!(board[bor1][j + 1][i - 1][0] == 2 || (topBoard == eqTopBoard && board[bor2][j + 1][i - 1][0] == 2)))
									cellDraw[2] = true;
							}
							
							if (j > xStart && i < yEnd) {
								if (!(board[bor1][j - 1][i + 1][0] == 2 || (topBoard == eqTopBoard && board[bor2][j - 1][i + 1][0] == 2)))
									cellDraw[5] = true;
							}
							
							if (j < xEnd && i < yEnd) {
								if (!(board[bor1][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && board[bor2][j + 1][i + 1][0] == 2)))
									cellDraw[7] = true;
							}
					
					
							// the actual drawing
							if (cellDraw[0]) {
								wallCellingPtr.setTextureRect(IntRect(12, 12, 7, 7));
								wallCellingPtr.setPosition(j * 120, (i + 3) * 120 - 284 + 60 + tempBoard1Push);
								okno.draw(wallCellingPtr);
							}
							
							if (cellDraw[2]) {
								wallCellingPtr.setTextureRect(IntRect(19, 12, 7, 7));
								wallCellingPtr.setPosition(j * 120 + 92, (i + 3) * 120 + 60 - 284 + tempBoard1Push);
								okno.draw(wallCellingPtr);
							}
							
							if (cellDraw[5]) {
								wallCellingPtr.setTextureRect(IntRect(30, 5, 7, 7));
								wallCellingPtr.setPosition(j * 120, (i + 3) * 120 + 60 - 192 + tempBoard1Push);
								okno.draw(wallCellingPtr);
							}
							
							if (cellDraw[7]) {
								wallCellingPtr.setTextureRect(IntRect(26, 12, 7, 7));
								wallCellingPtr.setPosition(j * 120 + 92, (i + 3) * 120 + 60 - 192 + tempBoard1Push);
								okno.draw(wallCellingPtr);
							}
							
							
							if (cellDraw[1]) {
								wallCellingPtr.setTextureRect(IntRect(12, 0, 18, 6));
								wallCellingPtr.setPosition(j * 120 + 24, (i + 3) * 120 + 60 - 284 + tempBoard1Push);
								okno.draw(wallCellingPtr);
							}
							
							if (cellDraw[6]) {
								wallCellingPtr.setTextureRect(IntRect(12, 6, 18, 6));
								wallCellingPtr.setPosition(j * 120 + 24, (i + 3) * 120 + 60 - 188 + tempBoard1Push);
								okno.draw(wallCellingPtr);
							}
							
							if (cellDraw[3]) {
								wallCellingPtr.setTextureRect(IntRect(0, 0, 6, 18));
								wallCellingPtr.setPosition(j * 120, (i + 3) * 120 + 60 - 260 + tempBoard1Push);
								okno.draw(wallCellingPtr);
							}
							
							if (cellDraw[4]) {
								wallCellingPtr.setTextureRect(IntRect(6, 0, 6, 18));
								wallCellingPtr.setPosition(j * 120 + 96, (i + 3) * 120 + 60 - 260 + tempBoard1Push);
								okno.draw(wallCellingPtr);
							}
						}
					}
				}
			}
		}
		
		
		
		// ---=== draw the player ===---
		if (gracz.cords[1] == i && gracz.cords[0] >= 0 && gracz.cords[0] < xEnd && gracz.cords[1] < yEnd)
			gracz.drawAll();
		
		if (gracz.ashCords[1] == i && gracz.ashCords[0] >= 0 && gracz.ashCords[0] < xEnd && gracz.ashCords[1] < yEnd)
			gracz.drawAsh();
		
		
		
		// drawing torches
		if (topBoard != 2) {
			for (int j = 0; j < torches.size(); j++) {
				if (torches[j].pos[1] == i) {
					torches[j].controll(8, 8);
					
					// setting texture 
					if (torches[j].wall != 2) {
						if (torches[j].wall != 3)
							torchS.setTextureRect (IntRect((torches[j].animation / 8) * 30, torches[j].wall * 30, 30, 30));
						else 
							torchS.setTextureRect (IntRect((torches[j].animation / 8) * 30, 2 * 30, 30, 30));
					}
					
					else 
						torchS.setTextureRect (IntRect((torches[j].animation / 8) * 30, 0, 30, 30));
					
					torchS.setPosition (torches[j].pos[0] * 120, (torches[j].pos[1] + 2) * 120 + board1Push);
					
					if (torches[j].wall == 0)
						torchS.move (0, -120);
					else if (torches[j].wall == 1 || torches[j].wall == 3)
						torchS.move (0, -60);
						
					okno.draw (torchS);
				}
			}
		}
		
		if (topBoard != 1) {
			for (int j = 0; j < torches2.size(); j++) {
				if (torches2[j].pos[1] == i) {
					torches2[j].controll(9, 24);
					
					// setting the lamps
					torchZ.setTextureRect (IntRect(0, torches2[j].wall * 30, 30, 30));					
					torchZ.setPosition (torches2[j].pos[0] * 120, (torches2[j].pos[1] + 5) * 120 - board1Push);
					
					if (torches2[j].wall == 0)
						torchZ.move (0, -120);
					else if (torches2[j].wall == 1 || torches2[j].wall == 3)
						torchZ.move (0, -60);
						
					okno.draw (torchZ);
				}
			}
				
		}
	}
	
	
	// --== Adding black wall to cover moving boards on the bottom ==--
	block.setTextureRect(IntRect(120, 0, 30, 60));
	
	for (int i = yEnd + 2; i < yEnd + 4; i++) {
		for (int j = xStart; j < xEnd + 1; j++) {
			block.setPosition(j * 120, (i + 3) * 120);
			okno.draw(block);
		}
	}
	
	
	// --== MANAGING THE LIGHT AND THE DARK ==--
	if (topBoard != 2) {
		for (int j = 0; j < torches.size(); j++) {
			
			for (int k = 0; k < 3; k++) {
				light.setRadius ((6 * torches[j].ligRad) + (60 * k));
				light.setOrigin (light.getRadius(), light.getRadius());
				light.setPosition (torches[j].pos[0] * 120 + 60, (torches[j].pos[1] + 2) * 120 + board1Push - 60);
				
				if (torches[j].wall == 0)
					light.move (0, -120);
				else if (torches[j].wall == 1 || torches[j].wall == 3)
					light.move (0, -60);
				
				if (torches[j].wall == 1)
					light.move (36, 0);
				else if (torches[j].wall == 3) 
					light.move (-36, 0);
				
				light.move (0, -16);
				
				okno.draw (light);
			}
		}
	}
	
	
	if (topBoard != 1) {
		for (int j = 0; j < torches2.size(); j++) {
			
			for (int k = 0; k < 3; k++) {
				light2.setRadius ((6 * torches2[j].ligRad) + (60 * k));
				light2.setOrigin (light2.getRadius(), light2.getRadius());
				light2.setPosition (torches2[j].pos[0] * 120 + 60, (torches2[j].pos[1] + 5) * 120 - board1Push - 60);
				
				if (torches2[j].wall == 0)
					light2.move (0, -120);
				else if (torches2[j].wall == 1 || torches2[j].wall == 3)
					light2.move (0, -60);
				
				if (torches2[j].wall == 1)
					light2.move (44, -8);
				else if (torches2[j].wall == 3) 
					light2.move (-44, -8);
				
				light2.move (0, -4);
				
				okno.draw (light2);
			}
		}
	}
	
	// this shit is a fucking terminator to your pc
	
	darknessS.setTexture (darknessT.getTexture());
	darknessS.setPosition (view.getCenter().x - (okno.getSize().x / 2), view.getCenter().y - (okno.getSize().y / 2));
	darknessS.setColor (Color (255, 255, 255, 40));
	okno.draw (darknessS);
	
	
	
	
	
	// drawing the celling while exiting board
	if (topBoard == 2) 
		frameChoose[0] = 1;
	else
		frameChoose[0] = 0;
	
	cellWide.setTextureRect(IntRect(107 * frameChoose[0], 0, 107, 107));
	if (topBoard == 1)
		cellHig.setTexture(topHig1);
	else
		cellHig.setTexture(topHig2);
	cellHig.setScale(sf::Vector2f(18, 18));
	cellHig.setOrigin(0, cellHig.getLocalBounds().height);
	
	
	if (bigCellDraw == 1) {
		if (aniCyrculation == 0)
			topPush = 0;	
		
		cellWide.setPosition(view.getCenter().x - (okno.getSize().x / 2), view.getCenter().y - (okno.getSize().y / 2) + topPush);
		topPush += 96;
	}
	
	else if (bigCellDraw == 2) {
		if (aniCyrculation == 0)
			topPush = 0;	
		
		cellHig.setPosition(view.getCenter().x + (okno.getSize().x / 2) - topPush, view.getCenter().y + (okno.getSize().y / 2));
		topPush += 96;
	}
	
	else if (bigCellDraw == 3) {
		if (aniCyrculation == 0)
			topPush = 0;	
		
		cellWide.setPosition(view.getCenter().x - (okno.getSize().x / 2), view.getCenter().y + (okno.getSize().y / 2) + 1920 - topPush);
		topPush += 96;
	}
	
	else if (bigCellDraw == 4) {
		if (aniCyrculation == 0)
			topPush = 0;	
		
		cellHig.setPosition(view.getCenter().x - ((okno.getSize().x / 2) * 3) + topPush, view.getCenter().y + (okno.getSize().y / 2));
		topPush += 96;
	}
	
	
	if (bigCellDraw == 1 || bigCellDraw == 3) 
		okno.draw(cellWide);
	
	if (bigCellDraw == 2 || bigCellDraw == 4) 
		okno.draw(cellHig);
}

void partyMode () {
	static RectangleShape lights (Vector2f (okno.getSize().x, okno.getSize().y));
	static int colours[3], status = 0;
	
	if (aniCyrculation % 12 == 0) status++;
	status %= 6;
	
	
	// changing colours
	if (status == 0) {
		colours[0] = 255;
		colours[1] = 0;
		colours[2] = 0;
	}
	
	else if (status == 1) {
		colours[0] = 128;
		colours[1] = 128;
	}
	
	else if (status == 2) {
		colours[0] = 0;
		colours[1] = 255;
	}
	
	else if (status == 3) {
		colours[1] = 128;
		colours[2] = 128;
	}
	
	else if (status == 4) {
		colours[1] = 0;
		colours[2] = 255;
	}
	
	else if (status == 5) {
		colours[2] = 128;
		colours[0] = 128;
	}
	
	
	lights.setFillColor (Color (colours[0], colours[1], colours[2], 96));
	lights.setPosition (view.getCenter().x - (okno.getSize().x / 2), view.getCenter().y - (okno.getSize().y / 2));
	
	okno.draw (lights);
}


