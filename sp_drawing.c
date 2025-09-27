#include "sp_drawing.h"



void draw_game_square(PlaydateAPI* pd, uint8_t row, uint8_t col, SPGamePiece * game_square) {
    // Set up the x and y coords for the game square
    int x = col * (GAME_SQUARE_WIDTH + GAME_SQUARE_GAP) + GAME_BOARD_X;
    int y = row * (GAME_SQUARE_WIDTH + GAME_SQUARE_GAP) + GAME_BOARD_Y;
    if (game_square->number != 9) {

        draw_game_square_coords(pd, x, y, game_square);
    } else {
        pd->graphics->fillRect(x, y, GAME_SQUARE_WIDTH, GAME_SQUARE_WIDTH, kColorWhite);
    }
}

void draw_game_square_coords(PlaydateAPI * pd, int x, int y, SPGamePiece * game_square) {
    pd->graphics->drawBitmap(game_square->image, x, y, kBitmapUnflipped);

    draw_rect(pd, x, y, GAME_SQUARE_WIDTH, GAME_SQUARE_WIDTH, 2, kColorBlack);
    pd->graphics->fillRect(x+2, y+2, 10, 12, kColorWhite);
    // Draw the square number
    char * num = NULL;
    pd->system->formatString(&num, "%i", game_square->number);
    pd->graphics->drawText(num, 1, kASCIIEncoding, x+3, y+1);
}

void clear_game_square(PlaydateAPI *pd, uint8_t row, uint8_t col) {
    int x = col * (GAME_SQUARE_WIDTH + GAME_SQUARE_GAP) + GAME_BOARD_X;
    int y = row * (GAME_SQUARE_WIDTH + GAME_SQUARE_GAP) + GAME_BOARD_Y;
    pd->graphics->fillRect(x, y, GAME_SQUARE_WIDTH, GAME_SQUARE_WIDTH, kColorWhite);
}

void draw_game_selection(PlaydateAPI * pd, int row, int col, LCDColor color) {
    int x = col * (GAME_SQUARE_WIDTH + GAME_SQUARE_GAP) + GAME_BOARD_X - 3;
    int y = row * (GAME_SQUARE_WIDTH + GAME_SQUARE_GAP) + GAME_BOARD_Y - 3;

    draw_rect(pd, x, y, GAME_SQUARE_WIDTH + 6, GAME_SQUARE_WIDTH + 6, 2, color);
}

void draw_rect(PlaydateAPI* pd, int x, int y, int width, int height, int line_weight, LCDColor color) {
    // Draw a rectangle at (x,y) with the provided width and height and the line weight

    for(int i = 0; i < line_weight; i++) {
        pd->graphics->drawRect(x+i, y+i, width-(2*i), height-(2*i), color);
    }
}

void draw_game_area(PlaydateAPI *pd, LCDPattern background)
{
    // Draw the background for the right side
    pd->graphics->fillRect(160, 0, 245, 240, background);

    // Game area / Image preview
    pd->graphics->fillRect(165, 5, 230, 230, kColorWhite);
    pd->graphics->drawRect(165, 5, 230, 230, kColorBlack);
}

void draw_file_select_menu(PlaydateAPI * pd, LCDPattern background) {
    // Background
    pd->graphics->fillRect(0, 0, 160, 5, background);
    pd->graphics->fillRect(0, 0, 5, 240, background);
    pd->graphics->fillRect(155, 0, 5, 240, background);
    pd->graphics->fillRect(0, 195, 160, 45, background);

    // File select title
    pd->graphics->fillRect(5, 5, 150, 25, kColorWhite);
    pd->graphics->drawText("Images", strlen("Images"), kASCIIEncoding, 10, 10);
    pd->graphics->fillRect(5, 5, 150, 25, kColorXOR);

    // File select border
    pd->graphics->drawRect(5, 5, 150, 190, kColorBlack);

    // Instructions
    pd->graphics->fillRect(5, 200, 70, 35, kColorWhite);
    pd->graphics->drawRect(5, 200, 70, 35, kColorBlack);

    pd->graphics->fillRect(80, 200, 75, 35, kColorWhite);
    pd->graphics->drawRect(80, 200, 75, 35, kColorBlack);

    char * cancel_text = "Ⓑ Cancel";
    char * select_text = "Ⓐ Select";

    pd->graphics->drawText(cancel_text, strlen(cancel_text), kUTF8Encoding, 10, 210);
    pd->graphics->drawText(select_text, strlen(select_text), kUTF8Encoding, 90, 210);

}

void draw_move_area(PlaydateAPI * pd, LCDPattern background) {
    pd->graphics->fillRect(0, 0, 160, 240, background);

    int moves_x = 5;
    int moves_y = 20;
    pd->graphics->fillRect(moves_x, moves_y, 50, 20, kColorWhite);
    pd->graphics->drawRect(moves_x, moves_y, 50, 20, kColorBlack);

    pd->graphics->drawText("Moves", 5, kASCIIEncoding, moves_x + 4, moves_y + 3);

    draw_iso_game(pd, 60, 200, 7, 3);
}

void draw_moves(PlaydateAPI* pd, uint8_t moves) {
    // Digit width 20
    pd->graphics->fillRect(MOVES_X, MOVES_Y, 95, 60, kColorWhite);
    pd->graphics->drawRect(MOVES_X, MOVES_Y, 95, 60, kColorBlack);

    char * moves_text;

    pd->system->formatString(&moves_text, "%d", moves);
    int text_x = MOVES_X + 6;
    int text_y = MOVES_Y + 6;

    int ones = moves % 10;
    int tens = (moves % 100 - ones) / 10;
    int hundreds = (moves % 1000 - tens - ones) / 100;

    draw_digit(pd, ones, text_x + 2 * DIGIT_WIDTH, text_y);
    draw_digit(pd, tens, text_x + DIGIT_WIDTH, text_y);
    draw_digit(pd, hundreds, text_x, text_y);
    
}

void draw_game_over(PlaydateAPI * pd) {
    char * win_text = "You win!";
    char * b_but = "Ⓑ";
    char * reset_text = "to reset";
    
    int win_x = 10;
    int win_y = 100;
    pd->graphics->fillRect(win_x, win_y, 60, 20, kColorWhite);
    pd->graphics->drawRect(win_x, win_y, 60, 20, kColorBlack);
    pd->graphics->drawText(win_text, strlen(win_text), kASCIIEncoding, win_x + 4, win_y + 3);
    
    int reset_x = win_x + 80;
    int reset_y = win_y - 10;
    pd->graphics->fillRect(reset_x, reset_y, 60, 40, kColorWhite);
    pd->graphics->drawRect(reset_x, reset_y, 60, 40, kColorBlack);

    pd->graphics->drawText(b_but, strlen(b_but), kUTF8Encoding, reset_x + 22, reset_y + 3);
    pd->graphics->drawText(reset_text, strlen(reset_text), kASCIIEncoding, reset_x + 4, reset_y + 4 + 15);
}

void animate_tile(PlaydateAPI * pd, SPGamePiece * game_square, uint8_t start_row, uint8_t start_col, uint8_t direction, uint8_t frame) {
    int x = start_col * (GAME_SQUARE_WIDTH + GAME_SQUARE_GAP) + GAME_BOARD_X;
    int y = start_row * (GAME_SQUARE_WIDTH + GAME_SQUARE_GAP) + GAME_BOARD_Y;

    switch (direction)
    {
        case MOVE_UP:
            // blank out the animation space
            pd->graphics->fillRect(x, y - 75, 70, 145, kColorWhite);
            // draw new square
            draw_game_square_coords(pd, x, y - frame, game_square);
            break;

        case MOVE_DOWN:
            // blank out the animation space
            pd->graphics->fillRect(x, y, 70, 145, kColorWhite);
            // draw new square
            draw_game_square_coords(pd, x, y + frame, game_square);
            break;

        case MOVE_LEFT:
            // blank out the animation space
            pd->graphics->fillRect(x - 75, y, 145, 70, kColorWhite);
            // draw new square
            draw_game_square_coords(pd, x - frame, y, game_square);
            break;

        case MOVE_RIGHT:
            // blank out the animation space
            pd->graphics->fillRect(x, y, 145, 70, kColorWhite);
            // draw new square
            draw_game_square_coords(pd, x + frame, y, game_square);
            break;
        
        default:
            break;
    }
}

void draw_digit(PlaydateAPI* pd, uint8_t digit, int x, int y) {
    pd->graphics->setLineCapStyle(kLineCapStyleRound);
    if ((digit != 1) & (digit != 4)) {
        // top
        pd->graphics->drawLine(x + 4, y + 0, x + 16, y + 0, 5, kColorBlack);
        //pd->graphics->drawLine(x + 2, y + 1, x + 6, y + 1, 1, kColorBlack);
    }

    if (((digit < 1) | (digit > 3)) & (digit != 7)) {
        // top left
        pd->graphics->drawLine(x + 0, y + 6, x + 0, y + 18, 5, kColorBlack);
        //pd->graphics->drawLine(x + 1, y + 2, x + 1, y + 5, 1, kColorBlack);
    }
    
    if ((digit < 5) | (digit > 6)) {
        // top right
        pd->graphics->drawLine(x + 20, y + 6, x + 20, y + 18, 5, kColorBlack);
        //pd->graphics->drawLine(x + 8, y + 2, x + 8, y + 5, 1, kColorBlack);
    }

    if ((digit > 1) & (digit != 7)) {
        // middle
        pd->graphics->drawLine(x + 4, y + 24, x + 16, y + 24, 5, kColorBlack);
        //pd->graphics->drawLine(x + 2, y + 7, x + 6, y + 7, 1, kColorBlack);
    }

    if ((digit == 0) | (digit == 2) | (digit == 6) | (digit == 8)) {
        // bottom left
        pd->graphics->drawLine(x + 0, y + 30, x + 0, y + 42, 5, kColorBlack);
        //pd->graphics->drawLine(x + 1, y + 8, x + 1, y + 11, 1, kColorBlack);
    }
    
    if (digit != 2) {
        // bottom right
        pd->graphics->drawLine(x + 20, y + 30, x + 20, y + 42, 5, kColorBlack);
        //pd->graphics->drawLine(x + 8, y + 8, x + 8, y + 11, 1, kColorBlack);
    }

    if ((digit != 1) & (digit != 4) & (digit != 7)) {
        // bottom
        pd->graphics->drawLine(x + 4, y + 48, x + 16, y + 48, 5, kColorBlack);
        //pd->graphics->drawLine(x + 2, y + 13, x + 6, y + 13, 1, kColorBlack);
    }
}

/*
void draw_game_square(PlaydateAPI* pd, int x, int y, const char * num) {
    // Draw the border
    draw_rect(pd, x, y, 70, 70, 2, kColorBlack);
    // Draw the background for the number
    pd->graphics->fillRect(x+4, y+4, 12, 18, kColorWhite);
    // Draw the square number
    pd->graphics->drawText(num, 1, kASCIIEncoding, x + 5, y + 5);
}

void clear_game_square(PlaydateAPI* pd, int x, int y) {
    // Blank out the square
    pd->graphics->fillRect(x,y,70, 70, kColorWhite);
}


void draw_position(PlaydateAPI* pd, uint8_t position) {
    // Draw each element of the game square

    // have the LCDBitmap be a parameter

    // Get the square number
    uint8_t number = pieces[positions[position]].number;
    
    // Create a string out of the number
    char * number_str = NULL;
    pd->system->formatString(&number_str, "%i", number);
    int x, y;

    // Get the coordinates of this square
    if (game_over) {
        x = (position % 3) * 70 + 95;
        y = (position / 3) * 70 + 15;
    } else {
        x = (position % 3) * 75 + 90;
        y = (position / 3) * 75 + 10;
    }

    if (number == 0) {
        // This is the empty square
        clear_game_square(pd, x, y);
    } else {
        // this is a game square
        // Draw the background image
        pd->graphics->drawBitmap(pieces[positions[position]].image, x, y, kBitmapUnflipped);
        if (!game_over) {
            // If the game is won, don't draw the borders and numbers
            draw_game_square(pd, x, y, number_str);
        }
        
    }
}

void draw_moves(PlaydateAPI* pd) {
    // Digit width 20
    int moves_x = 15;
    int moves_y = 50;
    pd->graphics->fillRect(moves_x, moves_y, 50, 20, kColorWhite);
    pd->graphics->drawRect(moves_x, moves_y, 50, 20, kColorBlack);

    char * moves_text;

    pd->system->formatString(&moves_text, "%d", moves);
    int text_x = moves_x + 4;
    int text_y = moves_y + 3;

    //pd->graphics->drawText(moves_text, strlen(moves_text), kASCIIEncoding, text_x, text_y);
    int ones = moves % 10;
    int tens = (moves % 100 - ones) / 10;
    int hundreds = (moves % 1000 - tens - ones) / 100;

    draw_digit(pd, ones, text_x + 32, text_y);
    draw_digit(pd, tens, text_x + 16, text_y);
    draw_digit(pd, hundreds, text_x, text_y);

    if (game_over){
        char * win_text = "You win!";
		char * a_but = "Ⓐ";
		char * reset_text = "to reset";
		
		int win_x = 10;
		int win_y = 80;
		pd->graphics->fillRect(win_x, win_y, 60, 20, kColorWhite);
		pd->graphics->drawRect(win_x, win_y, 60, 20, kColorBlack);
		pd->graphics->drawText(win_text, strlen(win_text), kASCIIEncoding, win_x + 4, win_y + 3);
		
		int reset_x = win_x;
		int reset_y = win_y + 30;
		pd->graphics->fillRect(reset_x, reset_y, 60, 40, kColorWhite);
		pd->graphics->drawRect(reset_x, reset_y, 60, 40, kColorBlack);

		pd->graphics->drawText(a_but, strlen(a_but), kUTF8Encoding, reset_x + 22, reset_y + 3);
		pd->graphics->drawText(reset_text, strlen(reset_text), kASCIIEncoding, reset_x + 4, reset_y + 4 + 15);
    }
}

void draw_digit(PlaydateAPI* pd, uint8_t digit, int x, int y) {
    if ((digit != 1) & (digit != 4)) {
        // top
        pd->graphics->drawLine(x + 2, y + 0, x + 6, y + 0, 1, kColorBlack);
        pd->graphics->drawLine(x + 2, y + 1, x + 6, y + 1, 1, kColorBlack);
    }

    if (((digit < 1) | (digit > 3)) & (digit != 7)) {
        // top left
        pd->graphics->drawLine(x + 0, y + 2, x + 0, y + 5, 1, kColorBlack);
        pd->graphics->drawLine(x + 1, y + 2, x + 1, y + 5, 1, kColorBlack);
    }
    
    if ((digit < 5) | (digit > 6)) {
        // top right
        pd->graphics->drawLine(x + 7, y + 2, x + 7, y + 5, 1, kColorBlack);
        pd->graphics->drawLine(x + 8, y + 2, x + 8, y + 5, 1, kColorBlack);
    }

    if ((digit > 1) & (digit != 7)) {
        // middle
        pd->graphics->drawLine(x + 2, y + 6, x + 6, y + 6, 1, kColorBlack);
        pd->graphics->drawLine(x + 2, y + 7, x + 6, y + 7, 1, kColorBlack);
    }

    if ((digit == 0) | (digit == 2) | (digit == 6) | (digit == 8)) {
        // bottom left
        pd->graphics->drawLine(x + 0, y + 8, x + 0, y + 11, 1, kColorBlack);
        pd->graphics->drawLine(x + 1, y + 8, x + 1, y + 11, 1, kColorBlack);
    }
    
    if (digit != 2) {
        // bottom right
        pd->graphics->drawLine(x + 7, y + 8, x + 7, y + 11, 1, kColorBlack);
        pd->graphics->drawLine(x + 8, y + 8, x + 8, y + 11, 1, kColorBlack);
    }

    if ((digit != 1) & (digit != 4) & (digit != 7)) {
        // bottom
        pd->graphics->drawLine(x + 2, y + 12, x + 6, y + 12, 1, kColorBlack);
        pd->graphics->drawLine(x + 2, y + 13, x + 6, y + 13, 1, kColorBlack);
    }
}
*/

void draw_file_list(PlaydateAPI* pd, char ** file_list, uint8_t num_files,  uint8_t offset) {
    int startx = 10;
    int starty = 32;
    int text_height = 16;

    for (int i = 0; i < num_files; i++) {
        pd->graphics->drawText(file_list[i], strlen(file_list[i]), kASCIIEncoding, startx , starty + (i * text_height) - (offset * text_height));
    }
}

void draw_file_selection(PlaydateAPI* pd, uint8_t position, LCDColor color) {
    // 10 possible positions

    if (position < 11) {
        int startx = 7;
        int starty = 31;

        pd->graphics->drawRect(startx, starty + (16 * position), 146, 18, color);
    }
}

void draw_full_image(PlaydateAPI* pd, LCDBitmap* image) {
    pd->graphics->drawBitmap(image, GAME_BOARD_X + GAME_SQUARE_GAP, GAME_BOARD_Y + GAME_SQUARE_GAP, kBitmapUnflipped);
}

void draw_iso_tile(PlaydateAPI * pd, int x, int y, int size) {
    pd->graphics->setDrawOffset(x, y);

    int size2 = size * 2;
    int size3 = size2 * 3;
     // 4
    int a[2] = {size * 3, size * 4};
    int b[2] = {0, size * 2};
    int c[2] = {size * 3, 0};
    int d[2] = {size * 6, size * 2};
    int e[2] = {size * 3, size * 5};
    int f[2] = {0, size * 3};
    int g[2] = {size * 6, size * 3};

    int top[8] = {a[0], a[1], b[0], b[1], c[0], c[1], d[0], d[1]};
    int front[8] = {e[0], e[1], f[0], f[1], b[0], b[1], a[0], a[1]};
    int side[8] = {e[0], e[1], a[0], a[1], d[0], d[1], g[0], g[1]};

    pd->graphics->fillPolygon(4, top, kColorWhite, kPolygonFillEvenOdd);
    pd->graphics->fillPolygon(4, front, kColorWhite, kPolygonFillEvenOdd);
    pd->graphics->fillPolygon(4, side, kColorWhite, kPolygonFillEvenOdd);

    pd->graphics->drawLine(a[0], a[1], b[0], b[1], 1, kColorBlack);
    pd->graphics->drawLine(a[0], a[1], d[0], d[1], 1, kColorBlack);
    pd->graphics->drawLine(c[0], c[1], b[0], b[1], 1, kColorBlack);
    pd->graphics->drawLine(c[0], c[1], d[0], d[1], 1, kColorBlack);
    
    pd->graphics->drawLine(e[0], e[1], f[0], f[1], 1, kColorBlack);
    pd->graphics->drawLine(e[0], e[1], g[0], g[1], 1, kColorBlack);
    pd->graphics->drawLine(a[0], a[1], e[0], e[1], 1, kColorBlack);
    pd->graphics->drawLine(b[0], b[1], f[0], f[1], 1, kColorBlack);
    pd->graphics->drawLine(d[0], d[1], g[0], g[1], 1, kColorBlack);

    pd->graphics->setDrawOffset(0,0);
}

void draw_iso_game(PlaydateAPI * pd, int startx, int starty, int size, int gap) {
    draw_iso_tile(pd, startx, starty - 4 * (size * 2 + gap), size);
    draw_iso_tile(pd, startx - (size * 3 + gap), starty - 3 * (size * 2 + gap), size);
    draw_iso_tile(pd, startx - 2 * (size * 3 + gap), starty - 2 * (size * 2 + gap), size);

    draw_iso_tile(pd, startx + (size * 3 + gap), starty - 3 * (size * 2 + gap), size);
    draw_iso_tile(pd, startx, starty - 2 * (size * 2 + gap), size);
    draw_iso_tile(pd, startx - (size * 3 + gap), starty - (size * 2 + gap), size);
    
    draw_iso_tile(pd, startx + 2 * (size * 3 + gap), starty - 2 * (size * 2 + gap), size);
    draw_iso_tile(pd, startx + (size * 3 + gap), starty - (size * 2 + gap), size);
}
