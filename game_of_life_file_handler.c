/*
 * Imperativ programmering (C)
 * Fall 25
 * Mastery test 9
 *
 * File:         game_of_life_file_handler.c
 * Description:  Implementation of Game of Life.
 *               Reads and writes field configurations in correct format.
 *               Format: first line "rows,cols", then rows lines of chars
 *               where '*' is ALIVE and '0' is DEAD.
 * Author:       Lukas Nivung Karlström
 * CS username:  Ens23lsm
 * Date:         2025-11-25
 */

#include "game_of_life_file_handler.h"
#include <stdlib.h>

int load_config_from_file(field *the_field, FILE *fp)
{
    int rows = 0;
    int cols = 0;
    int ch;
    int ch2;

    if (fscanf(fp, "%d,%d", &rows, &cols) != 2) {
        fprintf(stderr, "Incorrect configuration file format\n");
        fclose(fp);
        return 1;
    }

    ch = fgetc(fp);

    while (ch != '\n' && ch != EOF) {
        ch = fgetc(fp);
    }

    create_field(the_field, rows, cols);

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            ch2 = fgetc(fp);
            if (ch2 == '*') {
                the_field->cells[r][c].current = ALIVE;
            } else {
                the_field->cells[r][c].current = DEAD;
            }

        }
        ch = fgetc(fp);
        while (ch != '\n' && ch != EOF) {
            ch = fgetc(fp);
        }
    }

    fclose(fp);
    return 0;
}

int save_config_to_file (const field the_field, FILE *fp)
{
    if (fprintf(fp, "%d,%d\n", the_field.rows, the_field.cols) == EOF) {
        fclose(fp);
        return 1;
    }

    for (int r = 0; r < the_field.rows; r++) {
        for (int c = 0; c < the_field.cols; c++) {
            char out;
            if (the_field.cells[r][c].current == ALIVE) {
                out = '*';
            } else {
                out = '0';
            }
            fputc(out, fp);
        }
        fputc('\n', fp);
    }

    fclose(fp);
    return 0;
}