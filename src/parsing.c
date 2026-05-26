#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "parsing.h"

/* Opens a file for reading */
FILE *open_file(const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }
    return file;
}

/* Closes a file */
FILE *close_file(FILE *file)
{
    if (file)
    {
        fclose(file);
    }
    return NULL;
}

void parse_csv(const char *filename, City cities[], int *num_cities)
{
    FILE *file = open_file(filename);
    if (!file)
    {
        *num_cities = 0;
        return;
    }

    /* Buffer to store each line of the CSV file */
    char line[1024];

    int row = 0;
    int col = 0;

    /* Parse each line of the CSV file */
    while (fgets(line, sizeof(line), file))
    {
        /* Skip the header row */
        if (row == 0)
        {
            row++;
            continue;
        }

        /* Parse the values in the current line */
        City *city = &cities[row - 1];
        char *value = strtok(line, ",");
        col = 0;

        while (value)
        {
            switch (col)
            {
            /* Parse the population */
            case 7:
                city->population = atoi(value);
                break;
            /* Parse the latitude */
            case 8:
                city->coordinates.lat = strtod(value, NULL);
                break;
            /* Parse the longitude */
            case 9:
                city->coordinates.lon = strtod(value, NULL);
                break;
            default:
                break;
            }
            /* Move to the next value in the line */
            value = strtok(NULL, ",");
            col++;
        }

        /* Store the parsed city in the array */
        row++;
    }

    /* Set the number of cities */
    *num_cities = row - 1;

    close_file(file);
}
