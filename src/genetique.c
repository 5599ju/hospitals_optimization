#include <stdlib.h>
#include <string.h>
#include "genetique.h"
#include "parsing.h"

/* The reproduction algorithm to use (from enum ReproduceMethod) */
#define REPRODUCTION_ALGORITHM CROSSOVER

int calculateFitness(const Individual *I, const City *cities, int num_cities)
{
    /* fitness = 65141355 − habitant_desert − 5000 × nb_hopital + 4000 × nb_chru */
    int nb_hopital = 0;
    int nb_chru = 0;
    int habitant_desert = 0;
    int i;
    for (i = 0; i < num_cities; i++)
    {
        if (isHospital(I, i))
        {
            nb_hopital++;
            if (cities[i].population > 100000)
            {
                nb_chru++;
            }
        }
    }

    /* TODO: set habitant_desert */
    return 65141355 - habitant_desert - 5000 * nb_hopital + 4000 * nb_chru;
}

void setFitness(Individual *I, const City *cities, int num_cities)
{
    I->fitness = calculateFitness(I, cities, num_cities);
}

int getAverageFitness(const Generation *G)
{
    int totalFitness = 0;
    int i;
    for (i = 0; i < NB_POPULATION; i++)
    {
        totalFitness += G->individuals[i].fitness;
    }
    return totalFitness / NB_POPULATION;
}

int isHospital(const Individual *I, int index)
{
    int charIndex = index / BITS_IN_CHAR; /* Get the char index in the hospitals array */
    int bitIndex = index % BITS_IN_CHAR;  /* Get the bit index in the char */

    /* Check if the bit is 1 */
    return (I->hospitals[charIndex] >> bitIndex) & 1;
}

void crossoverChild(const Individual *A, const Individual *B, Individual *result)
{
    int i;
    char random; /* Random 8 bits. Not used as a char in the code. */

    /* Fill the hospitals array */
    for (i = 0; i < HOSPITALS_ARRAY_SIZE; i++)
    {
        random = (char)rand(); /* Get a random value (rand() output is truncated) */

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

    /* Copy the first cutoffIndex chars */
    memcpy(result->hospitals, first->hospitals, cutoffIndex);
    /* Copy the last chars */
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
     * to an actual char count.
     */
    int charCount = HOSPITALS_ARRAY_SIZE;
    int fromPart1 = rand() % charCount;
    int fromPart2 = rand() % charCount;
    int fromPart3 = rand() % charCount;
    int total = fromPart1 + fromPart2 + fromPart3;
    fromPart1 = (fromPart1 / total) * charCount;
    fromPart2 = (fromPart2 / total) * charCount;
    fromPart3 = charCount - (fromPart1 + fromPart2);
    /* fromPart* variables now contain the exact amount of char in each part */

    /* Copy the first part */
    memcpy(result->hospitals, first->hospitals, fromPart1);
    /* Copy the second part (middle) */
    memcpy(result->hospitals + fromPart1,
           middle->hospitals + fromPart1,
           fromPart2);
    /* Copy the third part */
    memcpy(result->hospitals + fromPart1 + fromPart2,
           first->hospitals + charCount - fromPart3,
           fromPart3);
    /* TODO: Test this function */
}

void randomIndividual(Individual *I, const City *cities, int num_cities)
{
    int i;
    char random;
    for (i = 0; i < HOSPITALS_ARRAY_SIZE; i++)
    {
        random = (char)rand();    /* Get a random value (rand() output is truncated) */
        I->hospitals[i] = random; /* Assign the value to the new Individual. */
    }
    /* TODO: Test this function */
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
    Individual *individualA = (Individual *)a;
    Individual *individualB = (Individual *)b;

    /* Sort in descending order of fitness */
    return individualB->fitness - individualA->fitness;
}

void sortIndividuals(Generation *G)
{
    qsort(G->individuals, NB_POPULATION, sizeof(Individual), compareIndividuals);
}

void mutate(Individual *I, const City *cities, int num_cities)
{
    int i;
    char random;
    for (i = 0; i < HOSPITALS_ARRAY_SIZE; i++)
    {
        random = (char)rand(); /* Get a random value*/

        /* With a MUTATION_PERCENT chance, flip the bits of the char */
        if ((rand() % 100) / 100 < MUTATION_PERCENT)
        {
            /* ^= is a XOR */
            I->hospitals[i] ^= random; /* Flip the bits where "random" has bits to 1 */
        }
    }
}

void nextGeneration(Generation *G, const City *cities, int num_cities)
{
    /* Sort the individuals by fitness */
    sortIndividuals(G);
    int i;
    /* keep the top x% of the individuals and reproduce them */
    for (i = 0; i < NB_POPULATION / TOP_PERCENT - 1; i++)
    {
        /* reproduce the top individuals and replace x% of the population */
        reproduce(&G->individuals[i],
                  &G->individuals[i + 1],
                  REPRODUCTION_ALGORITHM,
                  &G->individuals[NB_POPULATION / TOP_PERCENT + i],
                  cities,
                  num_cities);
    }
    for (i = NB_POPULATION / TOP_PERCENT; i < NB_POPULATION; i++)
    {
        /* randomly fill the rest of the generation */
        randomIndividual(&G->individuals[i], cities, num_cities);
    }

    for (i = 0; i < NB_POPULATION / TOP_PERCENT - 1; i++)
    {
        mutate(&G->individuals[i], cities, num_cities);
        setFitness(&G->individuals[i], cities, num_cities);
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
