/*
 * Imperativ programmering (C)
 * Fall 25
 * Mastery test 9
 *
 * File:         game_of_life.c
 * Description:  Implementation of Game of Life logic.
 *               Handles memory allocation, neighbor counting, and
 *               generation updates according to the game rules.
 * Author:       Lukas Nivung Karlström
 * CS username:  Ens23lsm
 * Date:         2025-11-25
 */

#include "game_of_life.h"
#include <stdlib.h>

void create_field(field *the_field, int rows, int cols)
{
    the_field->rows = rows;
    the_field->cols = cols;

    the_field->cells = malloc(rows * sizeof(cell *));

    for (int r = 0; r < rows; r++) {
        the_field->cells[r] = calloc(cols, sizeof(cell));

        for (int c = 0; c < cols; c++) {
            the_field->cells[r][c].current = DEAD;
        }
    }
}


void destroy_field(field *the_field)
{
    for (int r = 0; r < the_field->rows; r++) {
        free(the_field->cells[r]);
    }

    free(the_field->cells);
}


void print_field(const field *the_field)
{
    for (int r = 0; r < the_field->rows; r++) {
        for (int c = 0; c < the_field->cols; c++) {
            putchar(the_field->cells[r][c].current);
            putchar(' ');
        }
        putchar('\n');
    }
}

int count_neighbors(const field *the_field, int row, int col)
{
    int alive = 0;

    for (int r = row - 1; r <= row + 1; r++) {
        for (int c = col - 1; c <= col + 1; c++) {
            if (r >= 0 && r < the_field->rows && c >= 0 && c < the_field->cols) {
                if (r != row || c != col) {
                    if (the_field->cells[r][c].current == ALIVE) {
                        alive++;
                    }
                }
            }
        }
    }
    return alive;
}

void stage_next_generation(field *the_field)
{
    for (int r = 0; r < the_field->rows; r++) {
        for (int c = 0; c < the_field->cols; c++) {
            int n = count_neighbors(the_field, r, c);
            char cur = the_field->cells[r][c].current;

            if (n == 3) {
                the_field->cells[r][c].next = ALIVE;
            } else if (n == 2 && cur == ALIVE) {
                the_field->cells[r][c].next = ALIVE;
            } else {
                the_field->cells[r][c].next = DEAD;
            }
        }
    }
}

void commit_next_generation(field *the_field)
{
    for (int r = 0; r < the_field->rows; r++) {
        for (int c = 0; c < the_field->cols; c++) {
            the_field->cells[r][c].current = the_field->cells[r][c].next;
        }
    }
}

void update_field(field *the_field)
{
    stage_next_generation(the_field);
    commit_next_generation(the_field);
}

int menu_step_or_exit(void)
{
    char buffer[10];
    
    printf("Select one of the following options:\n");
    printf("(enter) Step\n");
    printf("(any) Save and exit\n");
    
    fgets(buffer, sizeof(buffer), stdin);
    
    if (buffer[0] == '\n') {
        return 1;
    }
    return 0;
}
