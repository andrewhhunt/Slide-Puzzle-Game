//
//  shape_draws.h
//  
//
//  
//  
//

#ifndef sp_game_h
#define sp_game_h

#ifndef TARGET_EXTENSION
#define TARGET_EXTENSION 1
#endif


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "pd_api.h"

typedef struct game_info {
    PlaydateAPI* pd; 
    uint8_t board_size;
    uint8_t ** game_board;
    uint8_t blank_row;
    uint8_t blank_col;
    uint16_t moves;
    int selection;
    bool game_over;
} SPGame;


struct puzzle_piece {
    uint8_t number;
    LCDBitmap * image;
};

extern PlaydateAPI* pd;
extern struct puzzle_piece pieces[9]; /* Declared in slide_puzzle.c*/
extern uint8_t positions[9]; /* Declared in slide_puzzle.c*/
extern uint16_t moves; /* Declared in slide_puzzle.c*/
extern int selection; /* Declared in slide_puzzle.c*/
extern int image_selection; /* Declared in slide_puzzle.c*/
extern bool game_over;  /* Declared in slide_puzzle.c*/
extern bool image_select;
extern uint8_t number_of_images;
extern bool refresh_screen;

/*
    3 files: Game, Interface, Drawing

    Game:
        Contains game info, current piece positions
        - setup_game
        - reset_game
        - swappable
        - swap_squares
        - randomize_board
        - game_won

    Interface:
        Handles drawing the interface, will hold the images of the pieces

        - image_handler
        - retrieve_image_names
        - select_image
        - set_image
        - set_selection
        - draw_interface
        - draw_image_selection
        - setup_pieces
        - setup_pieces_random
        - draw_game_board
        - draw_interface

    Drawing:
        Handles drawing generic parts of the interface

*/



// Drawing Functions


// Game Board Functions

// Game functions
void setup_game(SPGame * info, PlaydateAPI * pd, uint8_t board_size);
void randomize_board(SPGame * info);
int swap_positions(SPGame * info, uint8_t row, uint8_t col);
int get_position(SPGame * info, uint8_t row, uint8_t col);

bool game_won(SPGame * info);

/*
uint8_t find_blank(struct game_info * info);
bool swappable(struct game_info * info, uint8_t position);
void swap_squares(struct game_info * info, uint8_t position1, uint8_t position2);

bool game_won(struct game_info * info);
*/


#endif /* sp_game_h */