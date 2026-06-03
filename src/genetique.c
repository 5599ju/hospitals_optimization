#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "genetique.h"
#include "parsing.h"

/* --- CONFIGURATION --- */

/* The reproduction algorithm to use (from enum ReproduceMethod) */
#define REPRODUCTION_ALGORITHM TWOPOINT

/*
 * Number of try_improving_generation iterations to use
 * Highly affects performance, but is really good
 */
#define IMPROVING_ITERATIONS 200

/* The percentage of top individuals to keep, where 1 is 100% and 0.1 is 10% */
#define TOP_PERCENT 0.20

/*
 * The percentage of bits that will mutate, where 1 is 100% and 0.1 is 10%
 * The current implementation can flip back already flipped bits, so 100% is not a guarantee.
 */
#define MUTATION_PERCENT 0.01

/*
 * The percentage of bits that will mutate when a random individual is created,
 * where 1 is 100% and 0.1 is 10%
 * The current implementation can flip back already flipped bits, so 100% is not a guarantee.
 */
#define INDIVIDUAL_RANDOM_PERCENT 0.1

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

int calculateInhabitantsDesert(const Individual *I, const City *cities, int num_cities)
{
    int inhabitantsDesert = 0;
    int i, j;
    for (i = 0; i < num_cities; i++)
    {
        /* If the city itself has a hospital, it is covered */
        if (isHospital(I, i))
            continue;

        int hasNearbyHospital = 0;
        for (j = 0; j < cities[i].nb_neighbors; j++)
        {
            int neighborIndex = cities[i].neighbors[j];
            if (isHospital(I, neighborIndex))
            {
                hasNearbyHospital = 1;
                break;
            }
        }

        if (!hasNearbyHospital)
        {
            inhabitantsDesert += cities[i].population;
        }
    }
    return inhabitantsDesert;
}

long long int calculateFitness(const Individual *I, const City *cities, int num_cities, int inhabitantsDesert)
{
    /* fitness = TOTAL_INHABITANTS - habitant_desert - 5000 * nb_hopital + 4000 * nb_chru */
    int nb_hopital = 0;
    int nb_chru = 0;
    int i;
    for (i = 0; i < num_cities; i++)
    {
        if (isHospital(I, i))
        {
            nb_hopital++;
            if (cities[i].population > POPULATION_CHRU)
            {
                nb_chru++;
            }
        }
    }

    #if DEBUG >= DEBUG_LVL_VERBOSE
    printf("debug: hospitals=%d\n", nb_hopital);
    #endif

    return TOTAL_INHABITANTS - inhabitantsDesert - 5000 * nb_hopital + 4000 * nb_chru;
}

void setFitness(Individual *I, const City *cities, int num_cities, int inhabitantsDesert)
{
    I->fitness = calculateFitness(I, cities, num_cities, inhabitantsDesert);
}

long long getAverageFitness(const Generation *G)
{
    long long totalFitness = 0;
    int i;
    for (i = 0; i < NB_POPULATION; i++)
    {
        totalFitness += G->individuals[i].fitness;
    }
    return totalFitness / NB_POPULATION;
}

int isHospital(const Individual *I, int index)
{
    int unitIndex = index / BITS_IN_UNIT; /* Get the unit index in the hospitals array */
    int bitIndex = index % BITS_IN_UNIT;  /* Get the bit index in the unit */

    /* Check if the bit is 1 */
    return (I->hospitals[unitIndex] >> bitIndex) & 1;
}

void crossoverChild(const Individual *A, const Individual *B, Individual *result)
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

void onepointChild(const Individual *A, const Individual *B, Individual *result)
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

void twopointChild(const Individual *A, const Individual *B, Individual *result)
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
    /* TODO: Test this function */
}

void randomIndividual(Individual *I, const City *cities, int num_cities)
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

void randomGeneration(Generation *G, const City *cities, int num_cities)
{
    int i;
    for (i = 0; i < NB_POPULATION; i++)
    {
        randomIndividual(&G->individuals[i], cities, num_cities); /* Fills the generation with random individuals */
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

void sortIndividuals(Generation *G)
{
    qsort(G->individuals, NB_POPULATION, sizeof(Individual), compareIndividuals);
}

void mutate(Individual *I, const City *cities, int num_cities)
{
    int i;
    int iterations = HOSPITALS_ARRAY_SIZE * MUTATION_PERCENT;
    for (i = 0; i < iterations; i++)
    {
        int city_index = rand() % num_cities;
        int unit_index = city_index / BITS_IN_UNIT;
        int bit_index = city_index % BITS_IN_UNIT;
        /* Toggle the hospital bit */
        I->hospitals[unit_index] = reverse_bit(I->hospitals[unit_index], bit_index);
    }
}

void nextGeneration(Generation *G, const City *cities, int num_cities)
{
    /* Sort the individuals by fitness */
    sortIndividuals(G);
    int i;

    #if DEBUG >= DEBUG_LVL_NORMAL
    printf("Fitness Top 1: %lld\n", G->individuals[0].fitness);
    printf("Fitness Top 50: %lld\n", G->individuals[49].fitness);
    #endif

    /* Keep the top x% of the individuals and reproduce them */
    int nonTopIndex = (int)(NB_POPULATION * TOP_PERCENT);
    /* Example: (0,1), (1,2), (2,3), ..., (15,16), (16,0) */
    for (i = 0; i < nonTopIndex; i++)
    {
        /* Reproduce the top individuals and replace x% of the population */
        reproduce(&G->individuals[i],
                  &G->individuals[(i + 1) % nonTopIndex], /* The last iteration will be [0] */
                  REPRODUCTION_ALGORITHM,
                  &G->individuals[nonTopIndex + i],
                  cities,
                  num_cities);
    }

    /* Randomly fill the rest of the generation */
    for (i = nonTopIndex * 2; i < NB_POPULATION; i++)
    {
        randomIndividual(&G->individuals[i], cities, num_cities);
    }

    /* Mutate all non-top x% individuals */
    for (i = nonTopIndex; i < NB_POPULATION; i++)
    {
        mutate(&G->individuals[i], cities, num_cities);
    }

    /* Try improving the top 1 individual */
    try_improving_individual(&G->individuals[0], cities, num_cities, IMPROVING_ITERATIONS);

    /* Finally, calculate and update the fitness for all individuals */
    for (i = 0; i < NB_POPULATION; i++) {
        int inhabitantsDesert = calculateInhabitantsDesert(&G->individuals[i], cities, num_cities);
        setFitness(&G->individuals[i], cities, num_cities, inhabitantsDesert);
    }

    /* TODO: Test this function */
}

void reproduce(const Individual *parentA, const Individual *parentB, ReproduceMethod method, Individual *result, const City *cities, int num_cities)
{
    switch (method)
    {
        case CROSSOVER:
        {
            crossoverChild(parentA, parentB, result);
            break;
        }
        case ONEPOINT:
        {
            onepointChild(parentA, parentB, result);
            break;
        }
        case TWOPOINT:
        {
            twopointChild(parentA, parentB, result);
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
        int inhabitantsDesert = calculateInhabitantsDesert(I, cities, num_cities);
        long long new_fitness = calculateFitness(I, cities, num_cities, inhabitantsDesert);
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
