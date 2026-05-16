#include "main_header.h"

void loadToDraw () {
	
	// setting textures etc.
	wood.loadFromFile("obrazy/bloki/floor_base.png");
	dark.loadFromFile("obrazy/bloki/shadow.png");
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
	
	blockTextures[2].loadFromFile ("obrazy/bloki/texture id 2.png");
	blockTextures[7].loadFromFile ("obrazy/bloki/texture id 7.png");
	blockTextures[9].loadFromFile ("obrazy/bloki/texture id 9.png");
	
	
	blocks[2].setTexture (blockTextures[2]);
	blocks[2].setScale (Vector2f (4, 4));
	
	blocks[7].setTexture (blockTextures[7]);
	blocks[7].setScale (Vector2f (4, 4));
	
	blocks[9].setTexture (blockTextures[9]);
	blocks[9].setScale (Vector2f (4, 4));
	
	
	
	flor.setTexture(wood);
	flor.setScale(sf::Vector2f(4, 4));
	flor.setOrigin(0, (flor.getLocalBounds().height) / 2);
	
	shadow.setTexture(dark);
	shadow.setScale(sf::Vector2f(4, 4));
	shadow.setOrigin(0, shadow.getLocalBounds().height);
	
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

void boardUpdateDoors (int x, int y, int blockID) {
	
	// checking whether to open or close the doors
	for (int l = 1; l < 3; l++) {
		
		if (board[l][x][y][0] == blockID && aniCyrculation % 3 == 0) {
			
			
			// up and down
			if (doorList[board[l][x][y][1]].direction == 0 || doorList[board[l][x][y][1]].direction == 2) {
				if (doorList[board[l][x][y][1]].openable && gracz.cords[0] == x && (gracz.cords[1] == y || gracz.cords[1] + 1 == y || gracz.cords[1] - 1 == y)) {
					if (doorList[board[l][x][y][1]].state < 5) doorList[board[l][x][y][1]].state++;
				}
				
				else if (doorList[board[l][x][y][1]].closeable) {
					if (doorList[board[l][x][y][1]].state > 0) doorList[board[l][x][y][1]].state--;
				}
			}
			
			
			// left and right
			if (doorList[board[l][x][y][1]].direction == 1 || doorList[board[l][x][y][1]].direction == 3) {
				if (doorList[board[l][x][y][1]].openable && gracz.cords[1] == y && (gracz.cords[0] == x || gracz.cords[0] + 1 == x || gracz.cords[0] - 1 == x)) {
					if (doorList[board[l][x][y][1]].state < 5) doorList[board[l][x][y][1]].state++;
				}
				
				else if (doorList[board[l][x][y][1]].closeable) {
					if (doorList[board[l][x][y][1]].state > 0) doorList[board[l][x][y][1]].state--;
				}
			}
			
			
		}
	}
}

void boardUpdateWalls (int x, int y, int blockID) {
	
	bool boki[4], rogi[4];
	int sumaBokow, sumaRogow;
	int bokiInBinary, rogiInBinary;
	int k, output;
	
	int bor0, bor1, eqBor;
	
	
	// the for loop for all the 3 boards
	for (int l = 0; l < 3; l++) {
		
		if (l == 0) {
			bor0 = 0;
			bor1 = 1;
		}
		else if (l == 1) {
			bor0 = 1;
			bor1 = 0;
		}
		else {
			bor0 = 2;
			bor1 = 2;
		}
		eqBor = (l / 2) + 1;
		
		
		// the actual calculating
		if (board[bor0][x][y][0] == blockID) {
			
			
			for (int i = 0; i < 4; i++) {
				boki[i] = false;
				rogi[i] = false;
			}
			
			// checking if there are walls around
			if (y > 0) {
				if (!(board[bor0][x][y - 1][0] == blockID || (topBoard == eqBor && board[bor1][x][y - 1][0] == blockID))) {
					rogi[0] = true;
					rogi[1] = true; 
					boki[0] = true;
				}	
			}
			if (x < boardSizeX - 1) {
				if (!(board[bor0][x + 1][y][0] == blockID || (topBoard == eqBor && board[bor1][x + 1][y][0] == blockID))) {
					rogi[1] = true;
					rogi[2] = true; 
					boki[1] = true;
				}	
			}
			if (y < boardSizeY - 1) {
				if (!(board[bor0][x][y + 1][0] == blockID || (topBoard == eqBor && board[bor1][x][y + 1][0] == blockID))) {
					rogi[2] = true;
					rogi[3] = true; 
					boki[2] = true;
				}	
			}
			if (x > 0) {
				if (!(board[bor0][x - 1][y][0] == blockID || (topBoard == eqBor && board[bor1][x - 1][y][0] == blockID))) {
					rogi[3] = true;
					rogi[0] = true; 
					boki[3] = true;
				}	
			}
			
			if (x > 0 && y > 0) {
				if (!(board[bor0][x - 1][y - 1][0] == blockID || (topBoard == eqBor && board[bor1][x - 1][y - 1][0] == blockID))) 
					rogi[0] = true;
			}
			if (y > 0 && x < boardSizeX - 1) {
				if (!(board[bor0][x + 1][y - 1][0] == blockID || (topBoard == eqBor && board[bor1][x + 1][y - 1][0] == blockID))) 
					rogi[1] = true;
			}
			if (x < boardSizeX - 1 && y < boardSizeY - 1) {
				if (!(board[bor0][x + 1][y + 1][0] == blockID || (topBoard == eqBor && board[bor1][x + 1][y + 1][0] == blockID))) 
					rogi[2] = true;
			}
			if (y < boardSizeY - 1 && x > 0) {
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
			if (y >= boardSizeY - 2) output += 400;
			
			else if (board[bor0][x][y + 1][0] == blockID || (topBoard == eqBor && board[bor1][x][y + 1][0] == blockID)) output += 400;
			
			else {
				if (boki[1]) output += 100;
				if (boki[3]) output += 200;
			}
			
			
			board[bor0][x][y][1] = output;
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
			
			
			for (int k = 0; k < wallNumbersSize; k++) {
				boardUpdateWalls (j, i, wallNumbers[k]);
			}
			
			
			
			// --== THE DOORS ON BOARDS 1 AND 2
			for (int k = 0; k < doorNumbersSize; k++) {
				boardUpdateDoors (j, i, doorNumbers[k]);
			}
			
			    	
				
				
				
		}
	}
}


void drawDoorLike (int blockID, int x, int y, int layer) {
	bool canWeDraw;
	short n, m;
	
	blocks[blockID].setColor (Color (255, 255, 255, 255));
	
	if (layer == 1 && board[1][x][y][0] == blockID && topBoard != 2) {
		
		blocks[blockID].setPosition (x * 120, y * 120 + board1Push);
		
		
		canWeDraw = true;
		if ((board[0][x][y + 1][2] == 0 && tableIncludes (wallNumbers, wallNumbersSize, board[0][x][y + 1][0])) || 
			(topBoard == 1 && tableIncludes (wallNumbers, wallNumbersSize, board[1][x][y + 1][0]) && board[1][x][y][2] == 0)) canWeDraw = false;
		if (y == boardSizeY - 1) canWeDraw = true;
		
		
		n = 30; m = 45;
		
		
		if (canWeDraw) {
			blocks[blockID].setTextureRect (IntRect ((doorList[board[1][x][y][1]].state + 6 * doorList[board[1][x][y][1]].direction) % 12 * 30, 
													(doorList[board[1][x][y][1]].state + 6 * doorList[board[1][x][y][1]].direction) / 12 * 75 + n, 30, m));
			blocks[blockID].setOrigin (0, m);
			okno.draw (blocks[blockID]);
		}
		
		
		
		blocks[blockID].move (0, -(m * 4));
		
		blocks[blockID].setTextureRect (IntRect ((doorList[board[1][x][y][1]].state + 6 * doorList[board[1][x][y][1]].direction) % 12 * 30, 
												(doorList[board[1][x][y][1]].state + 6 * doorList[board[1][x][y][1]].direction) / 12 * 75, 30, n));
		blocks[blockID].setOrigin (0, n);
		okno.draw (blocks[blockID]);
	}
	
	else if (layer == 2 && board[2][x][y][0] == blockID && topBoard != 1) {
		
		blocks[blockID].setPosition (x * 120, y * 120 - board1Push + 360);
		
		
		canWeDraw = true;
		if (tableIncludes (wallNumbers, wallNumbersSize, board[2][x][y + 1][0]) && board[2][x][y + 1][2] == 0) canWeDraw = false;
		if (y == boardSizeY - 1) canWeDraw = true;
		
		
		n = 30; m = 45;
		
		
		if (canWeDraw) {
			blocks[blockID].setTextureRect (IntRect ((doorList[board[2][x][y][1]].state + 6 * doorList[board[2][x][y][1]].direction) % 12 * 30, 
													(doorList[board[2][x][y][1]].state + 6 * doorList[board[2][x][y][1]].direction) / 12 * 75 + n, 30, m));
			blocks[blockID].setOrigin (0, m);
			okno.draw (blocks[blockID]);
		}
		
		
				
		blocks[blockID].move (0, - (m * 4));
		
		blocks[blockID].setTextureRect (IntRect ((doorList[board[2][x][y][1]].state + 6 * doorList[board[2][x][y][1]].direction) % 12 * 30, 
												(doorList[board[2][x][y][1]].state + 6 * doorList[board[2][x][y][1]].direction) / 12 * 75, 30, n));
		blocks[blockID].setOrigin (0, n);
		okno.draw (blocks[blockID]);
	}
}

void drawWallLike (int blockID, int x, int y, int layer) {
	
	bool canWeDraw;
	
	if (layer == 0) {
		
		
		// --== controlling trancsparency on board[0][][][2] and board[1][][][2]==--
		if (topBoard != 2) {
			if ((gracz.cords[0] == x && y - 1 == gracz.cords[1]) || (gracz.cords[0] == x - 1 && y - 1 == gracz.cords[1] && (board[0][x - 1][y][0] == blockID || board[1][x - 1][y][0] == blockID) && board[0][x][y - 1][0] != blockID && board[1][x][y - 1][0] != blockID)) {
				if (board[0][x][y][0] == blockID && board[0][x][y][2] < 5 && aniCyrculation % 2 == 0) board[0][x][y][2]++;
				if (board[1][x][y][0] == blockID && board[1][x][y][2] < 5 && aniCyrculation % 2 == 0) board[1][x][y][2]++;
			}
			
			else {
				if (board[0][x][y][0] == blockID && board[0][x][y][2] > 0 && aniCyrculation % 2 == 0) board[0][x][y][2]--;
				if (board[1][x][y][0] == blockID && board[1][x][y][2] > 0 && aniCyrculation % 2 == 0) board[1][x][y][2]--;
			}
		}
		
		
		
		// controlling trancsparency on board[2][][][2]
		if (topBoard != 1) {
			if ((gracz.cords[0] == x && y - 1 == gracz.cords[1]) || (gracz.cords[0] == x - 1 && y - 1 == gracz.cords[1] && board[2][x - 1][y][0] == blockID && board[2][x][y - 1][0] != blockID)) {
				if (board[2][x][y][0] == blockID && board[2][x][y][2] < 5 && aniCyrculation % 2 == 0) board[2][x][y][2]++;
			}
			
			else {
				if (board[2][x][y][0] == blockID && board[2][x][y][2] > 0 && aniCyrculation % 2 == 0) board[2][x][y][2]--;
			}
		}
		
		
	}
	
		
	
	
	 
	// --== drawing on all the boards ==--
	
	// board[0][][][]
	if (layer == 0 && board[0][x][y][0] == blockID && topBoard != 2) {
				
		blocks[blockID].setColor(Color (255, 255, 255, 255));
		blocks[blockID].setPosition(x * 120, y * 120);
		
		
		// floor under wall
		if (board[0][x][y][2] != 0) {
			blocks[blockID].setTextureRect (IntRect (210, 150, 30, 30));
			blocks[blockID].setOrigin (0, 30);
			okno.draw (blocks[blockID]);
		}
		
		
		
		// wall
		blocks[blockID].setColor(Color (255, 255, 255, 255 - (28 * (board[0][x][y][2]))));
		
		canWeDraw = true;
		if (tableIncludes (wallNumbers, wallNumbersSize, board[0][x][y + 1][0]) || (topBoard == 1 && tableIncludes (wallNumbers, wallNumbersSize, board[1][x][y + 1][0]))) canWeDraw = false;
		if (y == boardSizeY - 1) canWeDraw = true;
		
		if (canWeDraw) {
			if (board[0][x][y][1] / 400 == 1) blocks[blockID].setTextureRect (IntRect (0, 0, 30, 45));
			else blocks[blockID].setTextureRect (IntRect (240, board[0][x][y][1] / 100 * 45, 30, 45));
			
			blocks[blockID].setOrigin (0, 45);
			okno.draw (blocks[blockID]);
		}
			
		
		// celling
		blocks[blockID].move (0, -180);
		blocks[blockID].setTextureRect (IntRect ((board[0][x][y][1] % 100) % 8 * 30, (board[0][x][y][1] % 100) / 8 * 30, 30, 30));
		blocks[blockID].setOrigin (0, 30);
		okno.draw (blocks[blockID]);
	}
	
	
	// board[1][][][]
	else if (layer == 1 && board[1][x][y][0] == blockID && topBoard != 2) {
				
		blocks[blockID].setColor(Color (255, 255, 255, 255));
		blocks[blockID].setPosition(x * 120, y * 120 + board1Push);
		
		
		// floor under wall
		if (board[1][x][y][2] != 0) {
			blocks[blockID].setTextureRect (IntRect (210, 150, 30, 30));
			blocks[blockID].setOrigin (0, 30);
			okno.draw (blocks[blockID]);
		}
		
		
		
		// wall
		blocks[blockID].setColor(Color (255, 255, 255, 255 - (28 * (board[1][x][y][2]))));
		
		canWeDraw = true;
		if (tableIncludes (wallNumbers, wallNumbersSize, board[0][x][y + 1][0]) || (topBoard == 1 && tableIncludes (wallNumbers, wallNumbersSize, board[1][x][y + 1][0]))) canWeDraw = false;
		
		if (canWeDraw) {
			if (board[1][x][y][1] / 400 == 1) blocks[blockID].setTextureRect (IntRect (0, 0, 30, 45));
			else blocks[blockID].setTextureRect (IntRect (240, board[1][x][y][1] / 100 * 45, 30, 45));
			
			blocks[blockID].setOrigin (0, 45);
			okno.draw (blocks[blockID]);
		}
			
		
		// celling
		canWeDraw = true;
		if (board1Push > 179 && (tableIncludes (normalFloorNumbers, normalFloorNumbersSize, board[0][x][y][0]) || tableIncludes (jumperFloorNumbers, jumperFloorNumbersSize, board[0][x][y][0]))) canWeDraw = false;
		
		if (canWeDraw) {
			blocks[blockID].move (0, -180);
			blocks[blockID].setTextureRect (IntRect ((board[1][x][y][1] % 100) % 8 * 30, (board[1][x][y][1] % 100) / 8 * 30, 30, 30));
			blocks[blockID].setOrigin (0, 30);
			okno.draw (blocks[blockID]);
		}
	}
	
	
	// board[2][][][]
	else if (layer == 2 && board[2][x][y][0] == blockID && topBoard != 1 && !(topBoard == 0 && y == boardSizeY - 1)) {
				
		blocks[blockID].setColor(Color (255, 255, 255, 255));
		blocks[blockID].setPosition(x * 120, y * 120 - board1Push + 360);
		
		
		// floor under wall
		if (board[2][x][y][2] != 0) {
			blocks[blockID].setTextureRect (IntRect (210, 150, 30, 30));
			blocks[blockID].setOrigin (0, 30);
			okno.draw (blocks[blockID]);
		}
		
		
		
		// wall
		blocks[blockID].setColor(Color (255, 255, 255, 255 - (28 * (board[2][x][y][2]))));
		
		canWeDraw = true;
		if (tableIncludes (wallNumbers, wallNumbersSize, board[2][x][y + 1][0])) canWeDraw = false;
		if (y == boardSizeY - 1) canWeDraw = true;
		
		if (canWeDraw) {
			if (board[2][x][y][1] / 400 == 1) blocks[blockID].setTextureRect (IntRect (0, 0, 30, 45));
			else blocks[blockID].setTextureRect (IntRect (240, board[2][x][y][1] / 100 * 45, 30, 45));
			
			blocks[blockID].setOrigin (0, 45);
			okno.draw (blocks[blockID]);
		}
			
		
		// celling
		canWeDraw = true;
		if (board1Push <= 160 || (topBoard != 2 && tableIncludes (wallNumbers, wallNumbersSize, board[0][x][y][0]))) canWeDraw = false;
		
		if (canWeDraw) {
			blocks[blockID].move (0, -180);
			blocks[blockID].setTextureRect (IntRect ((board[2][x][y][1] % 100) % 8 * 30, (board[2][x][y][1] % 100) / 8 * 30, 30, 30));
			blocks[blockID].setOrigin (0, 30);
			okno.draw (blocks[blockID]);
		}
	}
}

void drawBoard (int sizeX, int sizeY, int viewCenter[]) {
	
	/*
		Before we get Into the drawing
		
		what I tried to achieve is drawing everything layer by layer
		not only from the blocks in the distance to these on the very bottom
		but also based on the height etc
		means i'm drawing the floor forst, than player, torches and finally walls
		
		also as you will see soon
		I'm not trying to make the code easy to read
		I know what is written here
		(no I don't)
		so the only thing I care about is length of the whole file
		
		Enjoy!
	*/
	
	
	// -----===== DRAWING THE board =====-----
	
	int xStart, xEnd, yStart, yEnd;
	int a;
	int frameChoose[2];
	static int topPush;
	
	int whTor[2];
	CircleShape light, light2;
	Sprite lightS, darknessS;
	
	Sprite doorPtr;
	
	
	darknessT.clear (Color::Black);
	
	light.setFillColor (Color (200, 112, 15, 15));
	light2.setFillColor (Color (230, 202, 109, 9));
	
	
	// preparing size for drawing
	drawSize[0] = viewCenter[0] / 120 - ((okno.getSize().x / 120 + 2) / 2);
    drawSize[1] = viewCenter[0] / 120 + ((okno.getSize().x / 120 + 2) / 2);
    drawSize[2] = viewCenter[1] / 120 - ((okno.getSize().y / 120 + 4) / 2);
    drawSize[3] = viewCenter[1] / 120 + ((okno.getSize().y / 120 + 6) / 2);
    
    for (int i = 0; i < 2; i++) {
    	if (drawSize[i] < 0) drawSize[i] = 0;
    	if (drawSize[i] > boardSizeX - 1) drawSize[i] = boardSizeX - 1;
	}
	
	for (int i = 2; i < 4; i++) {
    	if (drawSize[i] < 0) drawSize[i] = 0;
    	if (drawSize[i] > boardSizeY - 1) drawSize[i] = boardSizeY - 1;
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
					flor.setPosition(j * 120, i * 120);
					okno.draw(flor);
				}
				
				
				// drawing cracked flor
				else if (board[0][j][i][0] == 3) {
					jumper.setPosition(j * 120, i * 120);
					okno.draw(jumper);
				}
				
				/*
				// generaly adding some shade between walls and flor. This is where pope will hide
				if (((board[0][j][i - 1][0] == 2 || (board[1][j][i - 1][0] == 2 && board1Push < 240)) || (board[1][j][i - 1][0] == 6 && (topBoard == 0 || topBoard == 1) && board1Push < 240) || (((board[2][j][i - 1][0] == 2 || board[2][j][i - 1][0] == 6) && (topBoard == 2 || topBoard == 0) && board1Push > 120)) || (board[0][j][i - 1][0] == 4 || board[0][j][i - 1][0] == 5)) && (board[0][j][i][0] == 1 || board[0][j][i][0] == 3) && !(topBoard == 2 && board[2][j][i][0] == 2) && !(topBoard == 1 && board[1][j][i][0] == 2)) {
					shadow.setPosition(j * 120, i * 120 - 60);
					if (board[0][j][i - 1][0] == 4 || board[0][j][i - 1][0] == 5) 
						shadow.move (0, -60);
						
					okno.draw(shadow);
				}
				*/
			}
			
			
			// ---=== ALL THE DOORS DRAWING ===---
			
			for (int m = 1; m < 3; m++) {
				for (int g = 0; g < doorNumbersSize; g++) {
					drawDoorLike (doorNumbers[g], j, i, m);
				}
			}
			
			
			// drawing o-stations (maybe chests in the future or some sort of altars of source code)
			
			if (board[1][j][i][0] == 5 && topBoard != 2) {
				station.setPosition(j * 120, i * 120 + board1Push);
				okno.draw(station);
			}
			
			if (board[2][j][i][0] == 5 && topBoard != 1 && !(topBoard == 0 && i == yEnd)) {
				stationDark.setPosition(j * 120, i * 120 - board1Push + 360);
				okno.draw(stationDark);
			}
			
			
			
			// ---=== ALL THE WALLS DRAWING ===---
			
			for (int m = 0; m < 3; m++) {
				for (int g = 0; g < wallNumbersSize; g++) {
					drawWallLike (wallNumbers[g], j, i, m);
				}
			}
		}
		
		
		
		// ---=== draw the player ===---
		if (gracz.cords[1] == i && gracz.cords[0] >= 0 && gracz.cords[0] < xEnd && gracz.cords[1] < yEnd)
			gracz.drawAll();
		
		if (gracz.ashCords[1] == i && gracz.ashCords[0] >= 0 && gracz.ashCords[0] < xEnd && gracz.ashCords[1] < yEnd)
			gracz.drawAsh();
			
	}
	
	
	// --== Adding black wall to cover moving boards on the bottom ==--
	Sprite wallBlock;
	if (topBoard == 2)wallBlock = blocks[7];
	else wallBlock = blocks[2];
	
	wallBlock.setTextureRect(IntRect(0, 0, 30, 45));
	
	for (int i = yEnd + 2; i < yEnd + 5; i++) {
		for (int j = xStart; j < xEnd + 1; j++) {
			wallBlock.setPosition(j * 120, (i - 1) * 120);
			okno.draw(wallBlock);
		}
	}
	
	// this shit is a fucking terminator to your pc (actually it is not)
	// (the previous set of retarded torches made my pc smoke weed every day)
	
	darknessT.clear(Color::Black);
	darknessT.display();
	
	darknessS.setTexture (darknessT.getTexture());
	darknessS.setPosition (view.getCenter().x - (okno.getSize().x / 2), view.getCenter().y - (okno.getSize().y / 2));
	darknessS.setColor (Color (255, 255, 255, 0));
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
	
	// epilepsia status has been updated
	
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


