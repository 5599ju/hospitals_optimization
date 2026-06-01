#ifndef _PREPARSING_
#define _PREPARSING_

#define MAX_CITIES 34437
#define M_PI 3.14159265358979323846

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
 * Function to parse city data from a CSV file
 */
void parse_cities(const char *filename, City cities[]);

/**
 * Function to write city data to a CSV file
 */
void write_city_csv(const char *output_filename, City cities[]);

/**
 * Function to create a CSV file with a list of neighboring cities
 */
void create_neighborhood_csv(const char *output_filename, City cities[]);

#endif