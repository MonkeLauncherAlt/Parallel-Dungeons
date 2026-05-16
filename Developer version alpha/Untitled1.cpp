/* 
	here is the wall drawing byt drcondensed
	it is just for me to see how it went
	
	im'a put in some sort of functions to let my ide minimalise them 
*/


void drawing0 () {
	
	
	// actual drawing everything
	if (board[0][j][i][0] == 2 && topBoard != 2) {
		block.setPosition(j * 120, (i + 3) * 120 + 0);
		wallBottom.setPosition(j * 120, (i + 3) * 120 + 0);

		// drawing under te wall
		if (board[0][j][i][2] != 0)
			okno.draw(wallBottom);
		
		// setting transparency
		if (0 < j) {
			block.setColor(Color (255, 255, 255, 255 - (28 * (board[mobBor][j][i][2]))));
			celling.setColor(Color (255, 255, 255, 255 - (28 * (board[mobBor][j][i][2]))));
		}
		
		// the actual wall drawing (only wall not celling)
		if (((board[0][j][i + 1][0] != 2 && (board[1][j][i + 1][0] != 2 || topBoard == 0)) || i == yEnd) && xStart < j) {
			
			for (int k = 0; k < 8; k++)
				wallChoose[k] = false;
			
			// checking neighbouring walls
			if (board[0][j - 1][i][0] == 2) wallChoose[0] = true;
			if (board[0][j - 1][i + 1][0] == 2) wallChoose[1] = true;
			if (board[0][j + 1][i][0] == 2) wallChoose[2] = true;
			
			if (board[1][j - 1][i][0] == 2) wallChoose[4] = true;
			if (board[1][j - 1][i + 1][0] == 2) wallChoose[5] = true;
			if (board[1][j + 1][i][0] == 2) wallChoose[6] = true;
			
			// picking the propper wall
			if (i >= yEnd) 
				block.setTextureRect(IntRect(120, 0, 30, 60));
			else if (((wallChoose[0] || (topBoard == 1 && wallChoose[4])) && !(wallChoose[1] || (topBoard == 1 && wallChoose[5]))) && ((wallChoose[2] || (topBoard == 1 && wallChoose[6])) && !(board[0][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[1][j + 1][i + 1][0] == 2)))))
				block.setTextureRect(IntRect(0, 0, 30, 60));
			else if (((wallChoose[0] || (topBoard == 1 && wallChoose[4])) && !(wallChoose[1] || (topBoard == 1 && wallChoose[5]))) && (!(wallChoose[2] || (topBoard == 1 && wallChoose[6])) || (board[0][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[1][j + 1][i + 1][0] == 2)))))
				block.setTextureRect(IntRect(30, 0, 30, 60));
			else if ((!(wallChoose[0] || (topBoard == 1 && wallChoose[4])) || (wallChoose[1] || (topBoard == 1 && wallChoose[5]))) && ((wallChoose[2] || (topBoard == 1 && wallChoose[6])) && !(board[0][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[1][j + 1][i + 1][0] == 2)))))
				block.setTextureRect(IntRect(60, 0, 30, 60));
			else if ((!(wallChoose[0] || (topBoard == 1 && wallChoose[4])) || (wallChoose[1] || (topBoard == 1 && wallChoose[5]))) && (!(wallChoose[2] || (topBoard == 1 && wallChoose[6])) || (board[0][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[1][j + 1][i + 1][0] == 2)))))
				block.setTextureRect(IntRect(90, 0, 30, 60));
				
			
			okno.draw(block);
		}
		
		
		else if (board[0][j][i + 1][0] != 2 && j == xStart) {
	
			for (int k = 0; k < 8; k++)
				wallChoose[k] = false;
			
			if (board[0][j + 1][i][0] == 2) wallChoose[2] = true;
			
			if (board[1][j + 1][i][0] == 2) wallChoose[6] = true;
			
			// picking propper wall (but if j == 0 then j - 1 breaks the board0)
			if (i == yEnd)
				block.setTextureRect(IntRect(120, 0, 30, 60));
			else if ((wallChoose[2] || (topBoard == 1 && wallChoose[6])) && !(board[0][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[1][j + 1][i + 1][0] == 2))))
				block.setTextureRect(IntRect(60, 0, 30, 60));
			else if (!(wallChoose[2] || (topBoard == 1 && wallChoose[6])) || (board[0][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[1][j + 1][i + 1][0] == 2))))
				block.setTextureRect(IntRect(90, 0, 30, 60));
			
			okno.draw(block);
		}
		
		
		
		// the whole drawing - celling thing .. idk I just hate school to much (yeah lol the code
		
		
		block.setTextureRect(IntRect(120, 0, 30, 30));
		block.move(0, -120);
		okno.draw(block);
		
		for (int k = 0; k < 8; k++) {
			cellDraw[k] = false;
		}
		
		
		// setting to true if variables don't cross the board "walls" (would mess up the whole memory)
		
		// (walls)
		if (i > yStart) {
			if (!(board[0][j][i - 1][0] == 2 || (topBoard == 1 && board[1][j][i - 1][0] == 2))) {
				cellDraw[1] = true;
				cellDraw[0] = true;
				cellDraw[2] = true;
			}
		}
		
		if (i < yEnd) {
			if (!(board[0][j][i + 1][0] == 2 || (topBoard == 1 && board[1][j][i + 1][0] == 2))) {
				cellDraw[6] = true;
				cellDraw[5] = true;
				cellDraw[7] = true;
			}
		}
		
		if (j > xStart) {
			if (!(board[0][j - 1][i][0] == 2 || (topBoard == 1 && board[1][j - 1][i][0] == 2))) {
				cellDraw[0] = true;
				cellDraw[3] = true;
				cellDraw[5] = true;
			}
		}
		
		if (j < xEnd) {
			if (!(board[0][j + 1][i][0] == 2 || (topBoard == 1 && board[1][j + 1][i][0] == 2))) {
				cellDraw[2] = true;
				cellDraw[4] = true;
				cellDraw[7] = true;
			}
		}
		
		// (corners)
		if (j > xStart && i > yStart) {
			if (!(board[0][j - 1][i - 1][0] == 2 || (topBoard == 1 && board[1][j - 1][i - 1][0] == 2)))
				cellDraw[0] = true;
		} 
		
		if (j < xEnd && i > yStart) {
			if (!(board[0][j + 1][i - 1][0] == 2 || (topBoard == 1 && board[1][j + 1][i - 1][0] == 2)))
				cellDraw[2] = true;
		}
		
		if (j > xStart && i < yEnd) {
			if (!(board[0][j - 1][i + 1][0] == 2 || (topBoard == 1 && board[1][j - 1][i + 1][0] == 2)))
				cellDraw[5] = true;
		}
		
		if (j < xEnd && i < yEnd) {
			if (!(board[0][j + 1][i + 1][0] == 2 || (topBoard == 1 && board[1][j + 1][i + 1][0] == 2)))
				cellDraw[7] = true;
		}


		// the actual drawing
		if (cellDraw[0]) {
			celling.setTextureRect(IntRect(12, 12, 7, 7));
			celling.setPosition(j * 120, (i + 3) * 120 - 284 + 0);
			okno.draw(celling);
		}
		
		if (cellDraw[2]) {
			celling.setTextureRect(IntRect(19, 12, 7, 7));
			celling.setPosition(j * 120 + 92, (i + 3) * 120 - 284 + 0);
			okno.draw(celling);
		}
		
		if (cellDraw[5]) {
			celling.setTextureRect(IntRect(30, 5, 7, 7));
			celling.setPosition(j * 120, (i + 3) * 120 - 192 + 0);
			okno.draw(celling);
		}
		
		if (cellDraw[7]) {
			celling.setTextureRect(IntRect(26, 12, 7, 7));
			celling.setPosition(j * 120 + 92, (i + 3) * 120 - 192 + 0);
			okno.draw(celling);
		}
		
		
		if (cellDraw[1]) {
			celling.setTextureRect(IntRect(12, 0, 18, 6));
			celling.setPosition(j * 120 + 24, (i + 3) * 120 - 284 + 0);
			okno.draw(celling);
		}
		
		if (cellDraw[6]) {
			celling.setTextureRect(IntRect(12, 6, 18, 6));
			celling.setPosition(j * 120 + 24, (i + 3) * 120 - 188 + 0);
			okno.draw(celling);
		}
		
		if (cellDraw[3]) {
			celling.setTextureRect(IntRect(0, 0, 6, 18));
			celling.setPosition(j * 120, (i + 3) * 120 - 260 + 0);
			okno.draw(celling);
		}
		
		if (cellDraw[4]) {
			celling.setTextureRect(IntRect(6, 0, 6, 18));
			celling.setPosition(j * 120 + 96, (i + 3) * 120 - 260 + 0);
			okno.draw(celling);
		}
	}
	
	
}

void drawing1 () {
	
	
	// actual drawing everything
	
	if (board[1][j][i][0] == 2 && topBoard != 2) {
		block.setPosition(j * 120, (i + 3) * 120 + board1Push);
		wallBottom.setPosition(j * 120, (i + 3) * 120 + board1Push);

		// drawing under te wall
		if (board[mobBor][j][i][2] != 0)
			okno.draw(wallBottom);
		
		// setting transparency
		if (0 < j) {
			block.setColor(Color (255, 255, 255, 255 - (28 * (board[mobBor][j][i][2]))));
			celling.setColor(Color (255, 255, 255, 255 - (28 * (board[mobBor][j][i][2]))));
		}
		
		// the actual wall drawing (only wall not celling)
		if (((board[0][j][i + 1][0] != 2 && board[1][j][i + 1][0] != 2) || i == yEnd) && xStart < j) {
			
			for (int k = 0; k < 8; k++)
				wallChoose[k] = false;
			
			// checking neighbouring walls
			if (board[1][j - 1][i][0] == 2) wallChoose[0] = true;
			if (board[1][j - 1][i + 1][0] == 2) wallChoose[1] = true;
			if (board[1][j + 1][i][0] == 2) wallChoose[2] = true;
			
			if (board[0][j - 1][i][0] == 2) wallChoose[4] = true;
			if (board[0][j - 1][i + 1][0] == 2) wallChoose[5] = true;
			if (board[0][j + 1][i][0] == 2) wallChoose[6] = true;
			
			// picking the propper wall
			if (i >= yEnd) 
				block.setTextureRect(IntRect(120, 0, 30, 60));
			else if (((wallChoose[0] || (topBoard == 1 && wallChoose[4])) && !(wallChoose[1] || (topBoard == 1 && wallChoose[5]))) && ((wallChoose[2] || (topBoard == 1 && wallChoose[6])) && !(board[1][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[0][j + 1][i + 1][0] == 2)))))
				block.setTextureRect(IntRect(0, 0, 30, 60));
			else if (((wallChoose[0] || (topBoard == 1 && wallChoose[4])) && !(wallChoose[1] || (topBoard == 1 && wallChoose[5]))) && (!(wallChoose[2] || (topBoard == 1 && wallChoose[6])) || (board[1][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[0][j + 1][i + 1][0] == 2)))))
				block.setTextureRect(IntRect(30, 0, 30, 60));
			else if ((!(wallChoose[0] || (topBoard == 1 && wallChoose[4])) || (wallChoose[1] || (topBoard == 1 && wallChoose[5]))) && ((wallChoose[2] || (topBoard == 1 && wallChoose[6])) && !(board[1][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[0][j + 1][i + 1][0] == 2)))))
				block.setTextureRect(IntRect(60, 0, 30, 60));
			else if ((!(wallChoose[0] || (topBoard == 1 && wallChoose[4])) || (wallChoose[1] || (topBoard == 1 && wallChoose[5]))) && (!(wallChoose[2] || (topBoard == 1 && wallChoose[6])) || (board[1][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[0][j + 1][i + 1][0] == 2)))))
				block.setTextureRect(IntRect(90, 0, 30, 60));
				
			
			okno.draw(block);
		}
		
		
		else if (board[1][j][i + 1][0] != 2 && j == xStart) {
	
			for (int k = 0; k < 8; k++)
				wallChoose[k] = false;
			
			if (board[1][j + 1][i][0] == 2) wallChoose[2] = true;
			
			if (board[0][j + 1][i][0] == 2) wallChoose[6] = true;
			
			// picking propper wall (but if j == 0 then j - 1 breaks the board0)
			if (i == yEnd)
				block.setTextureRect(IntRect(120, 0, 30, 60));
			else if ((wallChoose[2] || (topBoard == 1 && wallChoose[6])) && !(board[1][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[0][j + 1][i + 1][0] == 2))))
				block.setTextureRect(IntRect(60, 0, 30, 60));
			else if (!(wallChoose[2] || (topBoard == 1 && wallChoose[6])) || (board[1][j + 1][i + 1][0] == 2 || (topBoard == 1 && (board[0][j + 1][i + 1][0] == 2))))
				block.setTextureRect(IntRect(90, 0, 30, 60));
			
			okno.draw(block);
		}
		
		
		
		// the whole drawing - celling thing .. idk I just hate school to much (yeah lol the code
		
		if (!(board1Push > 239 && (board[0][j][i][0] == 1 || board[0][j][i][0] == 3))) {
			
			block.setTextureRect(IntRect(120, 0, 30, 30));
			block.move(0, -120);
			okno.draw(block);
			
			for (int k = 0; k < 8; k++) {
				cellDraw[k] = false;
			}
			
			
			// setting to true if variables don't cross the board "walls" (would mess up the whole memory)
			
			// (walls)
			if (i > yStart) {
				if (!(board[1][j][i - 1][0] == 2 || (topBoard == 1 && board[0][j][i - 1][0] == 2))) {
					cellDraw[1] = true;
					cellDraw[0] = true;
					cellDraw[2] = true;
				}
			}
			
			if (i < yEnd) {
				if (!(board[1][j][i + 1][0] == 2 || (topBoard == 1 && board[0][j][i + 1][0] == 2))) {
					cellDraw[6] = true;
					cellDraw[5] = true;
					cellDraw[7] = true;
				}
			}
			
			if (j > xStart) {
				if (!(board[1][j - 1][i][0] == 2 || (topBoard == 1 && board[0][j - 1][i][0] == 2))) {
					cellDraw[0] = true;
					cellDraw[3] = true;
					cellDraw[5] = true;
				}
			}
			
			if (j < xEnd) {
				if (!(board[1][j + 1][i][0] == 2 || (topBoard == 1 && board[0][j + 1][i][0] == 2))) {
					cellDraw[2] = true;
					cellDraw[4] = true;
					cellDraw[7] = true;
				}
			}
			
			// (corners)
			if (j > xStart && i > yStart) {
				if (!(board[1][j - 1][i - 1][0] == 2 || (topBoard == 1 && board[0][j - 1][i - 1][0] == 2)))
					cellDraw[0] = true;
			} 
			
			if (j < xEnd && i > yStart) {
				if (!(board[1][j + 1][i - 1][0] == 2 || (topBoard == 1 && board[0][j + 1][i - 1][0] == 2)))
					cellDraw[2] = true;
			}
			
			if (j > xStart && i < yEnd) {
				if (!(board[1][j - 1][i + 1][0] == 2 || (topBoard == 1 && board[0][j - 1][i + 1][0] == 2)))
					cellDraw[5] = true;
			}
			
			if (j < xEnd && i < yEnd) {
				if (!(board[1][j + 1][i + 1][0] == 2 || (topBoard == 1 && board[0][j + 1][i + 1][0] == 2)))
					cellDraw[7] = true;
			}
	
	
			// the actual drawing
			if (cellDraw[0]) {
				celling.setTextureRect(IntRect(12, 12, 7, 7));
				celling.setPosition(j * 120, (i + 3) * 120 - 284 + board1Push);
				okno.draw(celling);
			}
			
			if (cellDraw[2]) {
				celling.setTextureRect(IntRect(19, 12, 7, 7));
				celling.setPosition(j * 120 + 92, (i + 3) * 120 - 284 + board1Push);
				okno.draw(celling);
			}
			
			if (cellDraw[5]) {
				celling.setTextureRect(IntRect(30, 5, 7, 7));
				celling.setPosition(j * 120, (i + 3) * 120 - 192 + board1Push);
				okno.draw(celling);
			}
			
			if (cellDraw[7]) {
				celling.setTextureRect(IntRect(26, 12, 7, 7));
				celling.setPosition(j * 120 + 92, (i + 3) * 120 - 192 + board1Push);
				okno.draw(celling);
			}
			
			
			if (cellDraw[1]) {
				celling.setTextureRect(IntRect(12, 0, 18, 6));
				celling.setPosition(j * 120 + 24, (i + 3) * 120 - 284 + board1Push);
				okno.draw(celling);
			}
			
			if (cellDraw[6]) {
				celling.setTextureRect(IntRect(12, 6, 18, 6));
				celling.setPosition(j * 120 + 24, (i + 3) * 120 - 188 + board1Push);
				okno.draw(celling);
			}
			
			if (cellDraw[3]) {
				celling.setTextureRect(IntRect(0, 0, 6, 18));
				celling.setPosition(j * 120, (i + 3) * 120 - 260 + board1Push);
				okno.draw(celling);
			}
			
			if (cellDraw[4]) {
				celling.setTextureRect(IntRect(6, 0, 6, 18));
				celling.setPosition(j * 120 + 96, (i + 3) * 120 - 260 + board1Push);
				okno.draw(celling);
			}
		}
	}
	
	
}

void drawing2 () {
	
	
	// actual drawing everything
	if (stIf) {
		if (board[2][j][i][0] == 2 && topBoard != notEqTopBoard) {
			wallPtr.setPosition(j * 120, (i + 3) * 120 + 360 - board1Push);
			wallBottomPtr.setPosition(j * 120, (i + 3) * 120 + 360 - board1Push);
	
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
				if (board[2][j - 1][i][0] == 2) wallChoose[0] = true;
				if (board[2][j - 1][i + 1][0] == 2) wallChoose[1] = true;
				if (board[2][j + 1][i][0] == 2) wallChoose[2] = true;
				
				if (board[2][j - 1][i][0] == 2) wallChoose[4] = true;
				if (board[2][j - 1][i + 1][0] == 2) wallChoose[5] = true;
				if (board[2][j + 1][i][0] == 2) wallChoose[6] = true;
				
				// picking the propper wall
				if (i >= yEnd) 
					wallPtr.setTextureRect(IntRect(120, 0, 30, 60));
				else if (((wallChoose[0] || (topBoard == eqTopBoard && wallChoose[4])) && !(wallChoose[1] || (topBoard == eqTopBoard && wallChoose[5]))) && ((wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) && !(board[2][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[2][j + 1][i + 1][0] == 2)))))
					wallPtr.setTextureRect(IntRect(0, 0, 30, 60));
				else if (((wallChoose[0] || (topBoard == eqTopBoard && wallChoose[4])) && !(wallChoose[1] || (topBoard == eqTopBoard && wallChoose[5]))) && (!(wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) || (board[2][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[2][j + 1][i + 1][0] == 2)))))
					wallPtr.setTextureRect(IntRect(30, 0, 30, 60));
				else if ((!(wallChoose[0] || (topBoard == eqTopBoard && wallChoose[4])) || (wallChoose[1] || (topBoard == eqTopBoard && wallChoose[5]))) && ((wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) && !(board[2][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[2][j + 1][i + 1][0] == 2)))))
					wallPtr.setTextureRect(IntRect(60, 0, 30, 60));
				else if ((!(wallChoose[0] || (topBoard == eqTopBoard && wallChoose[4])) || (wallChoose[1] || (topBoard == eqTopBoard && wallChoose[5]))) && (!(wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) || (board[2][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[2][j + 1][i + 1][0] == 2)))))
					wallPtr.setTextureRect(IntRect(90, 0, 30, 60));
					
				
				okno.draw(wallPtr);
			}
			
			
			else if (board[2][j][i + 1][0] != 2 && j == xStart) {
		
				for (int k = 0; k < 8; k++)
					wallChoose[k] = false;
				
				if (board[2][j + 1][i][0] == 2) wallChoose[2] = true;
				
				if (board[2][j + 1][i][0] == 2) wallChoose[6] = true;
				
				// picking propper wall (but if j == 0 then j - 1 breaks the board0)
				if (i == yEnd)
					wallPtr.setTextureRect(IntRect(120, 0, 30, 60));
				else if ((wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) && !(board[2][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[2][j + 1][i + 1][0] == 2))))
					wallPtr.setTextureRect(IntRect(60, 0, 30, 60));
				else if (!(wallChoose[2] || (topBoard == eqTopBoard && wallChoose[6])) || (board[2][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && (board[2][j + 1][i + 1][0] == 2))))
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
					if (!(board[2][j][i - 1][0] == 2 || (topBoard == eqTopBoard && board[2][j][i - 1][0] == 2))) {
						cellDraw[1] = true;
						cellDraw[0] = true;
						cellDraw[2] = true;
					}
				}
				
				if (i < yEnd) {
					if (!(board[2][j][i + 1][0] == 2 || (topBoard == eqTopBoard && board[2][j][i + 1][0] == 2))) {
						cellDraw[6] = true;
						cellDraw[5] = true;
						cellDraw[7] = true;
					}
				}
				
				if (j > xStart) {
					if (!(board[2][j - 1][i][0] == 2 || (topBoard == eqTopBoard && board[2][j - 1][i][0] == 2))) {
						cellDraw[0] = true;
						cellDraw[3] = true;
						cellDraw[5] = true;
					}
				}
				
				if (j < xEnd) {
					if (!(board[2][j + 1][i][0] == 2 || (topBoard == eqTopBoard && board[2][j + 1][i][0] == 2))) {
						cellDraw[2] = true;
						cellDraw[4] = true;
						cellDraw[7] = true;
					}
				}
				
				// (corners)
				if (j > xStart && i > yStart) {
					if (!(board[2][j - 1][i - 1][0] == 2 || (topBoard == eqTopBoard && board[2][j - 1][i - 1][0] == 2)))
						cellDraw[0] = true;
				} 
				
				if (j < xEnd && i > yStart) {
					if (!(board[2][j + 1][i - 1][0] == 2 || (topBoard == eqTopBoard && board[2][j + 1][i - 1][0] == 2)))
						cellDraw[2] = true;
				}
				
				if (j > xStart && i < yEnd) {
					if (!(board[2][j - 1][i + 1][0] == 2 || (topBoard == eqTopBoard && board[2][j - 1][i + 1][0] == 2)))
						cellDraw[5] = true;
				}
				
				if (j < xEnd && i < yEnd) {
					if (!(board[2][j + 1][i + 1][0] == 2 || (topBoard == eqTopBoard && board[2][j + 1][i + 1][0] == 2)))
						cellDraw[7] = true;
				}
		
		
				// the actual drawing
				if (cellDraw[0]) {
					wallCellingPtr.setTextureRect(IntRect(12, 12, 7, 7));
					wallCellingPtr.setPosition(j * 120, (i + 3) * 120 - 284 + 360 - board1Push);
					okno.draw(wallCellingPtr);
				}
				
				if (cellDraw[2]) {
					wallCellingPtr.setTextureRect(IntRect(19, 12, 7, 7));
					wallCellingPtr.setPosition(j * 120 + 92, (i + 3) * 120 - 284 + 360 - board1Push);
					okno.draw(wallCellingPtr);
				}
				
				if (cellDraw[5]) {
					wallCellingPtr.setTextureRect(IntRect(30, 5, 7, 7));
					wallCellingPtr.setPosition(j * 120, (i + 3) * 120 - 192 + 360 - board1Push);
					okno.draw(wallCellingPtr);
				}
				
				if (cellDraw[7]) {
					wallCellingPtr.setTextureRect(IntRect(26, 12, 7, 7));
					wallCellingPtr.setPosition(j * 120 + 92, (i + 3) * 120 - 192 + 360 - board1Push);
					okno.draw(wallCellingPtr);
				}
				
				
				if (cellDraw[1]) {
					wallCellingPtr.setTextureRect(IntRect(12, 0, 18, 6));
					wallCellingPtr.setPosition(j * 120 + 24, (i + 3) * 120 - 284 + 360 - board1Push);
					okno.draw(wallCellingPtr);
				}
				
				if (cellDraw[6]) {
					wallCellingPtr.setTextureRect(IntRect(12, 6, 18, 6));
					wallCellingPtr.setPosition(j * 120 + 24, (i + 3) * 120 - 188 + 360 - board1Push);
					okno.draw(wallCellingPtr);
				}
				
				if (cellDraw[3]) {
					wallCellingPtr.setTextureRect(IntRect(0, 0, 6, 18));
					wallCellingPtr.setPosition(j * 120, (i + 3) * 120 - 260 + 360 - board1Push);
					okno.draw(wallCellingPtr);
				}
				
				if (cellDraw[4]) {
					wallCellingPtr.setTextureRect(IntRect(6, 0, 6, 18));
					wallCellingPtr.setPosition(j * 120 + 96, (i + 3) * 120 - 260 + 360 - board1Push);
					okno.draw(wallCellingPtr);
				}
			}
		}
	}
	
	
}


