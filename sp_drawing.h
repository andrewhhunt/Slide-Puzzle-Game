#ifndef sp_drawing_h
#define sp_drawing_h

#ifndef TARGET_EXTENSION
#define TARGET_EXTENSION 1
#endif

#include "pd_api.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define GAME_BOARD_X 170
#define GAME_BOARD_Y 10
#define GAME_SQUARE_WIDTH 70
#define GAME_SQUARE_GAP 5

#define MOVES_X 65
#define MOVES_Y 20

#define DIGIT_WIDTH 30

#define FILE_LIST_WINDOW 10

#define MOVE_UP 1
#define MOVE_DOWN 2
#define MOVE_LEFT 3
#define MOVE_RIGHT 4
#define MOVE_NONE 5

typedef struct game_piece {
    uint8_t number;
    LCDBitmap * image;
} SPGamePiece;

void draw_game_square(PlaydateAPI * pd, uint8_t row, uint8_t col, SPGamePiece * game_square);
void draw_game_square_coords(PlaydateAPI * pd, int x, int y, SPGamePiece * game_square);
void clear_game_square(PlaydateAPI * pd, uint8_t row, uint8_t col);
void draw_game_area(PlaydateAPI * pd, LCDPattern background);
void draw_file_select_menu(PlaydateAPI * pd, LCDPattern background);
void draw_move_area(PlaydateAPI * pd, LCDPattern background);

void animate_tile(PlaydateAPI * pd, SPGamePiece * game_square, uint8_t start_row, uint8_t start_col, uint8_t direction, uint8_t frame);

void draw_game_selection(PlaydateAPI * pd, int row, int col, LCDColor color);

void draw_rect(PlaydateAPI* pd, int x, int y, int width, int height, int line_weight, LCDColor color);
//void draw_game_square(PlaydateAPI* pd, int x, int y, const char * num);
//void clear_game_square(PlaydateAPI* pd, int x, int y);
void draw_position(PlaydateAPI* pd, uint8_t position);
void draw_moves(PlaydateAPI* pd, uint8_t moves);
void draw_game_over(PlaydateAPI * pd);
void draw_digit(PlaydateAPI* pd, uint8_t digit, int x, int y);

void draw_file_list(PlaydateAPI* pd, char ** file_list, uint8_t num_files, uint8_t offset);
void draw_file_selection(PlaydateAPI* pd, uint8_t position, LCDColor color);

void draw_full_image(PlaydateAPI* pd, LCDBitmap* image);

void draw_iso_tile(PlaydateAPI * pd, int x, int y, int size);
void draw_iso_game(PlaydateAPI * pd, int startx, int starty, int size, int gap);

#endif