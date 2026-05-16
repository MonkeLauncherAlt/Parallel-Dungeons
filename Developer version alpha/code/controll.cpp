#include "controll.h"
#include "board_gen.h"
#include "player.h"


void setBoard (int board[][50][50][3]) {
	if (board[0][gracz.cords[0]][gracz.cords[1]][0] == 4 && (gracz.cords[0] <= 0 || gracz.cords[0] >= boardSize - 1 || gracz.cords[1] <= 0 || gracz.cords[1] >= boardSize - 1)) {
    	if (bigCellDraw == 0)
    	    aniCyrculation = 0;
    	
    	if (gracz.cords[0] <= 0) 
    		bigCellDraw = 4;
		
		else if (gracz.cords[0] >= boardSize - 1) 
			bigCellDraw = 2;
		
		else if (gracz.cords[1] <= 0) 
			bigCellDraw = 1;
		
		else if (gracz.cords[1] >= boardSize - 1) 
			bigCellDraw = 3;
	} 
	
	
	if (aniCyrculation == 21 && bigCellDraw != 0) {
		
		// create maze
    	if (boardType == "grinder") {
	    	boardSize = rand() % 16 + 15;
	    	
	    	StarterWall = maze(boardSize, StarterWall);
	    	
		}
	}
	
	if (aniCyrculation == 40 && bigCellDraw != 0) bigCellDraw = 0;
}
