#include <stdio.h>
#include <stdlib.h>

#include <time.h>
#include "genetique.h"
#include "parsing.h"

/* Set to 0 to disable the graphical interface (+70% performance) */
#define ENABLE_INTERFACE 1

#if ENABLE_INTERFACE
#include "interface.h"
#endif

/* The number of generation iterations to run. */
#define GENERATION_COUNT 10000

double get_time_seconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

#if ENABLE_INTERFACE
void update_interface(City *cities, 
    int num_cities, 
    TopIndividualStats *top_individual_stats, 
    long long avg_fitness, 
    int generation)
{
    CityHospitalState cities_with_hospital[TOTAL_CITIES];
    int i;
    /* Build the cities_with_hospital array (boolean) */
    for (i = 0; i < TOTAL_CITIES; i++) {
        if (is_hospital(top_individual_stats->individual, i))
        {
            if (is_chru_by_population(cities[i].population))
            {
                cities_with_hospital[i] = CHRU;
            }
            else
            {
                cities_with_hospital[i] = HOSPITAL;
            }
        }
        else {
            cities_with_hospital[i] = NOTHING;
        }
    }

    render(cities, num_cities, 
        top_individual_stats->hospitals, 
        top_individual_stats->chrus,
        top_individual_stats->desert_population, 
        top_individual_stats->desert_cities,
        generation,
        top_individual_stats->individual->fitness, 
        NB_POPULATION, 
        avg_fitness,
        cities_with_hospital);
}
#endif


/* Export results in an output csv */
void export_csv(City *cities, int num_cities,
                Individual *best, const char *path)
{
    FILE *f = fopen(path, "w");
    if (!f) {
        fprintf(stderr, "Cannot open %s\n", path); 
        return;
    }

    fprintf(f, "has_hospital,hospital_type,beds,is_desert,population\n");
    int i, j;
    for (i = 0; i < num_cities; i++) {

        int hop = is_hospital(best, i);
        int chru = hop && is_chru_by_population(cities[i].population);

        int desert = 0;
        if (!hop) {
            desert = 1;
            for (j = 0; j < cities[i].nb_neighbors; j++) {
                if (is_hospital(best, cities[i].neighbors[j])) {
                    desert = 0;
                    break;
                }
            }
        }
        int beds = hop ? (int)(cities[i].neighborhood_population * 5.4 / 1000.0) : 0;

        fprintf(f, "%d,%s,%d,%d,%d\n",
            hop,
            chru ? "CHRU" : (hop ? "hôpital" : "null"),
            beds,
            desert,
            cities[i].population
        );
    }

    fclose(f);
    printf("CSV exporté : %s\n", path);
}

int main(int argc, char const *argv[])
{
    City *cities = malloc(sizeof(City) * TOTAL_CITIES);
    if (cities == NULL)
    {
        return EXIT_FAILURE;
    }
    int num_cities;

    parse_cities_csv("data/cities.csv", cities, &num_cities);
    parse_neighborhoods_csv("data/neighborhoods.csv", cities);

    /* Set the random seed */
    srand(time(NULL));

    Generation *generation = malloc(sizeof(Generation));
    if (generation == NULL)
    {
        return EXIT_FAILURE;
    }
    TopIndividualStats top_individual_stats;
    initialize_generation(generation, cities, num_cities);

    #if ENABLE_INTERFACE
    /* Create the interface */
    create_window();
    #endif
    
    /* Generate up to GENERATION_COUNT generations */
    double initial_time = get_time_seconds();
    int i;
    for (i = 0; i < GENERATION_COUNT; i++)
    {
        next_generation(generation, cities, num_cities, &top_individual_stats);
        double gen_per_second = (double) (i+1) / (get_time_seconds() - initial_time);
        long long generation_max_fitness = generation->individuals[0].fitness;
        
        long long avg_fitness = get_average_fitness(generation);
        printf("Generation %d - Fitness: max=%lld avg=%lld - generations per second: %.3f\n",
            i + 1, generation_max_fitness, avg_fitness, gen_per_second);
        
        #if ENABLE_INTERFACE
        /* Update interface*/
        update_interface(cities, num_cities, &top_individual_stats, avg_fitness, i + 1);
        #endif
    }
    export_csv(cities, num_cities, top_individual_stats.individual, "output/output.csv");

    free(generation);
    free(cities);

    #if ENABLE_INTERFACE
    wait_mouse(); /* Prevent the window from closing instantly */

    close_window();
    #endif

    return 0;
}
