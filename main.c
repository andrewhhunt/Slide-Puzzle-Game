//
//  main.c
//  
//
//  
//  
//

#ifndef TARGET_EXTENSION
#define TARGET_EXTENSION 1
#endif


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>


#include "pd_api.h"
#include "sp_game.h"
#include "sp_interface.h"
#include "sp_drawing.h"

static int update(void* userdata);
const char* fontpath = "/fonts/Roobert-10-Bold.pft";


LCDFont* font = NULL;



SPGame g_info;
SPInterface if_info;

#define MOVE_SPEED 22

void reset_game(void * userdata);

int eventHandler(PlaydateAPI* pd, PDSystemEvent event, uint32_t arg)
{
	(void)arg; // arg is currently only used for event = kEventKeyPressed

	if ( event == kEventInit )
	{
		const char* err;
		font = pd->graphics->loadFont(fontpath, &err);
		
		if ( font == NULL )
			pd->system->error("%s:%i Couldn't load font %s: %s", __FILE__, __LINE__, fontpath, err);

		// Note: If you set an update callback in the kEventInit handler, the system assumes the game is pure C and doesn't run any Lua code in the game
		pd->system->setUpdateCallback(update, pd);

		pd->system->resetElapsedTime();

		// Set up the random seed
		unsigned int seed = pd->system->getSecondsSinceEpoch(NULL);
    	srand(seed);
		
		pd->graphics->setFont(font);

		int board_size = 3;

		pd->system->logToConsole("Start\n");

		// Set up the initial game state
		setup_game(&g_info, pd, board_size);
		
		setup_interface(&if_info, pd, board_size);

		show_game_board(&if_info, g_info.game_board);

		draw_moves(pd, 0);

		PDMenuItem *menuItem1 = pd->system->addMenuItem("Select Image", select_image, &if_info);
		PDMenuItem *menuItem2 = pd->system->addMenuItem("Reset Game", reset_game, pd);

		// Tests
		/*
		// Do this instead of having 9 images
		LCDBitmapTable * gull = pd->graphics->loadBitmapTable("images/seagull/seagull", NULL);

		int x, y;
		for (int i = 0; i < 9; i++) {	
			x = ((i % 3) * 75) + 10;
			y = ((i / 3) * 75) + 10;

			LCDBitmap * gullpiece = pd->graphics->getTableBitmap(gull, i);

			pd->graphics->drawBitmap(gullpiece, x, y, kBitmapUnflipped);

			pd->system->logToConsole("image %d at [%d,%d]", i, x, y);
		}
		*/

	} 

	return 0;
}


#define TEXT_WIDTH 86
#define TEXT_HEIGHT 16




int x = 90;
int y = 10;
int side = 1;

int slide_x = 165;
int dx = 2;

/*

	Tile Slider Pro

	Game workflow:

	Create game info struct, set up the game

	- Call the interface to draw the game board based on the state
	- Player interacts through the interface, the selection cursor is part of the interface
	- When the player tries to swap a square, it sends the request to the game, and gets back 
	  a value saying what to swap with, or -1, invalid play


*/

void redraw_state(PlaydateAPI * pd) {
	// Redraw the game screen
	pd->graphics->clear(kColorWhite);

	show_interface(&if_info);
	
	draw_moves(pd, g_info.moves);
	
	if (g_info.game_over) {
		// The game has been won, show the final image
		draw_game_over(pd);
		draw_full_image(pd, if_info.current_image);
	} else {
		// Game is still in play, restore the game state
		show_game_board(&if_info, g_info.game_board);	
		change_selection(&if_info, SEL_NONE);
	}
}

void reset_game(void * userdata) {
	PlaydateAPI * pd = userdata;
	
	// Reset the game board
	g_info.game_over = false;
	randomize_board(&g_info);
	
	// Choose a new image and redraw the board
	set_random_image(&if_info);

	g_info.moves = 0;
	
	redraw_state(pd);
}


static int update(void* userdata)
{
	PlaydateAPI* pd = userdata;

	if (game_won(&g_info) & !(g_info.game_over) & !(if_info.move_tile)) {
		// The game has been won, this is the first time it's been checked
		// no tiles are moving

		g_info.game_over = true;
		redraw_state(pd);
	}

	// Get what buttons have been pressed
	PDButtons current, pushed;
	pd->system->getButtonState(&current, &pushed, NULL);

	if (if_info.image_select) {
		// Selecting an image
		if (pushed & kButtonA) {
			// A button pressed
			
			// Reset everything
			if_info.image_select = false;
			g_info.game_over = false;
			g_info.moves = 0;
			randomize_board(&g_info);
			
			// Choose a new image
			if_info.current_image_id = if_info.image_select_row + if_info.image_select_offset;
			set_image(&if_info);

			// Draw the board
			redraw_state(pd);
		} else if (pushed & kButtonB) {
			// B button pressed
			
			// Redraw the game screen and restore the game state
			if_info.image_select = false;
			redraw_state(pd);
		} else if (pushed & kButtonUp) {
			// Up on dpad pressed
			change_selection(&if_info, SEL_UP);
		} else if (pushed & kButtonDown) {
			// Down on dpad pressed
			change_selection(&if_info, SEL_DOWN);
		}
	} else if (if_info.move_tile) {
		// Currently animated a tile
		move_tile(&if_info, MOVE_SPEED);
	} else if(g_info.game_over) {
		// The game has been won
		if (pushed & kButtonB) {
			// B button pressed to reset

			// Reset the game board
			reset_game(pd);		
		}
	} else {
		// Play the game
		if (pushed & kButtonA) {
			// A button pressed

			// Attempt to swap the tile with the blank space
			int blank_pos = get_position(&g_info, g_info.blank_row, g_info.blank_col);
			int select_pos = get_position(&g_info, if_info.select_row, if_info.select_col);
			int current_piece = g_info.game_board[if_info.select_row][if_info.select_col];
			
			if ((swap_positions(&g_info, if_info.select_row, if_info.select_col)) == 0) {
				swap_tiles(&if_info, select_pos, blank_pos, current_piece);
				g_info.moves++;
			}

			// Update the moves
			draw_moves(pd, g_info.moves);
		} else if (pushed & kButtonB) {
			// B button pressed
			// Maybe do a double press of B to reset?
		} else if (pushed & kButtonUp) {
			// Up on dpad pressed
			change_selection(&if_info, SEL_UP);
		} else if (pushed & kButtonDown) {
			// Down on dpad pressed
			change_selection(&if_info, SEL_DOWN);
		} else if (pushed & kButtonLeft) {
			// Left on dpad pressed
			change_selection(&if_info, SEL_LEFT);
		} else if (pushed & kButtonRight) {
			// Right on dpad pressed
			change_selection(&if_info, SEL_RIGHT);
		}		
	}
        
	//pd->system->drawFPS(0,0);

	return 1;
}

