/*
 * Imperativ programmering (C)
 * Fall 25
 * Mastery test 9
 *
 * File:         mp9.c
 * Description:  Main program for Conway's Game of Life.
 *               Reads initial configuration from a file, runs the
 *               program, and saves the last state to an output file.
 *
 * Author:       Lukas Nivung Karlström
 * CS username:  Ens23lsm
 * Date:         2025-11-25
 * Input:        Two command-line arguments, input file and output file.
 * Output:       Game field printed to screen and last state to output file.
 */

#include <stdio.h>
#include <stdlib.h>

#include "game_of_life.h"
#include "game_of_life_file_handler.h"

/* Description: Checks the parameters to the program. Checks if the
*               call to the program has the right number of
*               parameters. Open the input and output files.
* Input:        The parameters to the program and two pointers to file
*               pointers.
* Output:       Returns 0 when the files are correctly opened.
*               Returns a non-zero value on failure. */

int check_prog_params(int argc, const char *argv[], 
                    FILE **in_file_p, FILE **out_file_p)
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input configuration file> <output configuration file>\n", argv[0]);
        return 1;
    }

    *in_file_p = fopen(argv[1], "r");
    if (*in_file_p == NULL) {
        fprintf(stderr, "Could not open the file: %s\n", argv[1]);
        return 1;
    }

    *out_file_p = fopen(argv[2], "w");
    if (*out_file_p == NULL) {
        fprintf(stderr, "Could not open the file: %s\n", argv[2]);
        fclose(*in_file_p);
        return 1;
    }

    return 0;
}

int main(int argc, const char *argv[])
{
    FILE *in_fp = NULL;
    FILE *out_fp = NULL;
    int user_choice;

    int rc = check_prog_params(argc, argv, &in_fp, &out_fp);

    if (rc != 0) {
        return 0;
    }


    field the_field;
    the_field.rows = 0;
    the_field.cols = 0;
    the_field.cells = NULL;

    rc = load_config_from_file(&the_field, in_fp);
    if (rc != 0) {
        fclose(out_fp);
        return 0;
    }

    do {
        print_field(&the_field);
        user_choice = menu_step_or_exit();
        if (user_choice) {
            update_field(&the_field);
        }
    } while (user_choice);

    save_config_to_file(the_field, out_fp);

    destroy_field(&the_field);
    return 0;
}
