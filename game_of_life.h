/*
 * Imperativ programmering (C)
 * Fall 25
 * Mastery test 9
 *
 * File:         game_of_life.h
* Description:   Defines data structures and functions used for
 *               game of life: the field, the cells, and the
 *               functions to update and print the game.
 * Author:       Lukas Nivung Karlström
 * CS username:  Ens23lsm
 * Date:         2025-11-25
 */

#ifndef GAME_OF_LIFE_H
#define GAME_OF_LIFE_H

#include <stdio.h>

#define ALIVE 'X'
#define DEAD  '.'

typedef struct {
    char current;
    char next;
} cell;

typedef struct {
    int rows;
    int cols;
    cell **cells;
} field;

/* Description: Allocates memory for a game field with the given 
 *              dimensions and initializes all cells to dead.
 * Input:       A pointer to the field structure, number of rows
 *              and number of columns.
 * Output:      The field structure is created with dynamically
 *              allocated memory and all cells are set to dead.
 */
void create_field(field *the_field, int rows, int cols);

/* Description: Frees all dynamically allocated memory associated with
 *              a field structure.
 * Input:       A pointer to the field structure.
 * Output:      All dynamically allocated memory is deallocated.
 */
void destroy_field(field *the_field);

/* Description: Prints current state of the game field to screen.
 * Input:       A pointer to the field structure to print.
 * Output:      The current state of the field is printed to stdout.
 */
void print_field(const field *the_field);

/* Description: Counts the number of living neighbors a cell has.
 *              Checks all 8 surrounding cells.
 * Input:       A pointer to the field structure, number of rows and columns
 *              of the cell to check.
 * Output:      Returns the number of living neighbors.
 */
int count_neighbors(const field *the_field, int row, int col);

/* Description: Calculates the next state for all cells based on
 *              the rules for game of life.
 * Input:       A pointer to the field structure.
 * Output:      The next state is calculated and stored in each cell's
 *              next field.
 */
void stage_next_generation(field *the_field);

/* Description: Copies the next state to the current state for all cells.
 *              Which updates the whole generation.
 * Input:       A pointer to the field structure.
 * Output:      The next state is copied to the current state for
 *              all cells.
 */
void commit_next_generation(field *the_field);

/* Description: Updates the field by using stage_next_generation
 *              and commit_next_generation.
 * Input:       A pointer to the field structure.
 * Output:      The field is updated to the next generation.
 */
void update_field(field *the_field);

/* Description: Prints menu and waits for input from user.
 * Input:       None.
 * Output:      Returns 1 if user wants to step to next generation,
 *              returns 0 if user wants to exit.
 */
int menu_step_or_exit(void);

#endif
