#include "sp_interface.h"

void setup_interface(SPInterface * info, PlaydateAPI * pd, uint8_t board_size) {
    
    info->pd = pd;
    info->board_size = board_size;
    info->num_pieces = board_size * board_size;
    info->image_select = false;
    info->select_row = 0;
    info->select_col = 0;

    info->move_tile = false;

    info->game_pieces = pd->system->realloc(NULL, sizeof(SPGamePiece[info->num_pieces]));

    for (int i = 0; i < info->num_pieces; i++) {
        info->game_pieces[i].number = i + 1;
        info->game_pieces[i].image = NULL;
    }

    // pattern for the background
    info->background[0] = ~(0b00000001);
    info->background[1] = ~(0b00100010);
    info->background[2] = ~(0b01000100);
    info->background[3] = ~(0b10001000);
    info->background[4] = ~(0b00010000);
    info->background[5] = ~(0b00100010);
    info->background[6] = ~(0b01000100);
    info->background[7] = ~(0b10001000);

    // Set the alpha for the background pattern
    for (int i = 8; i < 16; i++) {
        info->background[i] = 0xff;
    }
    
    // Retrieve the list of available images
    retrieve_image_names(info);
    set_random_image(info);
    show_interface(info);
    draw_game_selection(info->pd, info->select_row, info->select_col, kColorBlack);
}


void retrieve_image_names(SPInterface * info) {
    // Reset number of images;
    info->game_images.number_of_images = 0;
    info->game_images.image_list = info->pd->system->realloc(NULL, 256 * sizeof(char));
    // Write the image names to the array
    info->pd->file->listfiles("images", &image_handler, info, 0);
}

void image_handler(const char * path, void * userData) {
    // Callback function that adds a file path to the list of images
    // Cast userData to 
    SPInterface * info = userData;
    // Copy the directory name into the image name array
    info->pd->system->formatString(&(info->game_images.image_list[info->game_images.number_of_images]), "%s", path);
    
    // Remove the slash
    info->game_images.image_list[info->game_images.number_of_images][strlen(path)-1] = '\0';

    info->game_images.number_of_images += 1;
}

void set_random_image(SPInterface * info) {
    // Pick a random image
    info->current_image_id = rand() % info->game_images.number_of_images;

    set_image(info);
}

void set_image(SPInterface * info) {
    // make the file path string
    char * file_path_table = NULL;
    info->pd->system->formatString(&file_path_table, "images/%s/%st", info->game_images.image_list[info->current_image_id], info->game_images.image_list[info->current_image_id]);
    char * file_path_full = NULL;
    info->pd->system->formatString(&file_path_full, "images/%s/%s", info->game_images.image_list[info->current_image_id], info->game_images.image_list[info->current_image_id]);

    // Create the bitmap table
    LCDBitmapTable * image = info->pd->graphics->loadBitmapTable(file_path_table, NULL);

    info->current_image = info->pd->graphics->loadBitmap(file_path_full, NULL);

    for (int i = 0; i < info->num_pieces; i++) {
        // Create a string with the file path
        //info->pd->system->formatString(&file_path, "images/%s/%d", info->game_images.image_list[info->current_image_id], i);
        
        // Set the piece number
        info->game_pieces[i].number = i + 1;
        // Free any current bitmap
        info->pd->graphics->freeBitmap(info->game_pieces[i].image);
        // Load a new bitmap for this piece
        //info->game_pieces[i].image = info->pd->graphics->loadBitmap(file_path, NULL);
        info->game_pieces[i].image = info->pd->graphics->getTableBitmap(image, i);
    }
}

void show_interface(SPInterface * info) {
    // Clear Screen
    info->pd->graphics->clear(kColorWhite);

    draw_game_area(info->pd, info->background);

    if (info->image_select) {
        draw_file_select_menu(info->pd, info->background);
    } else {
        draw_move_area(info->pd, info->background);
    }
}

void change_selection(SPInterface * info, int direction) {
    if (info->image_select) {
        // clear the current selection
        draw_file_selection(info->pd, info->image_select_row, kColorWhite);

        bool redraw_list = false;

        switch (direction)
        {
        case SEL_UP:
            if (info->image_select_row == 0) {
                if (info->image_select_offset > 0) {
                    info->image_select_offset--;
                    redraw_list = true;
                }
            } else {
                info->image_select_row--;
            }
            break;

        case SEL_DOWN:
            if (info->image_select_row == 9) {
                if ((FILE_LIST_WINDOW + info->image_select_offset) < info->game_images.number_of_images) {
                    info->image_select_offset++;
                    redraw_list = true;
                }
            } else {
                if (info->image_select_row + info->image_select_offset + 1 < info->game_images.number_of_images) {
                    info->image_select_row++;
                }
                
            }
            break;
        
        default:
            break;
        }

        if (redraw_list) {
            info->pd->graphics->clear(kColorWhite);
            draw_file_list(info->pd, info->game_images.image_list, info->game_images.number_of_images, info->image_select_offset);
            draw_game_area(info->pd, info->background);
            draw_file_select_menu(info->pd, info->background);
        }
        update_sample_image(info, info->image_select_row + info->image_select_offset);
        draw_full_image(info->pd, info->potential_selection);
        draw_file_selection(info->pd, info->image_select_row, kColorBlack);
    } else {
        // Clear the current selection
        draw_game_selection(info->pd, info->select_row, info->select_col, kColorWhite);

        switch (direction)
        {
        case SEL_UP:
            if (info->select_row == 0) {
                info->select_row = info->board_size - 1;
            } else {
                info->select_row -= 1;
            }
            break;
        
        case SEL_DOWN:
            if (info->select_row == info->board_size - 1) {
                info->select_row = 0;
            } else {
                info->select_row += 1;
            }
            break;

        case SEL_LEFT:
            if (info->select_col == 0) {
                info->select_col = info->board_size - 1;
            } else {
                info->select_col -= 1;
            }
            break;

        case SEL_RIGHT:
            if (info->select_col == info->board_size - 1) {
                info->select_col = 0;
            } else {
                info->select_col += 1;
            }
            break;
        
        default:
            //info->select_row = 0;
            //info->select_col = 0;
            break;
        }

        // Draw new selection
        draw_game_selection(info->pd, info->select_row, info->select_col, kColorBlack);
    }
}

void swap_tiles(SPInterface * info, int pos1, int pos2, int piece) {
    int row1 = pos1 / info->board_size;
    int col1 = pos1 % info->board_size;

    int row2 = pos2 / info->board_size;
    int col2 = pos2 % info->board_size;

    //clear_game_square(info->pd, row1, col1);

    //draw_game_square(info->pd, row2, col2, &info->game_pieces[piece]);

    info->move_tile = true;
    info->current_frame = 0;
    info->tile_moving = &info->game_pieces[piece];
    info->move_row = row1;
    info->move_col = col1;

    if (row2 < row1) {
        info->move_direction = MOVE_UP;
    } else if (row2 > row1) {
        info->move_direction = MOVE_DOWN;
    } else if (col2 < col1) {
        info->move_direction = MOVE_LEFT;
    } else if (col2 > col1) {
        info->move_direction = MOVE_RIGHT;
    } else {
        info->move_direction = MOVE_NONE;    
    }
}


void select_image(void * userdata) {
    // Check for gameover in here, to not allow for selction
    // when the game is over

    // Create interface info pointer
    SPInterface * info = (SPInterface *) userdata;

    info->image_select = true;
    info->image_select_row = 0;
    info->image_select_offset = 0;

    update_sample_image(info, 0);

    

    PlaydateAPI * pd = info->pd;

    pd->graphics->clear(kColorWhite);

    // draw file list
    draw_file_list(pd, info->game_images.image_list, info->game_images.number_of_images, info->image_select_offset);

    draw_file_select_menu(pd, info->background);
    draw_game_area(pd, info->background);

    draw_full_image(info->pd, info->potential_selection);

    draw_file_selection(pd, 0, kColorBlack);

}

void update_sample_image(SPInterface * info, uint8_t selection) {
    char * file_path = NULL;
    // Create a string with the file path
    info->pd->system->formatString(&file_path, "images/%s/%s", info->game_images.image_list[selection], info->game_images.image_list[selection]);
    info->pd->graphics->freeBitmap(info->potential_selection);
    // Load a new bitmap for this piece
    info->potential_selection = info->pd->graphics->loadBitmap(file_path, NULL);
}


void show_game_board(SPInterface * info, uint8_t ** game_state) {
    
    // Iterate through game board to draw pieces
    for (int i = 0; i < info->board_size; i++) {
        for (int j = 0; j < info->board_size; j++) {
            draw_game_square(info->pd, i, j, &(info->game_pieces[game_state[i][j]]));
        }
    }
}

void move_tile(SPInterface * info, uint8_t speed) {
    if (info->move_tile & (info->current_frame < 75)) {
        animate_tile(info->pd, info->tile_moving, info->move_row, info->move_col, info->move_direction, info->current_frame);
        change_selection(info, SEL_NONE);
        info->current_frame += speed;
    } else {
        animate_tile(info->pd, info->tile_moving, info->move_row, info->move_col, info->move_direction, 75);
        info->move_tile = false;
        change_selection(info, SEL_NONE);
    }
    
}


/*
void setup_pieces(struct game_info * info, uint8_t image_number) {
    info->game_pieces = info->pd->system->realloc(NULL, 9 * sizeof(struct puzzle_piece));

    char * file_path = NULL;

    for (uint8_t i = 0; i < 9; i++) {
        
        info->pd->system->formatString(&file_path, "images/%s/%d", image_names[image_number], i);
        
        info->game_pieces[i].number = i + 1;
        // Free any current bitmap
        info->pd->graphics->freeBitmap(pieces[i].image);
        // Load a new bitmap for this piece
        info->game_pieces[i].image = info->pd->graphics->loadBitmap(file_path, NULL);
    }
    // Last piece number is set to 0 to make it be blank on the game board
    info->game_pieces[8].number = 0;

    // Maybe load the full image at some point?

}

void setup_pieces_random(PlaydateAPI* pd) {
    // Is this needed, maybe only need to do first time
    retrieve_image_names(pd);

    // Need to free old bitmaps
    
    // Select an image
    uint8_t image_number = rand() % number_of_images;

    setup_pieces(pd, image_number);
    
}



void draw_background(PlaydateAPI* pd) {
	int x1 = -120;
	int y1 = 240;
	int x2 = 0;
	int y2 = 0;

    // Background lines
	//for (int i = 0; i < 520; i += 15) {
		//pd->graphics->drawLine(x1 + i, y1, x2 + i, y2, 1, kColorBlack);
	//}


    // The pattern is global?
    LCDPattern background_pattern;

    background_pattern[0] = ~(0b00000001);
    background_pattern[1] = ~(0b00100010);
    background_pattern[2] = ~(0b01000100);
    background_pattern[3] = ~(0b10001000);
    background_pattern[4] = ~(0b00010000);
    background_pattern[5] = ~(0b00100010);
    background_pattern[6] = ~(0b01000100);
    background_pattern[7] = ~(0b10001000);

    //background_pattern[0] = ~(0b11100000);
    //background_pattern[1] = ~(0b00001010);
    //background_pattern[2] = ~(0b11101010);
    //background_pattern[3] = ~(0b00001010);
    //background_pattern[4] = ~(0b10100000);
    //background_pattern[5] = ~(0b10101110);
    //background_pattern[6] = ~(0b10100000);
    //background_pattern[7] = ~(0b00001110);

    for (int i = 8; i < 16; i++) {
        background_pattern[i] = 0xff;
    }

    pd->graphics->fillRect(0, 0, 400, 240, background_pattern);
	
    if (image_select) {
        // Image view area
        pd->graphics->fillRect(160, 5, 230, 230, kColorWhite);
        pd->graphics->drawRect(160, 5, 230, 230, kColorBlack);

        // File select area
        pd->graphics->fillRect(5, 5, 150, 190, kColorWhite);

        // File select title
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

    } else {
        // Game board area
        pd->graphics->fillRect(85, 5, 230, 230, kColorWhite);
        pd->graphics->drawRect(85, 5, 230, 230, kColorBlack);

        // Moves area
        int moves_x = 15;
        int moves_y = 20;
        pd->graphics->fillRect(moves_x, moves_y, 50, 20, kColorWhite);
        pd->graphics->drawRect(moves_x, moves_y, 50, 20, kColorBlack);

        pd->graphics->drawText("Moves", 5, kASCIIEncoding, moves_x + 4, moves_y + 3);
    }
}


void draw_game_board(PlaydateAPI* pd) {
    draw_background(pd);
    // Iterate through the positions array to draw each position
    for (int i = 0; i < 9; i++) {
        draw_position(pd, i);
    }
}


void draw_selection(PlaydateAPI* pd, uint8_t position) {
    if (image_select) {
        // Draw the cursor over the current selection
    } else {
    
        // Erase the old selection cursor
        int x = (selection % 3) * 75 + 90 - 3;
        int y = (selection / 3) * 75 + 10 - 3;
        pd->graphics->drawRect(x, y, 76, 76, kColorWhite);
        
        if (!game_over) {
            // Draw the new selction cursor
            x = (position % 3) * 75 + 90 - 3;
            y = (position / 3) * 75 + 10 - 3;
            pd->graphics->drawRect(x, y, 76, 76, kColorBlack);

            selection = position;
        }
    }
}

void draw_image_interface(PlaydateAPI* pd) {
    /*
        Calling this should check the current selection and draw the
        interface. If the selction is beyond the current file selection
        window, 
    
    

    //pd->graphics->setDrawOffset(15,40);
    int startx = 15;
    int starty = 40;
    
    for (int i = 0; i < number_of_images; i++){
        pd->graphics->drawText(image_names[i], strlen(image_names[i]), kASCIIEncoding, startx, starty);
        starty += 25;
        if (starty > 170) {
            break;
        }
    }
    image_selection = 0;

    draw_image_selection(pd, 0);
}

void draw_image_selection(PlaydateAPI* pd, uint8_t next_image_id) {
    // First text is at (15, 40)
    int firstx = 15;
    int firsty = 40;

    // Reset old selection
    int selection_y = firsty - 5 + (image_selection * 25);
    pd->graphics->drawRect(firstx - 5, selection_y, 140, 25, kColorWhite);

    // Draw new selection
    image_selection = next_image_id;
    selection_y = firsty - 5 + (image_selection * 25);
    pd->graphics->drawRect(firstx - 5, selection_y, 140, 25, kColorBlack);

    char * file_path = NULL;

    pd->system->formatString(&file_path, "images/%s/%s", image_names[image_selection], image_names[image_selection]);

    pd->graphics->freeBitmap(current_image);

    current_image = pd->graphics->loadBitmap(file_path, NULL);

    pd->graphics->drawBitmap(current_image, 170, 15, kBitmapUnflipped);
}

*/




