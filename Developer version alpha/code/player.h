#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <cstdlib>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

using namespace sf;
using namespace std;

extern RenderWindow okno;
extern View view;
extern int board[][50][50][3];
extern int boardSize, board1Push, topBoard;

class player {
	public:
		// constructor, modecheck & collision
		player ();
		void modeCheck ();
		void collision ();
		
		// character action functions
		void move ();
		void dash ();
		void jump ();
		
		// other functions
		void setPosition (int x, int y);
		void cordControll ();
		void shadow ();
		void drawAll ();
		void drawAsh ();
		
		// return functions
		sf::Vector2f getPosition();
		string getMode ();
		
		
		// public varribles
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

#endif

// here you go 
// a free scale to set your zoom while coding 


// / \
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
//  |
// \ /

// this height should match your work space width
