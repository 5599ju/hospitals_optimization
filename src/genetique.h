#ifndef __GENETIQUE__
#define __GENETIQUE__

#include <stdint.h>
#include "parsing.h"

/* --- CONFIGURATION --- */
#define NB_POPULATION 200

/* --- CODE --- */

#define NB_VILLE 34437
/* CHAR_BIT should be 8, sizeof(char) should be 1 */
#define BITS_IN_UNIT 8 /* Number of bits in our unit (uint8_t) */
#define HOSPITALS_ARRAY_SIZE (NB_VILLE / BITS_IN_UNIT + 1) /* 4304 + 1 char */

typedef struct
{
    long long fitness;
    uint8_t hospitals[HOSPITALS_ARRAY_SIZE]; /* Array of 'units' */
} Individual;

typedef struct
{
    Individual individuals[NB_POPULATION];
} Generation;

typedef struct
{
    Individual *individual;
    int hospitals;
    int chrus;
    int desert_population;
    int desert_cities;
} TopIndividualStats;

typedef enum ReproduceMethod
{
    CROSSOVER,
    ONEPOINT,
    TWOPOINT
} ReproduceMethod;

/**
 * Initializes the first generation by making the passed generation filled with
 * random individuals.
 * Then, computes and updates the individuals' fitness.
 */
void initialize_generation(Generation *G, City *cities, int num_cities);

/**
 * Calculate the fitness of an individual, based on the cities and their population.
 * The number of inhabitants in medical desert must be passed as well.
 * Return the fitness value.
 * ---
 * If hospitals is not NULL, affects it the count of hospitals.
 * If chrus is not NULL, affects it the count of CHRUs.
 */
long long calculate_fitness(const Individual *I, const City *cities, int num_cities, int desert_population, int *hospitals, int *chrus);

/**
 * Calculate the given Indiviual's fitness and set it in their fitness value.
 */
void update_fitness(Individual *I, const City *cities, int num_cities, int desert_population);

/**
 * Calculate the number of inhabitants in a medical desert for the given individual.
 * A city is in a medical desert if it has no hospital and none of its neighbors have a hospital.
 * Returns the total population of all such cities.
 * ---
 * If desert_cities is not NULL, affects it the count of desert cities calculated.
 */
int calculate_desert_population(const Individual *I, const City *cities, int num_cities, int *desert_cities);

/**
 * Calculate the average fitness of a generation and return it.
 */
long long get_average_fitness(const Generation *G);

/**
 * Checks if a hospital or CHRU is in the city identified with the given index.
 * Return 0 if there isn't and 1 if there is.
 */
int is_hospital(const Individual *I, int index);

/**
 * Says if the passed city population makes it so that the city would host
 * a CHRU instead of an hospital.
 * Return 0 if it would be a simple hospital, and 1 if it would be a CHRU.
 */
int is_chru_by_population(int city_population);

/**
 * Creates a new random individual.
 */
void random_individual(Individual *I, const City *cities, int num_cities);

/**
 * Creates a new individual based on the parents
 */
void reproduce(const Individual *parentA, const Individual *parentB, ReproduceMethod method, Individual *result, const City *cities, int num_cities);

/**
 * Creates a generation with random individuals. Used for generation 0.
 */
void random_generation(Generation *G, const City *cities, int num_cities);

/**
 * Sort the individuals of a generation by their fitness, in descending order.
 */
void sort_individuals(Generation *G);

/**
 * Mutates an individual by randomly flipping bits in their hospitals array.
 */
void mutate(Individual *I, const City *cities, int num_cities);

/**
 * Create the next generation based on the individuals of the generation given.
 * Updates top_individual_stats.
 */
void next_generation(Generation *G, const City *cities, int num_cities, TopIndividualStats *top_individual_stats);

/**
 * Calculates a random child between two Individuals, using the
 * crossover method: each hospital of the child has a 50% chance
 * to copy the value of A or B.
 */
void crossover_child(const Individual *A, const Individual *B, Individual *result);

/**
 * Calculates a random child between two Individuals, using the
 * onepoint method: the hospitals are randomly split in two between A and B.
 * The child will have the first x hospitals from A, then the last hospitals from B
 * (or the other way around).
 */
void onepoint_child(const Individual *A, const Individual *B, Individual *result);

/**
 * Calculates a random child between two Individuals, using the
 * twopoint method: the hospitals are randomly split in three between A and B.
 * The child will have the first x hospitals from A,
 * then the Y following hospitals from B, then the last hospitals from A
 * (or the other way around).
 */
void twopoint_child(const Individual *A, const Individual *B, Individual *result);

/**
 * Reverses the bit at index 'index' for value.
 * Returns the value with the reversed bit.
 */
int reverse_bit(int value, int index);

 	
/**
 * Try to improve an Individual by trying to flip a random hospital bit
 * and keeping the change if it improves fitness.
 * Does this the amount of times specified.
 */
void try_improving_individual(Individual *I, const City *cities, int num_cities, int iterations);

/**
 * Select a parent index using tournament selection.
 * Picks TOURNAMENT_SIZE individuals at random and returns the index of the best one.
 */
int select_parent_index(const Generation *G);

#endif