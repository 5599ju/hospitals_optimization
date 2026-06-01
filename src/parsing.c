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

void parse_cities_csv(const char *filename, City cities[], int *num_cities)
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

    /* Parse each line of the CSV file */
    while (fgets(line, sizeof(line), file))
    {
        /* Parse the values in the current line */
        City *city = &cities[row];
        char *value = strtok(line, ",");
        int col = 0;

        while (value)
        {
            switch (col)
            {
            /* Parse the population */
            case 0:
                city->population = atoi(value);
                break;
            /* Parse the latitude */
            case 1:
                city->coordinates.lat = strtod(value, NULL);
                break;
            /* Parse the longitude */
            case 2:
                city->coordinates.lon = strtod(value, NULL);
                break;
            default:
                break;
            }
            /* Move to the next value in the line */
            value = strtok(NULL, ",");
            col++;
        }

        row++;
    }
    /* Set the number of cities */
    *num_cities = row;

    close_file(file);
}

void parse_neighborhoods_csv(const char *filename, City cities[])
{
    FILE *file = open_file(filename);
    if (!file)
        return;

    int *temp = malloc(TOTAL_CITIES * sizeof(int));
    if (!temp)
    {
        close_file(file);
        return;
    }

    /* Buffer to store each line of the CSV file */
    char line[65536];
    int row = 0;

    /* Parse each line of the CSV file */
    while (fgets(line, sizeof(line), file))
    {
        /* Parse the values in the current line */
        City *city = &cities[row];
        char *value = strtok(line, ",");
        int col = 0;
        int nb = 0;

        while (value)
        {
            if (col == 0)
            {
                /* Parse the neighborhood population */
                city->neighborhood_population = atoi(value);
            }
            else
            {
                /* Parse the neighbor IDs */
                temp[nb++] = atoi(value);
            }

            /* Move to the next value in the line */
            value = strtok(NULL, ",");
            col++;
        }

        /* Set the number of neighbors and allocate memory for the neighbor array */
        city->nb_neighbors = nb;
        city->neighbors = malloc(nb * sizeof(int));

        if (city->neighbors == NULL)
        {
            free(temp);
            close_file(file);
            return;
        }

        /* Copy the neighbor IDs to the city's neighbor array */
        memcpy(city->neighbors, temp, nb * sizeof(int));
        row++;
    }

    free(temp);
    close_file(file);
}
