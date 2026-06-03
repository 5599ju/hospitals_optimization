#include <stdio.h>
#include <stdlib.h>

#include <time.h>
#include "genetique.h"
#include "parsing.h"
#include "interface.h"
#include "parsing.h"

int main(int argc, char const *argv[])
{
    City cities[TOTAL_CITIES];
    int num_cities;

    parse_cities_csv("data/cities.csv", cities, &num_cities);
    parse_neighborhoods_csv("data/neighborhoods.csv", cities);

    /* Set the random seed */
    srand(time(NULL));

    Generation generation;
    randomGeneration(&generation, cities, num_cities);
    int i;
    /* Calculate fitness for the first random generation */
    for (i = 0; i < NB_POPULATION; i++) {
        int inhabitantsDesert = calculateInhabitantsDesert(&generation.individuals[i], cities, num_cities);
        setFitness(&generation.individuals[i], cities, num_cities, inhabitantsDesert);
    }

    /* Generate up to 10000 generations */
    for (i = 0; i < 10000; i++)
    {
        nextGeneration(&generation, cities, num_cities);
        printf("Generation %d - average fitness: %lld\n", i + 1, getAverageFitness(&generation));
    }

    /* Create the interface */
    create_window();
    render(cities, num_cities, 3002, 6, 10979192, 5232, 39176163, 50, 0);
    close_window();
    return 0;
}
