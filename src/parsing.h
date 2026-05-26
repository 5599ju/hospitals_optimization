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
 * Structure to represent a city with a population and geographic coordinates
 */
typedef struct
{
    int population;
    Coords coordinates;
} City;

/**
 * Function to parse CSV file and populate city array
 */
void parse_csv(const char *filename, City cities[], int *num_cities);

#endif