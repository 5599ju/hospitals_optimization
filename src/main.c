#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "parsing.h"
#include "interface.h"
#include "genetique.h"

#define MAX_CITIES 50000


int main(){

    srand(time(NULL));

    City cities[MAX_CITIES];
    int num_cities;

    parse_csv("data/communes-france-metropole-2025.csv", cities, &num_cities);

    if(num_cities == 0){
        printf("Erreur parsing\n");
        return 1;
    }

    for(int i = 0; i < num_cities; i++){
        cities[i].x = convert_x(cities[i].coordinates.lon);
        cities[i].y = convert_y(cities[i].coordinates.lat);
    }

    Generation G;
    randomGeneration(&G, cities, num_cities);

    for(int i = 0; i < NB_POPULATION; i++){
        setFitness(&G.individuals[i], cities, num_cities);
    }

    create_window();

    for(int gen = 0; gen < 50; gen++){
        sortIndividuals(&G);
        int bestFitness = G.individuals[0].fitness;
        int avgFitness = getAverageFitness(&G);

        render(cities, num_cities,
               0, 0, 0, 0,
               bestFitness);
        printf("Generation %d | Fitness max = %d | Moyenne = %d\n",
               gen, bestFitness, avgFitness);
        MLV_wait_milliseconds(200);
        nextGeneration(&G, cities, num_cities);
    }

    MLV_wait_seconds(5);
    close_window();

    return 0;
}