#include <stdio.h>
#include <stdlib.h>

#include <time.h>
#include "genetique.h"
#include "parsing.h"
#include "interface.h"
#include "parsing.h"

/* The number of generation iterations to run. */
#define GENERATION_COUNT 1000

double get_time_seconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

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

    /* Generate up to GENERATION_COUNT generations */
    double initial_time = get_time_seconds();
    for (i = 0; i < GENERATION_COUNT; i++)
    {
        nextGeneration(&generation, cities, num_cities);
        double gen_per_second = (double) (i+1) / (get_time_seconds() - initial_time);

        printf("Generation %d - average fitness: %lld - generations per second: %.3f\n",
            i + 1, getAverageFitness(&generation), gen_per_second);
    }

    /* Create the interface */
    create_window();
    render(cities, num_cities, 3002, 6, 10979192, 5232, 39176163, 50, 0);
    close_window();
    return 0;
}
