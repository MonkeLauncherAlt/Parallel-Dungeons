#ifndef TORCH_H
#define TORCH_H

#include <iostream>
#include <cstdlib>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

using namespace sf;
using namespace std;

extern RenderWindow okno;
extern Sprite torchS;

class torch {
	public:
		
		// constructor
		torch (int posX, int posY, int posAni, int wallPlace, int rad); 
		void controll (int min, int mod); 
		
		// varribles
		int pos[2], wall;
		int animation, ligRad;
};

#endif
