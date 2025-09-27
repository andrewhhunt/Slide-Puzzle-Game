#include "sp_game.h"

PlaydateAPI* spd = NULL;
struct puzzle_piece pieces[9];
LCDBitmap* current_image;
uint8_t positions[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
uint16_t moves = 0;
int selection = 0;
int image_selection = 0;
bool game_over = false;
bool image_select = false;
uint8_t number_of_images = 0;
char image_names[255][30];
bool refresh_screen = false;

/*
TODO:
    -*remove unnecessary parameters in functions to variables that ar available in here
    -*clear selection on game win
    -Have the squares actually move to the new spot
    -~*remove the borders and assemble the full image on game win
    -a setting to choose which image to use
    -*move the moves text based on number of characters in move
    -A setting to choose between a timer and move counter.
        - Timer, the squares instantly move, timer starts with first move
        - Move counter, tiles slide

*/


// Game Functions
void setup_game(SPGame * info, PlaydateAPI * pd, uint8_t board_size) {
    // Reset moves, selection, game win condition, and blank piece number
    info->pd = pd;

    // Set board size
    info->board_size = board_size;
    // Allocate memory for the game state
    info->game_board = pd->system->realloc(NULL, board_size * sizeof(uint8_t));
    for (int i = 0; i < board_size; i++) {
        info->game_board[i] = pd->system->realloc(NULL, board_size * sizeof(uint8_t));
    }

    // Set which tile is in which position
    for (int i = 0; i < info->board_size; i++) {
        for (int j = 0; j < info->board_size; j++) {
            info->game_board[i][j] = (i * 3) + j;
        }
    }

    // Set the location of the blank square
    info->blank_row = 2;
    info->blank_col = 2;

    // Set the rest of the game state
    info->moves = 0;
    info->selection = 0;
    info->game_over = false;
    
    // Shuffle the pieces up
    randomize_board(info);
}

void randomize_board(SPGame * info) {
    for (uint8_t i = 0; i < 200; i++){
        switch (rand() % 4)
        {
            // Pick a random direction
            case 0: // Check up
                if ((swap_positions(info, info->blank_row - 1, info->blank_col)) < 0) {
                    i--;
                }
                break;
            case 1: // Check down
                if ((swap_positions(info, info->blank_row + 1, info->blank_col)) < 0) {
                    i--;
                }
                break;
            case 2: // check left
                if ((swap_positions(info, info->blank_row, info->blank_col - 1)) < 0) {
                    i--;
                }
                break;
            case 3: // check right
                if ((swap_positions(info, info->blank_row, info->blank_col + 1)) < 0) {
                    i--;
                }
                break;
            
            default:
                break;
        }
    }
}

int swap_positions(SPGame * info, uint8_t row, uint8_t col) {
    // Put some check logic in here and return a value
    if (((row >= 0) & (row < 3)) & ((col >= 0) & (col < 3))) {
        if ((abs(info->blank_row - row) & (info->blank_col == col)) ^ abs(info->blank_col - col) & (info->blank_row == row)) {
            info->game_board[info->blank_row][info->blank_col] = info->game_board[row][col];
            info->game_board[row][col] = 8;
            info->blank_row = row;
            info->blank_col = col;

            return 0;
        } else {
            return -1;
        }
    } else {
        return -1;
    }    
}

int get_position(SPGame * info, uint8_t row, uint8_t col) {
    return (row * info->board_size) + col;
}

bool game_won(SPGame * info) {
    int compare = 0;

    // make sure all the pieces are in the correct spot.
    for (int i = 0; i < info->board_size; i++) {
        for (int j = 0; j < info->board_size; j++) {
            if (info->game_board[i][j] != compare++) {
                // A piece is in the wrong place
                return false;
            }
        }
    }

    return true;
}
