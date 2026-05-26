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

void parse_cities(const char *filename, City cities[]);
void write_city_csv(const char *output_filename, City cities[]);
void create_neighborhood_csv(const char *output_filename, City cities[]);

#endif