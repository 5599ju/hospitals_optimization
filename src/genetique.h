#ifndef __GENETIQUE__
#define __GENETIQUE__

#define NB_POPULATION 50
#define TOP_PERCENT 25
#define MUTATION_PERCENT 0.01

#define NB_VILLE 34437
#define HOSPITALS_ARRAY_SIZE NB_VILLE/8+1

typedef struct
{
    int fitness;
    unsigned char hospitals[HOSPITALS_ARRAY_SIZE];
} Individual;

typedef struct
{
    Individual individuals[NB_POPULATION];
} Generation;

/**
 * Calculate the given Indiviual's fitness and set it in their fitness value.
 */
void setFitness(Individual *I);

/**
 * Checks if a hospital is in the city identified with the given index.
 * Return 0 if there isn't and 1 if there is.
 */
int isHospital(int index);

/**
 * Creates a new random individual.
 */
Individual randomIndividual();

/**
 * Creates a new individual based on the parents
 */
Individual reproduce(Individual parentA, Individual parentB);

/**
 * Creates a generation with random individuals. Used for generation 0.
 */
Generation randomGeneration();

/**
 * Create the next generation based on the individuals of the generation given.
 */
Generation nextGeneration(Generation *G);

#endif