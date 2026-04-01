#include <MLV/MLV_all.h>
#include <stdio.h>
#include <time.h>
#include "genetique.h"
#include "interface.h"
#include "parsing.h"

int main(int argc, char const *argv[])
{

    /* Set the random seed */
    srand(time(NULL));

    City cities[TOTAL_CITIES];
    int num_cities = 0;
    parse_csv("./data/communes-france-metrople-2025.csv", cities, &num_cities);

    Generation generation;
    randomGeneration(&generation, cities, num_cities);
    sortIndividuals(&generation);
    printf("fitness of first: %d", generation.individuals[0].fitness);

    int x, y;

    MLV_create_window("hopitaux", NULL, 1200, 800);
    MLV_wait_mouse(&x, &y);
    MLV_free_window();
    return 0;
}
