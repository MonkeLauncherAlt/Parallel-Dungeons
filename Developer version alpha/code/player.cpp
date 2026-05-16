
// na koncu kazdej funkcji chwilowej dac zmiana mode na move jesli skonczyla sie sekwencja animacji
// wyjatkiem jest funkcja sit, ktora zmienia mode na sat


#include "player.h"

using namespace std;
using namespace sf;

player::player () {
	pos.setPosition (okno.getSize().x / 2 - 30, okno.getSize().y / 2 + 60);
	mode = "move";
	animat = 0;

	skin.loadFromFile("obrazy/postac/skin1_move.png");
	pos.setTexture(skin);
	pos.setScale(sf::Vector2f(5, 5));
	pos.setOrigin(0, pos.getLocalBounds().height);
	
	pocketTxt.loadFromFile("obrazy/postac/pocket_move.png");
	pocket.setTexture(pocketTxt);
	pocket.setScale(sf::Vector2f(5, 5));
	pocket.setOrigin(0, pocket.getLocalBounds().height);
	
	ash.setOrigin(0, ash.getLocalBounds().height);
	ash.setPosition(pos.getPosition());
}

void player::modeCheck () {

	// statement for falling (can't do it right now because of no board)

	// for standing up
	if ((mode == "sat" && Keyboard::isKeyPressed(Keyboard::Q)) || mode == "stand") {
		if (mode == "sat")
			animat = 0;
		mode = "stand";
		isBored = 0;
	}

	// for sitting
	else if ((Keyboard::isKeyPressed(Keyboard::Q) && mode == "move") || mode == "sit" || isBored >= 18000) {
		if (mode != "sit")
			animat = 0;
		mode = "sit";
		isBored = 0;
	}

	// for being sitting
	else if (mode == "sat") {
		isBored = 0;
	}

	// for dimensional jumping
	else if ((Keyboard::isKeyPressed(Keyboard::Space) && !jumpButton && mode == "move" && board[0][cords[0]][cords[1]][0] == 3) || mode == "jump") {
		if (mode != "jump") {
			animat = 0;
			if (topBoard == 1) lastBoard = '1';
			else if (topBoard == 2) lastBoard = '2';
			
			skin.loadFromFile("obrazy/postac/skin1_jump.png");
			pos.setTexture(skin);
			pos.setScale(sf::Vector2f(5, 5));
			pos.setOrigin(0, pos.getLocalBounds().height);
		}
		
		mode = "jump";
		isBored = 0;
	}

	// for defense
	else if (Mouse::isButtonPressed(Mouse::Right)) {
		mode = "protect";
		isBored = 0;
	}

	// for attack
	else if ((Mouse::isButtonPressed(Mouse::Left) && !attackButton && mode == "move") || mode == "attack") {
		if (mode != "attack")
			animat = 0;
		mode = "attack";
		isBored = 0;
	}

	// for dash
	else if ((Keyboard::isKeyPressed(Keyboard::LShift)  && !dashButton && mode == "move") || mode == "dash") {
		if (mode != "dash") {
			animat = 0;
			speed = 4;
			
			skin.loadFromFile("obrazy/postac/skin1_dash.png");
			pos.setTexture(skin);
			pos.setScale(sf::Vector2f(5, 5));
			pos.setOrigin(0, pos.getLocalBounds().height);
			
			ash.setPosition(pos.getPosition());
			
		}

		mode = "dash";
		isBored = 0;
	}

	// hiding and pulling sword out of the pocket
	else if ((Keyboard::isKeyPressed(Keyboard::X)  && !hideButton && mode == "move") || mode == "hide") {
		if (mode != "hide")
			animat = 0;
		mode = "hide";
		isBored = 0;
	}

	// for movement
	else if (Keyboard::isKeyPressed(Keyboard::D) || Keyboard::isKeyPressed(Keyboard::A) || Keyboard::isKeyPressed(Keyboard::S) || Keyboard::isKeyPressed(Keyboard::W) || mode == "move") {
		if (animat == 0 || mode != "move" || stop) {
			
			skin.loadFromFile("obrazy/postac/skin1_move.png");
			pos.setTexture(skin);
			pos.setScale(sf::Vector2f(5, 5));
			pos.setOrigin(0, pos.getLocalBounds().height);
			
			pocketTxt.loadFromFile("obrazy/postac/pocket_move.png");
			pocket.setTexture(pocketTxt);
			pocket.setScale(sf::Vector2f(5, 5));
			pocket.setOrigin(0, pocket.getLocalBounds().height);

			animat = 0;
		}
		mode = "move";
		isBored = 0;
	}

	// if nothing is going on
	else {
		isBored++;
		mode = "move";
	}


	// checking if some buttons are already pressed -> to pretend stacking dash or attack sequences
	if (Mouse::isButtonPressed(Mouse::Left))
		attackButton = true;
	else
		attackButton = false;

	if (Keyboard::isKeyPressed(Keyboard::X))
		hideButton = true;
	else
		hideButton = false;

	if (Keyboard::isKeyPressed(Keyboard::LShift))
		dashButton = true;
	else
		dashButton = false;
		
	if (Keyboard::isKeyPressed(Keyboard::Space))
		jumpButton = true;
	else
		jumpButton = false;
}

void player::move () {
	int a = 0;
	
	stop = false;
	
	if (Keyboard::isKeyPressed(Keyboard::LControl)) {
		sprint = true;
		speed = 6;
	}

	else {
		sprint = false;
		speed = 4;
	}
	
	// diagonal speed reduction
	if (Keyboard::isKeyPressed(Keyboard::W)) a++;
	if (Keyboard::isKeyPressed(Keyboard::D)) a++;
	if (Keyboard::isKeyPressed(Keyboard::S)) a++;
	if (Keyboard::isKeyPressed(Keyboard::A)) a++;
	
	if (a > 1) speed--;


	// --== movement ==--
	
	
	// if two buttons are pressed
	if (Keyboard::isKeyPressed(Keyboard::A) && Keyboard::isKeyPressed(Keyboard::D) && (!Keyboard::isKeyPressed(Keyboard::S) && !Keyboard::isKeyPressed(Keyboard::W)))
		stop = true;

	if (Keyboard::isKeyPressed(Keyboard::W) && Keyboard::isKeyPressed(Keyboard::S))
		stop = true;
	
	
	// if one button is pressed
	if (!stop) {
		if (Keyboard::isKeyPressed(Keyboard::S)) {
	    	lastDir = 's';
	
	    	if (!collide[2]) pos.move (0, speed);
	    	else if (!Keyboard::isKeyPressed(Keyboard::A) && !Keyboard::isKeyPressed(Keyboard::D))
	    		stop = true;
	    }
	
	    if (Keyboard::isKeyPressed(Keyboard::W)) {
	        lastDir = 'w';
	
	        if (!collide[0]) pos.move (0, -speed);
	        else if (!Keyboard::isKeyPressed(Keyboard::A) && !Keyboard::isKeyPressed(Keyboard::D))
	        	stop = true;
	    }
	
	    if (Keyboard::isKeyPressed(Keyboard::D) && !Keyboard::isKeyPressed(Keyboard::A)) {
	    	lastDir = 'd';
	
	        if (!collide[1]) pos.move (speed, 0);
	        else if (!Keyboard::isKeyPressed(Keyboard::W) && !Keyboard::isKeyPressed(Keyboard::S))
	        	stop = true;
	        else {
	        	if (Keyboard::isKeyPressed(Keyboard::W))
	        		lastDir = 'w';
	        	else if (Keyboard::isKeyPressed(Keyboard::S))
	        		lastDir = 's';
			}
	    }
	
	    if (Keyboard::isKeyPressed(Keyboard::A) && !Keyboard::isKeyPressed(Keyboard::D)) {
	        lastDir = 'a';
	
	        if (!collide[3]) pos.move (-speed, 0);
	        else if (!Keyboard::isKeyPressed(Keyboard::W) && !Keyboard::isKeyPressed(Keyboard::S))
	        	stop = true;
	        else {
	        	if (Keyboard::isKeyPressed(Keyboard::W))
	        		lastDir = 'w';
	        	else if (Keyboard::isKeyPressed(Keyboard::S))
	        		lastDir = 's';
			}
	    }
	}
    
    
    // if three buttons are pressed
	if (Keyboard::isKeyPressed(Keyboard::D) && Keyboard::isKeyPressed(Keyboard::W) && Keyboard::isKeyPressed(Keyboard::A)) {
		lastDir = 'w';

        if (!Keyboard::isKeyPressed(Keyboard::A) && !Keyboard::isKeyPressed(Keyboard::D) && collide[0])
        	stop = true;
    }

	if (Keyboard::isKeyPressed(Keyboard::A) && Keyboard::isKeyPressed(Keyboard::S) && Keyboard::isKeyPressed(Keyboard::D)) {
		lastDir = 's';

    	if (!Keyboard::isKeyPressed(Keyboard::A) && !Keyboard::isKeyPressed(Keyboard::D) && collide[2])
    		stop = true;
    }
	    
    
    
    // if four buttons are pressed / stop is set to true
    if ((!Keyboard::isKeyPressed(Keyboard::D) && !Keyboard::isKeyPressed(Keyboard::A) && !Keyboard::isKeyPressed(Keyboard::S) && !Keyboard::isKeyPressed(Keyboard::W)) || stop) {
	    animat = 60;
	    stop = true;
	}
    
	
	
	// ----==== animations ====----
	if (lastDir == 'w')
		frame[1] = 2;

	else if (lastDir == 's')
		frame[1] = 3;

	else if (lastDir == 'a')
		frame[1] = 1;

	else if (lastDir == 'd')
		frame[1] = 0;
		
	frame[0] = animat / 10;
		
	if (sprint && !stop) frame[1] += 4;

	else {
		if (frame[0] < 3) frame[0]++;
		if ((20 <= animat && animat <= 29) || animat >= 50) frame[0] = 0;	
	}
	
	
	// loop continuation and end of animation
	if (Keyboard::isKeyPressed(Keyboard::D) || Keyboard::isKeyPressed(Keyboard::A) || Keyboard::isKeyPressed(Keyboard::S) || Keyboard::isKeyPressed(Keyboard::W)) {
	    animat++;

	    if (sprint) 
	    	animat = animat % 40;
	    else 
	    	animat = animat % 60;
	}

	pos.setTextureRect(IntRect(11 * frame[0], 28 * frame[1], 11, 28));
}

void player::dash () {
	
	// --== set speed ==--
	if (animat == 4)
		speed = 13;
	else if (animat == 5)
		speed = 22;
	else if (animat > 5 && (animat + 1) % 5 == 0)
		speed -= 4;


	// --== animation dirrection ==--
	if (lastDir == 'd') {
		frame[1] = 0;

		if (!collide[1])
			pos.move (speed, 0);
		else animat = 29;
	}

	else if (lastDir == 'a') {
		frame[1] = 1;

		if (!collide[3])
			pos.move (-speed, 0);
		else animat = 29;
	}

	else if (lastDir == 'w') {
		frame[1] = 2;

		if (!collide[0])
			pos.move (0, -speed);
		else animat = 29;
	}

	else if (lastDir == 's') {
		frame[1] = 3;

		if (!collide[2])
			pos.move (0, speed);
		else animat = 29;
	}


	// --== animation frame ==--
	if (0 <= animat && animat <= 4)
		frame[0] = 0;

	if (5 <= animat && animat <= 14)
		frame[0] = 1;

	if (15 <= animat && animat <= 19)
		frame[0] = 2;

	if (20 <= animat && animat <= 29)
		frame[0] = 3;

	animat++;

	// if it is the end
	if (animat == 30) {
		mode = "move";
		animat = 0;
	}


	// setting the texture
	pos.setTextureRect(IntRect(11 * frame[0], 28 * frame[1], 11, 28));
}

void player::jump () {
	int shakeY;
	
	// sequence 1: the animation
	
	if (animat == 1) {
		if (lastDir == 'd') frame[1] = 0;
		else if (lastDir == 'a') frame[1] = 1;
		else if (lastDir == 'w') frame[1] = 2;
		else if (lastDir == 's') frame[1] = 3;
	}
	
	if (0 == animat) frame[0] = 0;
	if (10 == animat) frame[0] = 1;
	if (18 == animat) frame[0] = 2;
	
	else if (animat == 40) {
		frame[0] = 0;
		
		skin.loadFromFile("obrazy/postac/skin1_move.png");
		pos.setTexture(skin);
		pos.setScale(sf::Vector2f(5, 5));
		pos.setOrigin(0, pos.getLocalBounds().height);
	}
	
	pos.setTextureRect(IntRect(11 * frame[0], 28 * frame[1], 11, 28));
	
	
	// sequence 2: moving the board
	if (animat == 20) topBoard = 0;
	
	if (20 <= animat && animat <= 64) {
		if (lastBoard == '1') board1Push += 8;
		else if (lastBoard == '2') board1Push -= 8;
	}
	
	animat++;

	// if it is the end
	if (animat == 70) {
		
		// setting the topBoard
		if (lastBoard == '1') topBoard = 2;
		else if (lastBoard == '2') topBoard = 1;
		
		mode = "move";
		animat = 0;
	}
	
	// sequance 3: a bit of variation to shake the camera
	if (animat >= 30) {
		shakeY = rand() % 7 - 3;
		
		if (animat % 2 == 0 && animat < 64) 
			view.setCenter(pos.getPosition().x + 38 + 3, pos.getPosition().y - 74 + shakeY);
		if (animat % 4 == 0 && animat < 64) 
			view.setCenter(pos.getPosition().x + 38 - 3, pos.getPosition().y - 74 + shakeY);
		
		if (animat == 64 || animat == 30) 
			view.setCenter(pos.getPosition().x + 38 - 20, pos.getPosition().y - 74 + shakeY);
		if (animat == 70 || animat == 32) 
			view.setCenter(pos.getPosition().x + 38 + 20, pos.getPosition().y - 74 + shakeY);
	}
}

void player::shadow () {


	// ----==== Ash for Dash =====-----
	if (mode == "dash") {
		air.loadFromFile("obrazy/postac/air_dash.png");
		ash.setTexture(air);
		ash.setScale(sf::Vector2f(5, 5));

		// setting position
		ash.setOrigin(0, ash.getLocalBounds().height);
		if (animat == 1) {
			ash.setPosition(pos.getPosition().x - 10, pos.getPosition().y);

			if (lastDir == 'd')
				ash.move (36, 0);
			else if (lastDir == 'a')
				ash.move (-36, 0);
			else if (lastDir == 'w')
				ash.move (0, -36);
			else if (lastDir == 's')
				ash.move (0, 36);
		}

		// animation

		ash.setTextureRect(IntRect(20 * frame[0], 30 * frame[1], 20, 30));

	}
	
	// ----==== Pocket ====----
	pocket.setPosition(pos.getPosition());
	pocket.setOrigin(0, pocket.getLocalBounds().height);
	pocket.setTextureRect(IntRect(11 * frame[0], 13 * frame[1], 11, 13));
}

void player::drawAll () {
	// draw player
	okno.draw(pos);
	
	// draw pocket
	okno.draw(pocket);
}

void player::drawAsh () {
	// ash if dash
	if (mode == "dash" && animat > 1) {
		okno.draw (ash);
	}
}

void player::collision () {
	for (int i = 0; i < 4; i++) collide[i] = false;
	
	int xModboard = pos.getPosition().x;
	xModboard %= 120;
	
	int yModboard = pos.getPosition().y;
	yModboard %= 120;
	
	int height = pos.getGlobalBounds().height;
	int width = pos.getGlobalBounds().width;
	
	
	
	// board 1 and 0 collisions
	if (topBoard != 2) {
		// top collision
		if (yModboard <= width && ((board[0][cords[0]][cords[1] - 1][0] == 2 || (topBoard == 1 && (board[1][cords[0]][cords[1] - 1][0] == 2 || board[1][cords[0]][cords[1] - 1][0] == 6))) || ((board[0][cords[0] + 1][cords[1] - 1][0] == 2 || (topBoard == 1 && (board[1][cords[0] + 1][cords[1] - 1][0] == 2 || board[1][cords[0] + 1][cords[1] - 1][0] == 6))) && xModboard + width - 8 >= 120)))
			collide[0] = true;
		
		// botton collision
		if (yModboard >= 120 - 6 && ((board[0][cords[0]][cords[1] + 1][0] == 2 || (topBoard == 1 && (board[1][cords[0]][cords[1] + 1][0] == 2 || board[1][cords[0]][cords[1] + 1][0] == 6))) || ((board[0][cords[0] + 1][cords[1] + 1][0] == 2 || (topBoard == 1 && (board[1][cords[0] + 1][cords[1] + 1][0] == 2 || board[1][cords[0] + 1][cords[1] + 1][0] == 6))) && xModboard + width - 8 >= 120)))
			collide[2] = true;
		
		// right collision
		if (xModboard >= 120 - width && ((board[0][cords[0] + 1][cords[1]][0] == 2 || (topBoard == 1 && (board[1][cords[0] + 1][cords[1]][0] == 2 || board[1][cords[0] + 1][cords[1]][0] == 6))) || ((board[0][cords[0] + 1][cords[1] - 1][0] == 2 || (topBoard == 1 && (board[1][cords[0] + 1][cords[1] - 1][0] == 2 || board[1][cords[0] + 1][cords[1] - 1][0] == 6))) && yModboard - width + 8 <= 0)))
			collide[1] = true;
		
		// left collision
		if (xModboard <= 12 && ((board[0][cords[0] - 1][cords[1]][0] == 2 || (topBoard == 1 && (board[1][cords[0] - 1][cords[1]][0] == 2 || board[1][cords[0] - 1][cords[1]][0] == 6))) || ((board[0][cords[0] - 1][cords[1] - 1][0] == 2 || (topBoard == 1 && (board[1][cords[0] - 1][cords[1] - 1][0] == 2 || board[1][cords[0] - 1][cords[1] - 1][0] == 6))) && yModboard - width + 8 <= 0)))
			collide[3] = true;
			
		
		
		// Wall Collisions During Dash
		if (((board[0][cords[0]][cords[1]][0] == 2 || (topBoard == 1 && board[1][cords[0]][cords[1]][0] == 2)) || board[0][cords[0]][cords[1]][0] == 5) && mode == "dash") {
				collide[2] = true;
				collide[3] = true;
		}
	}
	
	
	
	if (topBoard != 1) {
		
		// top collision
		if (yModboard <= width && (((board[2][cords[0]][cords[1] - 1][0] == 2 || board[2][cords[0]][cords[1] - 1][0] == 6) && board[2][cords[0]][cords[1]][0] != 4) || ((board[2][cords[0] + 1][cords[1] - 1][0] == 2 || board[2][cords[0] + 1][cords[1] - 1][0] == 6) && xModboard + width - 8 >= 120)))
			collide[0] = true;
		
		// botton collision
		if (yModboard >= 120 - 6 && (((board[2][cords[0]][cords[1] + 1][0] == 2 || board[2][cords[0]][cords[1] + 1][0] == 6) && board[2][cords[0]][cords[1]][0] != 4) || ((board[2][cords[0] + 1][cords[1] + 1][0] == 2 || board[2][cords[0] + 1][cords[1] + 1][0] == 6) && xModboard + width - 8 >= 120)))
			collide[2] = true;
		
		// right collision
		if (xModboard >= 120 - width && (((board[2][cords[0] + 1][cords[1]][0] == 2 || board[2][cords[0] + 1][cords[1]][0] == 6) && board[2][cords[0]][cords[1]][0] != 4) || ((board[2][cords[0] + 1][cords[1] - 1][0] == 2 || board[2][cords[0] + 1][cords[1] - 1][0] == 6) && yModboard - width + 8 <= 0)))
			collide[1] = true;
		
		// left collision
		if (xModboard <= 12 && (((board[2][cords[0] - 1][cords[1]][0] == 2 || board[2][cords[0] - 1][cords[1]][0] == 6) && board[2][cords[0]][cords[1]][0] != 4) || ((board[2][cords[0] - 1][cords[1] - 1][0] == 2 || board[2][cords[0] - 1][cords[1] - 1][0] == 6) && yModboard - width + 8 <= 0)))
			collide[3] = true;
			
		
		
		// Wall Collisions During Dash
		if ((board[2][cords[0]][cords[1]][0] == 2 || board[0][cords[0]][cords[1]][0] == 5) && mode == "dash") {
				collide[2] = true;
				collide[3] = true;
		}
	}
		
	
	
	// If For Some Reason You End Up In Wall
	if (board[0][cords[0]][cords[1]][0] != 4) {
		
		// top collision
		if (cords[1] == 0)
			collide[0] = true;
		
		// bottom collision
		if (cords[1] == boardSize - 1)
			collide[2] = true;
		
		// right collision
		if (cords[0] == boardSize - 1)
			collide[1] = true;
		
		// left collision
		if (cords[0] == 0)
			collide[3] = true;
	}
	
	
	// Door Collisions
	
	if (board[0][cords[0]][cords[1]][0] == 5) {
		
		// right collision
		if (cords[0] == boardSize - 1)
			collide[1] = true;
	}
	
	if (board[0][cords[0]][cords[1] + 1][0] == 5) {
		
		// bottom collision
		if (yModboard >= 110)
			collide[2] = true;
	}
	
	if (board[0][cords[0] - 1][cords[1]][0] == 5) {
		
		// left collision
		if (xModboard <= 10)
			collide[3] = true;
	}
	
	// top collision
	if (board[0][cords[0]][cords[1] - 1][0] == 5 && yModboard < width / 3)
		collide[0] = true;
}

string player::getMode () {
	return mode;
}

sf::Vector2f player::getPosition() {
	return pos.getPosition();
}

void player::cordControll () {
	cords[0] = pos.getPosition().x / 120;
	cords[1] = pos.getPosition().y / 120 - 2;
	
	ashCords[0] = ash.getPosition().x / 120;
	ashCords[1] = ash.getPosition().y / 120 - 2;
}

void player::setPosition (int x, int y) {
	pos.setPosition (x, y);
}

