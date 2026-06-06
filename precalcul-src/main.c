#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "preparsing.h"

int main(int argc, char const *argv[])
{
    City *cities = malloc(MAX_CITIES * sizeof(City));
    if (!cities)
    {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    parse_cities("../data/communes-france-metropole-2025.csv", cities);
    write_city_csv("../data/cities.csv", cities);
    create_neighborhood_csv("../data/neighborhoods.csv", cities);

    free(cities);
    return 0;
}