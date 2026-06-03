#include <stdio.h>
#include <stdlib.h>

#include <time.h>
#include "genetique.h"
#include "parsing.h"
#include "interface.h"
#include "parsing.h"

/* The number of generation iterations to run. */
#define GENERATION_COUNT 10000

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
    TopIndividualStats top_individual_stats;
    initialize_generation(&generation, cities, num_cities);

    /* Create the interface */
    create_window();
    
    /* Generate up to GENERATION_COUNT generations */
    double initial_time = get_time_seconds();
    long long all_time_high_fitness = 0;
    int i;
    for (i = 0; i < GENERATION_COUNT; i++)
    {
        nextGeneration(&generation, cities, num_cities, &top_individual_stats);
        double gen_per_second = (double) (i+1) / (get_time_seconds() - initial_time);
        long long generation_max_fitness = generation.individuals[0].fitness;
        if (generation_max_fitness > all_time_high_fitness)
        {
            all_time_high_fitness = generation_max_fitness;
        }
        
        long long avg_fitness = getAverageFitness(&generation);
        printf("Generation %d - Fitness: max=%lld avg=%lld AllTime=%lld - generations per second: %.3f\n",
            i + 1, generation_max_fitness, avg_fitness, all_time_high_fitness, gen_per_second);
    }
    render(cities, num_cities, 3002, 6, 10979192, 5232, 39176163, 50, 0);
    close_window();
    return 0;
}
