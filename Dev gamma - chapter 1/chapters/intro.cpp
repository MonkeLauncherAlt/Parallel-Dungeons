#include "../headers/main_header.h"
#include "chapters.h"
#include "../Useful Functions.h"

void intro () {
	
	// -----===== programe loop =====-----
	while (okno.isOpen()) {
	
	    // --== if there is an event ==--
	    while (okno.pollEvent(zdazenie)) {
	
	        // ---=== closing window ===---
	        if (zdazenie.type == zdazenie.Closed) okno.close();
	    }
	    
	    processing ();
	
	
	    // ---=== drawing ===---
	    if (topBoard == 2) okno.clear(Color (22, 36, 41));
	    else okno.clear(Color (20, 20, 20));
	    
	    okno.setView(view);
	    
	    doorReaction ();
	    drawBoard(boardSizeX, boardSizeY, viewCenter);
	//		partyMode();
	    
	    okno.display();
	}
}
