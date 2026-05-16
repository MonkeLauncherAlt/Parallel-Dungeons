#include "main_header.h"

void preprocessing () {
    okno.setFramerateLimit(60);
    okno.setVerticalSyncEnabled(true);
    
    srand(time(NULL));
    
    gracz.cords[0] = -2;
    StarterWall = rand() % 4;
    loadToDraw();
}

void setBoard () {
	if (board[0][gracz.cords[0]][gracz.cords[1]][0] == 4 && (gracz.cords[0] <= 0 || gracz.cords[0] >= boardSizeX - 1 || gracz.cords[1] <= 0 || gracz.cords[1] >= boardSizeY - 1)) {
    	if (bigCellDraw == 0)
    	    aniCyrculation = 0;
    	
    	if (gracz.cords[0] <= 0) 
    		bigCellDraw = 4;
		
		else if (gracz.cords[0] >= boardSizeX - 1) 
			bigCellDraw = 2;
		
		else if (gracz.cords[1] <= 0) 
			bigCellDraw = 1;
		
		else if (gracz.cords[1] >= boardSizeY - 1) 
			bigCellDraw = 3;
	} 
	
	
	if (aniCyrculation == 21 && bigCellDraw != 0) {
		
		// create maze
    	if (boardType == "grinder") {
	    	boardSizeX = rand() % 16 + 16;
	    	boardSizeY = rand() % 16 + 16;
	    	
	    	StarterWall = maze(boardSizeX, boardSizeY, StarterWall);
	    	themeEditBoard (1, 6, boardSizeX, boardSizeY);
	    	boardUpdate (0, boardSizeX, 0, boardSizeY);
	    	
		}
	}
	
	if (aniCyrculation == 40 && bigCellDraw != 0) bigCellDraw = 0;
}

void doorReaction () {
	
	for (int i = 0; i < doorList.size(); i++) {
		for (int j = 0; j < doorNumbersSize; j++) {
			boardUpdateDoors (doorList[i].positionX, doorList[i].positionY, doorNumbers[j]);
		}
	}
	
}

void processing () {
    aniCyrculation++;
    aniCyrculation %= 5040;
    
    
    // ---=== set of functions that have to run when we generate the new board ===---
    
	setBoard ();		
	
    // ---=== character actions ===---
    
    viewCenter[0] = gracz.getPosition().x + 38;
    viewCenter[1] = gracz.getPosition().y - 74;
    
    if (viewCenter[0] < okno.getSize().x / 2) viewCenter[0] = okno.getSize().x / 2;
    else if (viewCenter[0] > 120 * boardSizeX - (okno.getSize().x / 2)) viewCenter[0] = 120 * boardSizeX - (okno.getSize().x / 2);
    
    if (viewCenter[1] < 0 || viewCenter[1] < (okno.getSize().y / 2) - 300) viewCenter[1] = (okno.getSize().y / 2) - 300;
    else if (viewCenter[1] > 120 * boardSizeY - (okno.getSize().y / 2)) viewCenter[1] = 120 * boardSizeY - (okno.getSize().y / 2);
    
    
    view.setCenter(viewCenter[0], viewCenter[1]);
    
    
    gracz.modeCheck();
    gracz.cordControll();

    if (gracz.getMode() == "move")
        gracz.move();
    else if (gracz.getMode() == "dash")
        gracz.dash();
    else if (gracz.getMode() == "jump")
    	gracz.jump(viewCenter);

    gracz.collision();
    gracz.shadow ();
}

