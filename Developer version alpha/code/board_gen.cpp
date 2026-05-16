#include "board_gen.h"
#include "player.h"
#include "torch.h"

int maze (int size, int StarterWall) {
	
	int boardPath[50][50];
	bool clear;
	char dir;
	int x, y;
	int a, b, c;
	queue <int> pathCord;
	
	
	// setting all boards to one char
	for (int i = 0; i < 50; i++) {
		for (int j = 0; j < 50; j++) {
			board[0][j][i][0] = 0;
			board[1][j][i][0] = 2;
			board[2][j][i][0] = 2;
			boardPath[j][i] = 1;
		}
	}
	
	if (!(torches.empty())) {
		for (int i = 0; i < torches.size(); i = i) {
			torches.erase(torches.begin() + 1);
		}
	} 
	
	if (!(torches2.empty())) {
		for (int i = 0; i < torches2.size(); i = i) {
			torches2.erase(torches2.begin() + 1);
		}
	} 
	
	
	// --== setting outer walls ==--
	for (int i = 0; i < size; i++) {
		board[0][i][0][0] = 2;
		board[0][i][size - 1][0] = 2;
		board[0][0][i][0] = 2;
		board[0][size - 1][i][0] = 2;
	}
		
	
	
	// --== Creating random walls ==--
	for (int i = 0; i < size * size; i++) {
		for (int k = 0; k < 100; k++) {
			x = rand() % (size - 2) + 1;
			y = rand() % (size - 2) + 1;			
					
			a = 0;
			
			if (board[0][x][y - 1][0] == 2) a++;
			if (board[0][x + 1][y][0] == 2) a++;
			if (board[0][x][y + 1][0] == 2) a++;
			if (board[0][x - 1][y][0] == 2) a++;
			
			if (a == 1) 
				break;
		}
		
		// checking if these could be started
		if (a == 1) {
			if (board[0][x][y - 1][0] == 2 && board[0][x - 1][y + 1][0] == 0 && board[0][x + 1][y + 1][0] == 0)
				a = -1; 
			
			else if (board[0][x + 1][y][0] == 2 && board[0][x - 1][y - 1][0] == 0 && board[0][x - 1][y + 1][0] == 0) 
				a = -1; 
			
			else if (board[0][x][y + 1][0] == 2 && board[0][x - 1][y - 1][0] == 0 && board[0][x + 1][y - 1][0] == 0) 
				a = -1; 
			
			else if (board[0][x - 1][y][0] == 2 && board[0][x + 1][y + 1][0] == 0 && board[0][x + 1][y - 1][0] == 0) 
				a = -1;
		}				
		
		
		if (a == -1) {
			
			if (board[0][x][y - 1][0] == 2) dir = 's';
			else if (board[0][x + 1][y][0] == 2) dir = 'w';
			else if (board[0][x][y + 1][0] == 2) dir = 'n';
			else if (board[0][x - 1][y][0] == 2) dir = 'e';
			
			board[0][x][y][0] = 2;
			
			
			// the actual creation of the smaller walls
			for (int k = 0; k < (size / 3) * 2; k++) {
				
				// the end - no more possibility
				if (dir == 'n' && board[0][x - 2][y - 1][0] == 2 && (board[0][x - 1][y - 2][0] == 2 || board[0][x + 1][y - 2][0] == 2 || board[0][x][y - 2][0] == 2) && board[0][x + 2][y - 1][0] == 2) 
					break;
					
				if (dir == 'e' && board[0][x + 1][y - 2][0] == 2 && (board[0][x + 2][y - 1][0] == 2 || board[0][x + 2][y + 1][0] == 2 || board[0][x + 2][y][0] == 2) && board[0][x + 1][y - 2][0] == 2)
					break;
				
				if (dir == 's' && board[0][x + 2][y + 1][0] == 2 && (board[0][x + 1][y + 2][0] == 2 || board[0][x - 1][y + 2][0] == 2 || board[0][x][y + 2][0] == 2) && board[0][x - 2][y + 1][0] == 2)
					break;
				
				if (dir == 'w' && board[0][x - 1][y + 2][0] == 2 && (board[0][x - 2][y + 1][0] == 2 || board[0][x - 2][y - 1][0] == 2 || board[0][x - 2][y][0] == 2) && board[0][x - 1][y - 2][0] == 2)
					break;
					
					
				// check if the area is clear
				clear = true;
				
				if (dir == 'n') {
					if (board[0][x - 1][y - 1][0] != 0 || board[0][x - 1][y - 2][0] != 0 || board[0][x][y - 2][0] != 0 || board[0][x + 1][y - 2][0] != 0 || board[0][x + 1][y - 1][0] != 0) 
						clear = false;
				}
				
				else if (dir == 'e') {
					if (board[0][x + 1][y - 1][0] != 0 || board[0][x + 2][y - 1][0] != 0 || board[0][x + 2][y][0] != 0 || board[0][x + 2][y + 1][0] != 0 || board[0][x + 1][y + 1][0] != 0)
						clear = false;
				}
				
				else if (dir == 's') {
					if (board[0][x + 1][y + 1][0] != 0 || board[0][x + 1][y + 2][0] != 0 || board[0][x][y + 2][0] != 0 || board[0][x - 1][y + 2][0] != 0 || board[0][x - 1][y + 1][0] != 0)
						clear = false;
				}
				
				else if (dir == 'w') {
					if (board[0][x - 1][y + 1][0] != 0 || board[0][x - 2][y + 1][0] != 0 || board[0][x - 2][y][0] != 0 || board[0][x - 2][y - 1][0] != 0 || board[0][x - 1][y - 1][0] != 0)
						clear = false;
				}
				
				// just a bit of random turning (to break down the pattern)
				if (rand() % (size / 3) == 0) clear = false;
				
				
				// moving forward if it is clear
				if (clear) {
					if (dir == 'n') y--;
					else if (dir == 'e') x++;
					else if (dir == 's') y++;
					else if (dir == 'w') x--;
					
					board[0][x][y][0] = 2;
				}
				
				
				// if it is not clear we turn left or right randomly
				else {
					b = rand() % 2;
					
					if (b == 0) {
						if (dir == 'n') dir = 'e';
						else if (dir == 'e') dir = 's';
						else if (dir == 's') dir = 'w';
						else if (dir == 'w') dir = 'n';
					}
					
					else {
						if (dir == 'n') dir = 'w';
						else if (dir == 'e') dir = 'n';
						else if (dir == 's') dir = 'e';
						else if (dir == 'w') dir = 's';
					}
				}
			}
		}
	}
	
	
	
	// swapping some repetitive blocks
	for (int i = 0; i < (size - 3); i++) {
		for (int j = 0; j < (size - 3); j++) {
			
			// vertical
			if (board[0][j][i][0] == 2 && board[0][j][i + 1][0] == 2 && board[0][j][i + 2][0] == 2 && board[0][j][i + 3][0] == 2 && board[0][j + 3][i][0] == 2 && board[0][j + 3][i + 1][0] == 2 && board[0][j + 3][i + 2][0] == 2 && board[0][j + 3][i + 3][0] == 2) {
				if (board[0][j + 1][i][0] == 2 && board[0][j + 1][i + 1][0] == 0 && board[0][j + 1][i + 2][0] == 2 && board[0][j + 1][i + 3][0] == 0 && board[0][j + 2][i][0] == 0 && board[0][j + 2][i + 1][0] == 0 && board[0][j + 2][i + 2][0] == 0 && board[0][j + 2][i + 3][0] == 0) 
					swap (board[0][j + 1][i + 2][0], board[0][j + 2][i + 2][0]);
				
				else if (board[0][j + 1][i][0] == 0 && board[0][j + 1][i + 1][0] == 0 && board[0][j + 1][i + 2][0] == 0 && board[0][j + 1][i + 3][0] == 0 && board[0][j + 2][i][0] == 2 && board[0][j + 2][i + 1][0] == 0 && board[0][j + 2][i + 2][0] == 2 && board[0][j + 2][i + 3][0] == 0) 
					swap (board[0][j + 1][i + 2][0], board[0][j + 2][i + 2][0]);
			}
			
			// horizontal
			else if (board[0][j][i][0] == 2 && board[0][j + 1][i][0] == 2 && board[0][j + 2][i][0] == 2 && board[0][j + 3][i][0] == 2 && board[0][j][i + 3][0] == 2 && board[0][j + 1][i + 3][0] == 2 && board[0][j + 2][i + 3][0] == 2 && board[0][j + 3][i + 3][0] == 2) {
				if (board[0][j][i + 1][0] == 0 && board[0][j + 1][i + 1][0] == 0 && board[0][j + 2][i + 1][0] == 0 && board[0][j + 3][i + 1][0] == 0 && board[0][j][i + 2][0] == 2 && board[0][j + 1][i + 2][0] == 0 && board[0][j + 2][i + 2][0] == 2 && board[0][j + 3][i + 2][0] == 0) 
					swap(board[0][j + 2][i + 1][0], board[0][j + 2][i + 2][0]);
				
				else if (board[0][j][i + 1][0] == 2 && board[0][j + 1][i + 1][0] == 0 && board[0][j + 2][i + 1][0] == 2 && board[0][j + 3][i + 1][0] == 0 && board[0][j][i + 2][0] == 0 && board[0][j + 1][i + 2][0] == 0 && board[0][j + 2][i + 2][0] == 0 && board[0][j + 3][i + 2][0] == 0) 
					swap(board[0][j + 2][i + 1][0], board[0][j + 2][i + 2][0]);
			}
		}
	}
	
	
	
	// setting road type (for each block: corner, streight_1, streight_2)
	for (int i = 1; i < (size - 1); i++) {
		for (int j = 1; j < (size - 1); j++) {
			a = 0;
			
			if (board[0][j][i - 1][0] == 0 || board[0][j][i - 1][0] == 10) a++;
			if (board[0][j + 1][i][0] == 0 || board[0][j + 1][i][0] == 10) a++;
			if (board[0][j][i + 1][0] == 0 || board[0][j][i + 1][0] == 10) a++;
			if (board[0][j - 1][i][0] == 0 || board[0][j - 1][i][0] == 10) a++;
			
			if (a == 2 && board[0][j + 1][i][0] != board[0][j - 1][i][0] && board[0][j][i - 1][0] != board[0][j][i + 1][0] && board[0][j][i][0] == 0)
				board[0][j][i][0] = 10;
			
			else if (a > 2 && board[0][j][i][0] == 0)
				board[0][j][i][0] = 10;
		}
	}
	
	
	for (int i = 1; i < size - 1; i++) {
		for (int j = 1; j < size - 1; j++) {
			
			if (board[0][j][i][0] == 10) {
				
				// push up (No. I don't want you to exercise)
				x = j;
				y = i;
				
				if (board[0][x][y - 1][0] == 0) {
					a = rand() % 2;
					
					do {
						y--;
						if (a == 0) 
							board[0][x][y][0] = -1;
						else
							board[0][x][y][0] = -2;
					} while (board[0][x][y - 1][0] == 0);
				}
				
				// push right
				x = j;
				y = i;
				
				if (board[0][x + 1][y][0] == 0) {
					a = rand() % 2;
					
					do {
						x++;
						if (a == 0) 
							board[0][x][y][0] = -1;
						else
							board[0][x][y][0] = -2;
					} while (board[0][x + 1][y][0] == 0);
				}
				
				// push down
				x = j;
				y = i;
				
				if (board[0][x][y + 1][0] == 0) {
					a = rand() % 2;
					
					x = j;
					y = i;
					
					do {
						y++;
						if (a == 0) 
							board[0][x][y][0] = -1;
						else 
							board[0][x][y][0] = -2;
					} while (board[0][x][y + 1][0] == 0);
				}
				
				// push left
				x = j;
				y = i;
				
				if (board[0][x - 1][y][0] == 0) {
					a = rand() % 2;
					
					x = j;
					y = i;
					
					do {
						x--;
						if (a == 0) 
							board[0][x][y][0] = -1;
						else 
							board[0][x][y][0] = -2;
					} while (board[0][x - 1][y][0] == 0);
				}
			}
		}
	}
	
	
	// fixing hole problems
	for (int i = 1; i < size - 1; i++) {
		for (int j = 1; j < size - 1; j++) {
			if (board[0][j][i][0] == 0) board[0][j][i][0] = 2;
		}
	}
	
	
	// moving data to two separate boards
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			if (board[0][j][i][0] == -1) 
				board[1][j][i][0] = 0;
				
			else if (board[0][j][i][0] == -2)
				board[2][j][i][0] = 0;
				
			else if (board[0][j][i][0] == 10) {
				board[1][j][i][0] = 3;
				board[2][j][i][0] = 3;
			}
		}
	}
	
	
	
	// making hole for entrance (this will not stay)
	if (StarterWall == 0) y = 0;
	else if (StarterWall == 1) x = size - 1;
	else if (StarterWall == 2) y = size - 1;
	else if (StarterWall == 3) x = 0;
	
	if (StarterWall == 0) {
		do {
			x = rand() % (size - 2) + 1;
		} while (board[1][x][y + 1][0] != 3);
	}
	
	else if (StarterWall == 2) {
		do {
			x = rand() % (size - 2) + 1;
		} while (board[1][x][y - 1][0] != 3);
	}
	
	else if (StarterWall == 1) {
		do {
			y = rand() % (size - 2) + 1;
		} while (board[1][x - 1][y][0] != 3);
	}
	
	else if (StarterWall == 3) {
		do {
			y = rand() % (size - 2) + 1;
		} while (board[1][x + 1][y][0] != 3);
	}
	
	
	// making hole for exit 
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			if (board[0][j][i][0] == 2) boardPath[j][i] = 1;
			else boardPath[j][i] = 0;
		}
	}
	
	boardPath[x][y] = 2;
	pathCord.push(y * size + x);
	
	a = 2;
	
	while (pathCord.size() > 0) {
		a++;
		b = pathCord.size();
		
		for (int i = 0; i < b; i++) {
			x = pathCord.front() % size;
			y = pathCord.front() / size;
			
			if (boardPath[x][y - 1] == 0) {
				pathCord.push((y - 1) * size + x);
				boardPath[x][y - 1] = a;
			}
			
			if (boardPath[x + 1][y] == 0) {
				pathCord.push(y * size + (x + 1));
				boardPath[x + 1][y] = a;
			}
			
			if (boardPath[x][y + 1] == 0) {
				pathCord.push((y + 1) * size + x);
				boardPath[x][y + 1] = a;
			}
			
			if (boardPath[x - 1][y] == 0) {
				pathCord.push(y * size + (x - 1));
				boardPath[x - 1][y] = a;
			}
			
			pathCord.pop();
		}
	}
	
	a = 0;
	for (int i = 1; i < size - 1; i++) {
		if (boardPath[i][1] > a) {
			x = i;
			y = 1;
			a = boardPath[i][1];
		}
		
		if (boardPath[i][size - 2] > a) {
			x = i;
			y = size - 2;
			a = boardPath[i][size - 2];
		}
		
		if (boardPath[1][i] > a) {
			x = 1;
			y = i;
			a = boardPath[1][i];
		}
		
		if (boardPath[size - 2][i] > a) {
			x = size - 2;
			y = i;
			a = boardPath[size - 2][i];
		}
	}
	
	b = StarterWall;
	
	
	if (x == 1) {
		StarterWall = 1;
		x--;
	}
	
	else if (x == size - 2) {
		StarterWall = 3;
		x++;
	}
	
	else if (y == 1) {
		StarterWall = 2;
		y--;
	}
	
	else if (y == size - 2) {
		StarterWall = 0;
		y++;
	}
	
	board[0][x][y][0] = 4;
	board[1][x][y][0] = 4;
	board[2][x][y][0] = 4;
	
	
	
	// setting hole for entrance (deffinitely)
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			if (board[0][j][i][0] == 2) boardPath[j][i] = 1;
			else boardPath[j][i] = 0;
		}
	}
	
	boardPath[x][y] = 2;
	pathCord.push(y * size + x);
	
	a = 2;
	
	while (pathCord.size() > 0) {
		a++;
		c = pathCord.size();
		
		for (int i = 0; i < c; i++) {
			x = pathCord.front() % size;
			y = pathCord.front() / size;
			
			if (boardPath[x][y - 1] == 0) {
				pathCord.push((y - 1) * size + x);
				boardPath[x][y - 1] = a;
			}
			
			if (boardPath[x + 1][y] == 0) {
				pathCord.push(y * size + (x + 1));
				boardPath[x + 1][y] = a;
			}
			
			if (boardPath[x][y + 1] == 0) {
				pathCord.push((y + 1) * size + x);
				boardPath[x][y + 1] = a;
			}
			
			if (boardPath[x - 1][y] == 0) {
				pathCord.push(y * size + (x - 1));
				boardPath[x - 1][y] = a;
			}
			
			pathCord.pop();
		}
	}
	
	a = 0;
	for (int i = 1; i < size - 1; i++) {
		if (boardPath[i][1] > a && b == 0) {
			x = i;
			y = 1;
			a = boardPath[i][1];
		}
		
		if (boardPath[i][size - 2] > a && b == 2) {
			x = i;
			y = size - 2;
			a = boardPath[i][size - 2];
		}
		
		if (boardPath[1][i] > a && b == 3) {
			x = 1;
			y = i;
			a = boardPath[1][i];
		}
		
		if (boardPath[size - 2][i] > a && b == 1) {
			x = size - 2;
			y = i;
			a = boardPath[size - 2][i];
		}
	}
	
	board[0][x][y][0] = 3;
	board[1][x][y][0] = 3;
	board[2][x][y][0] = 3;
	
	if (b == 3) x--;
	else if (b == 1) x++;
	else if (b == 0) y--;
	else if (b == 2) y++;
	
	board[0][x][y][0] = 5;
	board[1][x][y][0] = 5;
	board[2][x][y][0] = 5;
	
	
	// setting the player on the board
	if (y == 0)
		gracz.setPosition(x * 120 + 32, (y + 3) * 120);
	
	else if (x == size - 1)
		gracz.setPosition(x * 120, (y + 3) * 120 - 32);
	
	else if (y == size - 1)
		gracz.setPosition(x * 120 + 32, (y + 1) * 120 + 60);
	
	else if (x == 0)
		gracz.setPosition((x + 1) * 120 + 32, (y + 3) * 120 - 32);	
	
	
	
	// creating small treasure rooms on boards (1 and 2)
	for (int l = 1; l < 3; l++) {
		
		a = size / 15;
		if (a == 0) a++;
		
		
		for (int b = 0; b < a; b++) {
			for (int i = 0; i < (size * 8); i++) {
				x = rand() % (size - 4) + 1;
				y = rand() % (size - 4) + 1;
				
				clear = true;
				
				for (int j = y; j <= y + 2; j++) {
					for (int k = x; k <= x + 2; k++) {
						
						if (board[l][k][j][0] != 2) {
							clear = false;
							break;
						}
					}
				}
				
				if (clear) {
					for (int j = y; j <= y + 2; j++) {
						for (int k = x; k <= x + 2; k++) {
							
							board[l][k][j][0] = 0;
						}
					}
					
					board[l][x + 1][y + 1][0] = 6;
					
					
					// if room is not connected to any path than draw one
					if (board[l][x][y - 1][0] != 2 || board[l][x + 1][y - 1][0] != 2 || board[l][x + 2][y - 1][0] != 2)
						clear = false;
					else if (board[l][x - 1][y][0] != 2 || board[l][x - 1][y + 1][0] != 2 || board[l][x - 1][y + 2][0] != 2)
						clear = false;
					else if (board[l][x + 3][y][0] != 2 || board[l][x + 3][y + 1][0] != 2 || board[l][x + 3][y + 2][0] != 2)
						clear = false;
					else if (board[l][x][y + 3][0] != 2 || board[l][x + 1][y + 3][0] != 2 || board[l][x + 2][y + 3][0] != 2)
						clear = false;
					
					
					if (clear) {
						
						// set path direction
						a = rand() % 2;
						
						if (x <= size / 2) {
							if (y <= size / 2) {
								
								if (a == 0) dir = 'e';
								else dir = 's';
							}
							
							else {
								
								if (a == 0) dir = 'n';
								else dir = 'e';
							}
						}
						
						else {
							if (y <= size / 2) {
								
								if (a == 0) dir = 's';
								else dir = 'w';
							}
							
							else {
								
								if (a == 0) dir = 'w';
								else dir = 'n';
							}
						}
						
						// drawing the path
						if (dir == 'n') {
							x += 1;
							
							do {
								y--;
								board[l][x][y][0] = 0;
							} while (board[l][x - 1][y][0] == 2 && board[l][x][y - 1][0] == 2 && board[l][x + 1][y][0] == 2 && y > 1);
						}
						
						else if (dir == 'e') {
							x += 2;
							y += 1;
							
							do {
								x++;
								board[l][x][y][0] = 0;
							} while (board[l][x][y - 1][0] == 2 && board[l][x + 1][y][0] == 2 && board[l][x][y + 1][0] == 2 && x < size - 1);
						}
						
						else if (dir == 's') {
							x += 1;
							y += 2;
							
							do {
								y++;
								board[l][x][y][0] = 0;
							} while (board[l][x + 1][y][0] == 2 && board[l][x][y + 1][0] == 2 && board[l][x - 1][y][0] == 2 && y < size - 1);
						}
						
						else if (dir == 'w') {
							y += 1;
							
							do {
								x--;
								board[l][x][y][0] = 0;
							} while (board[l][x][y + 1][0] == 2 && board[l][x - 1][y][0] == 2 && board[l][x][y - 1][0] == 2 && x > 1);
						}
					}
					
					
					break;
				}
			}
		}
	}
		
	
	
	// putting the same blocks into board (to not swap the same repetitive blocks during the gameplay while jump)
	for (int i = 0; i < 50; i++) {
		for (int j = 0; j < 50; j++) {
			board[0][j][i][0] = 1;
		}
	}
	
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			
			if (board[1][j][i][0] == board[2][j][i][0] && board[1][j][i][0] != 0) {
				board[0][j][i][0] = board[1][j][i][0];
				board[1][j][i][0] = 0;
			}
		}
	}
	
	// filling the board[][][][2] with zeros (the mobBoard)
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			
			for (int l = 0; l < 3; l++) {
				if (board[l][j][i][0] == 2)
					board[l][j][i][2] = 0;
			}
		}
	}
	
	
	
	// generating torches
	for (int i = 1; i < size - 1; i++) {
		for (int j = 1; j < size - 1; j++) {
			a = boardPath[j][i];
			
			if (a % 7 == 0) {
				c = rand() % 4 + 7;
				b = rand() % 32;
				
				// torches for board 1
				if (board[1][j][i][0] != 2 && board[0][j][i][0] != 2) {
					if (board[0][j][i - 1][0] == 2 || board[0][j + 1][i][0] == 2 || board[0][j][i + 1][0] == 2 || board[0][j - 1][i][0] == 2 || board[1][j][i - 1][0] == 2 || board[1][j + 1][i][0] == 2 || board[1][j][i + 1][0] == 2 || board[1][j - 1][i][0] == 2) {
						do {
							a = rand() % 4;
							clear = true;
							
							if (a == 0 && (board[0][j][i - 1][0] == 2 || board[1][j][i - 1][0] == 2)) clear = false;
							else if (a == 1 && (board[0][j + 1][i][0] == 2 || board[1][j + 1][i][0] == 2)) clear = false;
							else if (a == 2 && (board[0][j][i + 1][0] == 2 || board[1][j][i + 1][0] == 2)) clear = false;
							else if (a == 3 && (board[0][j - 1][i][0] == 2 || board[1][j - 1][i][0] == 2)) clear = false;
						} while (clear);
					}
					
					torches.emplace_back (j, i, b, a, c);
				}
				
				// torches for board 2
				if (board[2][j][i][0] != 2) {
					if (board[2][j][i - 1][0] == 2 || board[2][j + 1][i][0] == 2 || board[2][j][i + 1][0] == 2 || board[2][j - 1][i][0] == 2) {
						do {
							a = rand() % 4;
							clear = true;
							
							if (a == 0 && board[2][j][i - 1][0] == 2) clear = false;
							else if (a == 1 && board[2][j + 1][i][0] == 2) clear = false;
							else if (a == 2 && board[2][j][i + 1][0] == 2) clear = false;
							else if (a == 3 && board[2][j - 1][i][0] == 2) clear = false;
						} while (clear);
					}
					
					torches2.emplace_back (j, i, b, a, c);
				}
			}
		}
	} 
	
	
	return StarterWall;
}
