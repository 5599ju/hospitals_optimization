#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include "genetique.h"
#include "parsing.h"

/* --- CONFIGURATION --- */

/* The reproduction algorithm to use (from enum ReproduceMethod) */
#define REPRODUCTION_ALGORITHM TWOPOINT

/*
 * Number of try_improving_generation iterations to use
 * Highly affects performance, doesn't allow for a lot of randomness,
 * but is really good to quickly increase the fitness.
 * ---
 * The TOP 1 individual will receive on each generation X mutations, and each
 * mutation will only be kept if it increases the fitness.
 */
#define IMPROVING_ITERATIONS 0

/* The percentage of top individuals to keep, where 1 is 100% and 0.1 is 10% */
#define TOP_PERCENT 0.20

/*
 * The percentage of bits that will mutate, where 1 is 100% and 0.1 is 10%
 * The current implementation can flip back already flipped bits, so 100% is not a guarantee.
 * All non-top individuals receive mutations.
 */
#define MUTATION_PERCENT 0.000037

/*
 * The percentage of bits that will mutate when a random individual is created,
 * where 1 is 100% and 0.1 is 10%
 * The current implementation can flip back already flipped bits, so 100% is not a guarantee.
 */
#define INDIVIDUAL_RANDOM_PERCENT 0.1

/*
 * Tournament size for parent selection.
 * Higher values increase selection bias towards high fitness individuals.
 * (On reproduction, TOURNAMENT_SIZE random individuals will be selected,
 * and the one with the highest fitness will be selected.)
 */
#define TOURNAMENT_SIZE 3

/*
 * Number of worst performing indivuals to replace by random individuals
 */
#define RANDOM_INDIVIDUALS_PER_GENERATION 8

/*
 * Minimum numbers of inhabitants required in a city for an hospital
 * to be considered a CHRU
 */
#define POPULATION_CHRU 80000

/* Total amount of inhabitants */
#define TOTAL_INHABITANTS 65141355

/* Debug level constants */
#define DEBUG_LVL_OFF 0
#define DEBUG_LVL_NORMAL 1
#define DEBUG_LVL_VERBOSE 2
/* Debug logging. Use DEBUG_LVL_* values */
#define DEBUG DEBUG_LVL_OFF

/* --- CODE --- */

/* Include stdio.h for printf only if debugging is enabled */
#if DEBUG > DEBUG_LVL_OFF
#include <stdio.h>
#endif

void initialize_generation(Generation *G, City *cities, int num_cities)
{
    /* Make a random generation */
    random_generation(G, cities, num_cities);

    int i;
    /* Calculate fitness for the first random generation */
    #pragma omp parallel /* Multi-threaded section */
    {
        #pragma omp for /* Multi-thread this for loop */
        for (i = 0; i < NB_POPULATION; i++) {
            int inhabitantsDesert = calculate_desert_population(&G->individuals[i], cities, num_cities, NULL);
            update_fitness(&G->individuals[i], cities, num_cities, inhabitantsDesert);
        }
    }

    /* Sort the individuals by fitness */
    sort_individuals(G);
}

int calculate_desert_population(const Individual *I, const City *cities, int num_cities, int *desert_cities)
{
    int desert_population = 0;
    int desert_cities_count = 0;
    int i, j;
    for (i = 0; i < num_cities; i++)
    {
        /* If the city itself has a hospital, it is covered */
        if (is_hospital(I, i))
            continue;

        int hasNearbyHospital = 0;
        for (j = 0; j < cities[i].nb_neighbors; j++)
        {
            int neighborIndex = cities[i].neighbors[j];
            if (is_hospital(I, neighborIndex))
            {
                hasNearbyHospital = 1;
                break;
            }
        }

        if (!hasNearbyHospital)
        {
            desert_population += cities[i].population;
            desert_cities_count++;
        }
    }
    
    if (desert_cities != NULL) {
        *desert_cities = desert_cities_count;
    }

    return desert_population;
}

long long int calculate_fitness(const Individual *I, const City *cities, int num_cities, int desert_population, int *hospitals, int *chrus)
{
    /* fitness = TOTAL_INHABITANTS - habitant_desert - 5000 * nb_hopital + 4000 * nb_chru */
    int nb_hopital = 0;
    int nb_chru = 0;
    int i;
    for (i = 0; i < num_cities; i++)
    {
        if (is_hospital(I, i))
        {
            nb_hopital++;
            if (is_chru_by_population(cities[i].population))
            {
                nb_chru++;
            }
        }
    }

    #if DEBUG >= DEBUG_LVL_VERBOSE
    printf("debug: hospitals=%d\n", nb_hopital);
    #endif

    if (hospitals != NULL)
    {
        *hospitals = nb_hopital;
    }
    if (chrus != NULL)
    {
        *chrus = nb_chru;
    }

    return TOTAL_INHABITANTS - desert_population - 5000 * nb_hopital + 4000 * nb_chru;
}

void update_fitness(Individual *I, const City *cities, int num_cities, int desert_population)
{
    I->fitness = calculate_fitness(I, cities, num_cities, desert_population, NULL, NULL);
}

long long get_average_fitness(const Generation *G)
{
    long long totalFitness = 0;
    int i;
    for (i = 0; i < NB_POPULATION; i++)
    {
        totalFitness += G->individuals[i].fitness;
    }
    return totalFitness / NB_POPULATION;
}

int is_hospital(const Individual *I, int index)
{
    int unitIndex = index / BITS_IN_UNIT; /* Get the unit index in the hospitals array */
    int bitIndex = index % BITS_IN_UNIT;  /* Get the bit index in the unit */

    /* Check if the bit is 1 */
    return (I->hospitals[unitIndex] >> bitIndex) & 1;
}

int is_chru_by_population(int city_population)
{
    return city_population > POPULATION_CHRU;
}

void crossover_child(const Individual *A, const Individual *B, Individual *result)
{
    int i;
    uint8_t random; /* Random 8 bits. */

    /* Fill the hospitals array */
    for (i = 0; i < HOSPITALS_ARRAY_SIZE; i++)
    {
        random = (uint8_t)rand(); /* Get a random value (rand() output is truncated) */

        /*
         * Create the new child, that has mixed bits from A and B.
         * Each bit of the child has a 50% chance to be from A or B.
         */
        result->hospitals[i] = 0 +                          /* 0b00000000 */
                               (A->hospitals[i] & random) + /* Where "random" has bits to 1, copy the bits of A into child */
                               /* Example: 0b01011001 if random=0b11011011 and A.hospitals[i]=0b01111001 */
                               (B->hospitals[i] & (~random)); /* Where "random" has bits to 0, copy the bits of B into child */
    }
    /* TODO: Test this function */
}

void onepoint_child(const Individual *A, const Individual *B, Individual *result)
{
    const Individual *first;
    const Individual *last;

    /* Randomly select the first individual to take from */
    if (rand() % 2 == 0)
    {
        first = A;
        last = B;
    }
    else
    {
        first = B;
        last = A;
    }

    /* Get a random cutoff index */
    int cutoffIndex = rand() % HOSPITALS_ARRAY_SIZE;

    /* Copy the first cutoffIndex units */
    memcpy(result->hospitals, first->hospitals, cutoffIndex);
    /* Copy the last units */
    memcpy(result->hospitals + cutoffIndex,
           last->hospitals + cutoffIndex,
           HOSPITALS_ARRAY_SIZE - cutoffIndex);
    /* TODO: Test this function */
}

void twopoint_child(const Individual *A, const Individual *B, Individual *result)
{
    const Individual *first;
    const Individual *middle;

    /* Randomly select the first individual to take from */
    if (rand() % 2 == 0)
    {
        first = A;
        middle = B;
    }
    else
    {
        first = B;
        middle = A;
    }

    /*
     * Calculate a random proportion for each part, then convert it
     * to an actual unit count.
     */
    int unitCount = HOSPITALS_ARRAY_SIZE;
    int fromPart1 = rand() % unitCount;
    int fromPart2 = rand() % unitCount;
    int fromPart3 = rand() % unitCount;
    int total = fromPart1 + fromPart2 + fromPart3;
    if (total == 0) total = 1; /* Guard against division by zero */
    fromPart1 = ((long long)fromPart1 * unitCount) / total;
    fromPart2 = ((long long)fromPart2 * unitCount) / total;
    fromPart3 = unitCount - (fromPart1 + fromPart2);
    /* fromPart* variables now contain the exact amount of unit in each part */

    /* Copy the first part */
    memcpy(result->hospitals, first->hospitals, fromPart1);
    /* Copy the second part (middle) */
    memcpy(result->hospitals + fromPart1,
           middle->hospitals + fromPart1,
           fromPart2);
    /* Copy the third part */
    memcpy(result->hospitals + fromPart1 + fromPart2,
           first->hospitals + unitCount - fromPart3,
           fromPart3);
}

void random_individual(Individual *I, const City *cities, int num_cities)
{
    int i;
    /* Remove all hospitals */
    memset(I->hospitals, 0, HOSPITALS_ARRAY_SIZE * BITS_IN_UNIT);
    int iterations = HOSPITALS_ARRAY_SIZE * BITS_IN_UNIT * INDIVIDUAL_RANDOM_PERCENT;
    for (i = 0; i < iterations; i++)
    {
        int city_index = rand() % num_cities;
        int unit_index = city_index / BITS_IN_UNIT;
        int bit_index = city_index % BITS_IN_UNIT;
        /* Toggle the hospital bit */
        I->hospitals[unit_index] = reverse_bit(I->hospitals[unit_index], bit_index);
    }
}

int reverse_bit(int value, int index) {
    return value ^ (1 << index);
}

void random_generation(Generation *G, const City *cities, int num_cities)
{
    int i;
    for (i = 0; i < NB_POPULATION; i++)
    {
        random_individual(&G->individuals[i], cities, num_cities); /* Fills the generation with random individuals */
    }
    /* TODO: Test this function */
}

int compareIndividuals(const void *a, const void *b)
{
    const Individual *individualA = (const Individual *)a;
    const Individual *individualB = (const Individual *)b;

    /* Sort in descending order of fitness */
    if (individualB->fitness > individualA->fitness) return 1;
    if (individualB->fitness < individualA->fitness) return -1;
    return 0;
}

void sort_individuals(Generation *G)
{
    qsort(G->individuals, NB_POPULATION, sizeof(Individual), compareIndividuals);
}

void mutate(Individual *I, const City *cities, int num_cities)
{
    int i;
    int iterations = NB_VILLE * MUTATION_PERCENT;
    for (i = 0; i < iterations; i++)
    {
        int city_index = rand() % num_cities;
        int unit_index = city_index / BITS_IN_UNIT;
        int bit_index = city_index % BITS_IN_UNIT;
        /* Toggle the hospital bit */
        I->hospitals[unit_index] = reverse_bit(I->hospitals[unit_index], bit_index);
    }
}

int select_parent_index(const Generation *G)
{
    int bestIdx = rand() % NB_POPULATION;
    int i;
    for (i = 1; i < TOURNAMENT_SIZE; i++)
    {
        int idx = rand() % NB_POPULATION;
        if (G->individuals[idx].fitness > G->individuals[bestIdx].fitness)
        {
            bestIdx = idx;
        }
    }
    return bestIdx;
}

void next_generation(Generation *G, const City *cities, int num_cities, TopIndividualStats *top_individual_stats)
{
    int i;

    /* Keep the top x% of the individuals */
    int nonTopIndex = (int)(NB_POPULATION * TOP_PERCENT);

    /*
     * Deep copy of the current generation as the parent pool.
     * Ensures parents are always selected from the actual previous generation.
     */
    Generation prevGen = *G;

    /* Generate children for non-top individuals using parents from tournament */
    for (i = nonTopIndex; i < NB_POPULATION - RANDOM_INDIVIDUALS_PER_GENERATION; i++)
    {
        int parentA = select_parent_index(&prevGen);
        int parentB = select_parent_index(&prevGen);
        reproduce(&prevGen.individuals[parentA],
                  &prevGen.individuals[parentB],
                  REPRODUCTION_ALGORITHM,
                  &G->individuals[i],
                  cities,
                  num_cities);
    }

    /* Create RANDOM_INDIVIDUALS_PER_GENERATION completely random individuals to maintain diversity */
    for (i = NB_POPULATION - RANDOM_INDIVIDUALS_PER_GENERATION; i < NB_POPULATION; i++)
    {
        random_individual(&G->individuals[i], cities, num_cities);
    }

    /* Mutate all non-top x% individuals */
    for (i = nonTopIndex; i < NB_POPULATION; i++)
    {
        mutate(&G->individuals[i], cities, num_cities);
    }

    /* Try improving the top 1 individual */
    try_improving_individual(&G->individuals[0], cities, num_cities, IMPROVING_ITERATIONS);

    /* Finally, calculate and update the fitness for all individuals */
    #pragma omp parallel /* Multi-threaded section */
    {
        #pragma omp for /* Multi-thread this for loop */
        for (i = 0; i < NB_POPULATION; i++) {
            int desert_population = calculate_desert_population(&G->individuals[i], cities, num_cities, NULL);
            update_fitness(&G->individuals[i], cities, num_cities, desert_population);
        }
    }

    /* Sort the individuals by fitness */
    sort_individuals(G);

    #if DEBUG >= DEBUG_LVL_NORMAL
    printf("Fitness Top 1: %lld\n", G->individuals[0].fitness);
    printf("Fitness Top 50: %lld\n", G->individuals[49].fitness);
    #endif

    /* Update top individual stats */
    top_individual_stats->individual = &G->individuals[0];
    top_individual_stats->desert_population = calculate_desert_population(
        top_individual_stats->individual, cities, num_cities, &top_individual_stats->desert_cities);
    calculate_fitness(top_individual_stats->individual, cities, num_cities, top_individual_stats->desert_population,
        &top_individual_stats->hospitals, &top_individual_stats->chrus);
}

void reproduce(const Individual *parentA, const Individual *parentB, ReproduceMethod method, Individual *result, const City *cities, int num_cities)
{
    switch (method)
    {
        case CROSSOVER:
        {
            crossover_child(parentA, parentB, result);
            break;
        }
        case ONEPOINT:
        {
            onepoint_child(parentA, parentB, result);
            break;
        }
        case TWOPOINT:
        {
            twopoint_child(parentA, parentB, result);
            break;
        }
    }
}

void try_improving_individual(Individual *I, const City *cities, int num_cities, int iterations)
{
    long long fitness = I->fitness;
    int i;
    for (i = 0; i < iterations; i++)
    {
        int city_index = rand() % num_cities;
        int unit_index = city_index / BITS_IN_UNIT;
        int bit_index = city_index % BITS_IN_UNIT;
        /* Toggle the hospital bit */
        I->hospitals[unit_index] = reverse_bit(I->hospitals[unit_index], bit_index);
        /* Calculate the fitness */
        int inhabitantsDesert = calculate_desert_population(I, cities, num_cities, NULL);
        long long new_fitness = calculate_fitness(I, cities, num_cities, inhabitantsDesert, NULL, NULL);
        if (new_fitness <= fitness) /* If the change is not useful, revert it */
        {
            /* Revert the change */
            I->hospitals[unit_index] = reverse_bit(I->hospitals[unit_index], bit_index);
        }
        else /* The change is useful, keep it */
        {
            fitness = new_fitness;
        }
    }
    I->fitness = fitness;
}
