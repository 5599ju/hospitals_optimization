#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#include "preparsing.h"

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

/* Opens a file for writing */
FILE *write_file(const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (!file)
    {
        fprintf(stderr, "Error opening file for writing: %s\n", filename);
        return NULL;
    }
    return file;
}

/* Function to calculate the distance between two cities with haversine formula */
double calculate_distance(City city1, City city2)
{
    double lat1 = city1.coordinates.lat;
    double lon1 = city1.coordinates.lon;
    double lat2 = city2.coordinates.lat;
    double lon2 = city2.coordinates.lon;

    double dlat = (lat2 - lat1) * M_PI / 180.0;
    double dlon = (lon2 - lon1) * M_PI / 180.0;

    double haversine = sin(dlat / 2) * sin(dlat / 2) + cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) * sin(dlon / 2) * sin(dlon / 2);
    double central_angle = 2 * atan2(sqrt(haversine), sqrt(1 - haversine));

    return 6371000 * central_angle;
}

/* Function to check if two cities are within 10 km of each other */
int is_within_10km(City city1, City city2)
{
    double distance = calculate_distance(city1, city2);

    return distance <= 10000.0;
}

void parse_cities(const char *filename, City cities[])
{
    FILE *file = open_file(filename);
    if (!file)
    {
        return;
    }

    /* Buffer to store each line of the CSV file */
    char line[1024];
    int row = 0;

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
        int col = 0;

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

        row++;
    }

    close_file(file);
}

void write_city_csv(const char *output_filename, City cities[])
{
    FILE *file = write_file(output_filename);
    if (!file)
    {
        return;
    }

    int i;

    /* Write each city's data to the CSV file */
    for (i = 0; i < MAX_CITIES; i++)
    {
        fprintf(file, "%d,%lf,%lf\n",
                cities[i].population,
                cities[i].coordinates.lat,
                cities[i].coordinates.lon);
    }

    close_file(file);
}

void create_neighborhood_csv(const char *output_filename, City cities[])
{
    FILE *file = write_file(output_filename);
    if (!file)
    {
        return;
    }

    int *neighbors = malloc(MAX_CITIES * sizeof(int));
    if (!neighbors)
    {
        close_file(file);
        return;
    }

    int i, j, k;

    for (i = 0; i < MAX_CITIES; i++)
    {
        int total_population = cities[i].population;
        int nb_neighbors = 0;

        /* Check each city to see if it's a neighbor */
        for (j = 0; j < MAX_CITIES; j++)
        {
            if (j == i)
            {
                continue;
            }

            if (is_within_10km(cities[i], cities[j]))
            {
                total_population += cities[j].population; /* Add the population of the neighboring city */
                neighbors[nb_neighbors++] = j;            /* Store the index of the neighboring city */
            }
        }

        fprintf(file, "%d", total_population);

        /* Write the indices of neighboring cities */
        for (k = 0; k < nb_neighbors; k++)
        {
            fprintf(file, ",%d", neighbors[k]);
        }

        fprintf(file, "\n");
    }

    free(neighbors);
    close_file(file);
}