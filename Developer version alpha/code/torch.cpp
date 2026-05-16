#include "torch.h"

torch::torch (int posX, int posY, int posAni, int wallPlace, int rad) {
	pos[0] = posX;
	pos[1] = posY;
	animation = posAni;
	wall = wallPlace;
	ligRad = rad;
}

void torch::controll (int min, int mod) {
	int a;
	
	animation++;
	animation %= 32;
	
	if (animation % mod == 0) {
		a = rand() % 2;
		
		if (a == 0 && ligRad > min)
			ligRad--;
		
		else if (a == 1 && ligRad < 10)
			ligRad++;
	}
}

