#include <stdio.h>
#include <stdlib.h>

#include "parsing.h"
#include "interface.h"

#define MAX_CITIES 35000

int main(){

    City cities[MAX_CITIES];
    int num_cities;

    parse_csv("data/communes-france-metropole-2025.csv", cities, &num_cities);

    create_window();
    render(cities, num_cities, 3002, 6, 10979192, 5232, 39176163, 50, 0);
    close_window();

    return 0;
}