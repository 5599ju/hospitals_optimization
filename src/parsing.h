#ifndef _PARSING_
#define _PARSING_

#define TOTAL_CITIES 34437

/**
 * Structure to represent geographic coordinates
 */
typedef struct
{
    double lat;
    double lon;
} Coords;

/**
 * Structure to represent a city with its population, coordinates and neighbors
 */
typedef struct
{
    int population;
    Coords coordinates;
    int neighborhood_population;
    int *neighbors;
    int nb_neighbors;
} City;

/**
 * Function to parse city data from a CSV file
 */
void parse_cities_csv(const char *filename, City cities[], int *num_cities);

/**
 * Function to parse neighborhood data from a CSV file
 */
void parse_neighborhoods_csv(const char *filename, City cities[]);

#endif
