/* 
	THIS IS BASICALLY A TO DO LIST FOR MY PROJECT
	
	GOALS:
		
		1. Make the light work (I mean the RenderTexture darkness)
		2. Create a shader to delete all the light from the darkness texture
		
		3. Repair the block visibility (it breaks when player sprints heading down or left)
		4. it appears that the texture might spawn behind the station ==> repair it
		4.5. repair dashing --> to not go through walls
		
		6. Create an updateBoard function (run it after maze creation, before jump and after jump)
		7. make a sprite array (make each texture a complex of textures)

*/



/*
	THIS IS BASICALLY THE BOARD OF IMPROTANT INFORMATIONS ABOUT MY PROJECT
	
	board changes:
		0 - air				' '
		1 - floor			'.'
		2 - wall			'#'
		3 - cracked floor	'-'
		4 - opened door		'd'
		5 - closed door		'D'
		6 - the station		'o'
		10 - idk just used it for sth in maze	'c'
		
	board dimensions:
		1 - which board
		2 - x size of the board
		3 - y size of the board
		4 - type of information stored in a cell of the board	
	
	the 4th dimension of the board:
		0 - the type of the block
		1 - the specific of type of the block
		2 - visibility (basically mobBoard)
*/

