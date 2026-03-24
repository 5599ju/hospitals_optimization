#ifndef __GENETIQUE__
#define __GENETIQUE__

#define NB_POPULATION 50
#define TOP_PERCENT 25
#define MUTATION_PERCENT 0.01

typedef struct
{
    float fitness;
    int* hospitals;
    int* chru;
} Individual;

typedef struct
{
    Individual individuals[NB_POPULATION];
} Generation;

/**
 * Calculates the given Indiviual's fitness and sets it in their fitness value.
 */
void setFitness(Individual *I);

/**
 * Creates a new random individual
 */
Individual randomIndividual();

/**
 * Creates a new Individual based on the parents 
 */
Individual reproduce(Individual parentA, Individual parentB);


#endif