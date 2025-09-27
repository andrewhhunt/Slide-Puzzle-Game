#ifndef sp_interface_h
#define sp_interface_h

#ifndef TARGET_EXTENSION
#define TARGET_EXTENSION 1
#endif

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "pd_api.h"
#include "sp_drawing.h"

#define SEL_UP 1
#define SEL_DOWN 2
#define SEL_LEFT 3
#define SEL_RIGHT 4
#define SEL_NONE 5


typedef struct images {
    char ** image_list;
    uint8_t number_of_images;
} SPImages;

typedef struct move_piece {
    uint8_t piece;
    uint8_t direction;
    uint8_t start_pos;
    uint8_t end_pos;
    uint8_t current;
} SPMove;


typedef struct interface {
    PlaydateAPI * pd;
    uint8_t board_size;
    uint8_t num_pieces;
    SPGamePiece * game_pieces;
    LCDBitmap * current_image;
    uint8_t current_image_id;
    uint8_t select_row;
    uint8_t select_col;
    
    uint8_t image_select_row;
    uint8_t image_select_offset;
    bool image_select;
    LCDBitmap * potential_selection;

    SPImages game_images;

    LCDPattern background;

    bool move_tile;
    uint8_t current_frame;
    SPGamePiece * tile_moving;
    uint8_t move_row;
    uint8_t move_col;
    uint8_t move_direction;
} SPInterface;

void setup_interface(SPInterface * info, PlaydateAPI * pd, uint8_t num_pieces);

void retrieve_image_names(SPInterface * info);
void image_handler(const char * path, void * userData);

void set_random_image(SPInterface * info);
void set_image(SPInterface * info);

void show_game_board(SPInterface * info, uint8_t ** game_state);
void show_interface(SPInterface * info);

void change_selection(SPInterface * info, int direction);
void swap_tiles(SPInterface * info, int pos1, int pos2, int piece);

void select_image(void * userdata);
void update_sample_image(SPInterface * info, uint8_t selection);

void move_tile(SPInterface * info, uint8_t speed);

/*
void setup_pieces(struct game_info * info, uint8_t image_number);
void setup_pieces_random(PlaydateAPI* pd);
void draw_background(PlaydateAPI* pd);
//void draw_game_board(PlaydateAPI* pd);
void draw_selection(PlaydateAPI* pd, uint8_t position);
*/

/*
void draw_image_interface(PlaydateAPI* pd);
void draw_image_selection(PlaydateAPI* pd, uint8_t next_image_id);


void select_image(void * userdata);
*/

#endif