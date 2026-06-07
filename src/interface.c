#include <stdio.h>
#include <MLV/MLV_all.h>
#include "interface.h"
#include "parsing.h"

MLV_Font* font = NULL;

int convert_x(double lon)
{
    int width = WINDOW_WIDTH - PANEL_LENGTH; /* to leave space on the right panel */
    return MAX_RADIUS + (int)((lon - MIN_LON) * (width - 2*MAX_RADIUS) / (MAX_LON - MIN_LON)); 
}

int convert_y(double lat)
{
    return MAX_RADIUS + (int)((MAX_LAT - lat) * (WINDOW_HEIGHT - 2*MAX_RADIUS) / (MAX_LAT - MIN_LAT)); /* (MAX_LAT - lat) as latitude increases upward for the north, but in screen coordinate y increases downward*/
}


void create_window()
{
    MLV_create_window("Répartition des hôpitaux en France métropolitaine hors Corse", "Hôpitaux", WINDOW_WIDTH, WINDOW_HEIGHT);
    font = MLV_load_font("data/D-DIN.ttf", 24);
    MLV_clear_window(MLV_COLOR_SLATE_GREY);
    MLV_actualise_window();
}

void clear_window()
{
    MLV_clear_window(MLV_COLOR_SLATE_GREY);
    MLV_draw_filled_rectangle(WINDOW_WIDTH - PANEL_LENGTH, 0, PANEL_LENGTH, WINDOW_HEIGHT, MLV_COLOR_WHITE);
}

void draw_city(int x, int y)
{
    MLV_draw_filled_circle(x, y, RADIUS_CITY, MLV_COLOR_GREEN);
}

void draw_all_cities(City *cities, int num_cities)
{
    int i;
    for(i = 0; i < num_cities; i++)
    {
        int x = convert_x(cities[i].coordinates.lon);
        int y = convert_y(cities[i].coordinates.lat);
        draw_city(x, y);
    }
}

void draw_all_hospitals(CityHospitalState *cities_with_hospital, City *cities, int num_cities)
{
    int i;
    for(i = 0; i < num_cities; i++)
    {
        /* Skip non-hospitals */
        if (cities_with_hospital[i] == NOTHING)
        {
            continue;
        }

        int x = convert_x(cities[i].coordinates.lon);
        int y = convert_y(cities[i].coordinates.lat);
        if (cities_with_hospital[i] == HOSPITAL)
        {
            draw_hospital(x, y);
        }
        else
        {
            draw_chru(x, y);
        }
    }
}

void draw_hospital(int x, int y)
{
    MLV_draw_filled_circle(x, y, RADIUS_HOSPITAL, MLV_rgba(255, 0, 0, 100));
}


void draw_chru(int x, int y)
{
    MLV_draw_filled_circle(x, y, RADIUS_CHRU, MLV_rgba(0, 0, 255, 100));
}


void description(int nb_hospitals, 
    int nb_chru, 
    int desert_pop, 
    int desert_city,
    int generation,
    int fitness,
    int population, 
    long mean_fitness)
    {

    char buffer[256];
    int x = WINDOW_WIDTH - PANEL_LENGTH + WINDOW_WIDTH * 0.02;
    int y = WINDOW_HEIGHT * 0.1;

    /* Calculate the percent of desert population and desert cities */
    double desert_pop_percent = 100.0 * (double)desert_pop / (double)NB_INHABITANTS;
    double desert_city_percent = 100.0 * (double)desert_city / (double)NB_CITIES;

    snprintf(buffer, sizeof(buffer), "%d  Hopitaux", nb_hospitals);
    MLV_draw_text_with_font(x, y, buffer, font, MLV_COLOR_BLACK);

    snprintf(buffer, sizeof(buffer), "%d  C.H.R.U.", nb_chru);
    MLV_draw_text_with_font(x, y + OFFSET_Y, buffer, font, MLV_COLOR_BLACK);

    snprintf(buffer, sizeof(buffer), "%d  Habitants éloignés", desert_pop);
    MLV_draw_text_with_font(x, y + OFFSET_Y * 3, buffer, font, MLV_COLOR_BLACK);

    snprintf(buffer, sizeof(buffer), "%.2f %%  De la pop en désert médical", desert_pop_percent);
    MLV_draw_text_with_font(x, y + OFFSET_Y * 4, buffer, font, MLV_COLOR_BLACK);

    snprintf(buffer, sizeof(buffer), "%d  Villes éloignées", desert_city);
    MLV_draw_text_with_font(x, y + OFFSET_Y * 6, buffer, font, MLV_COLOR_BLACK);

    snprintf(buffer, sizeof(buffer), "%.2f %%  De communes éloignées", desert_city_percent);
    MLV_draw_text_with_font(x, y + OFFSET_Y * 7, buffer, font, MLV_COLOR_BLACK);

    snprintf(buffer, sizeof(buffer), "Génération: %d", generation);
    MLV_draw_text_with_font(x, y + OFFSET_Y * 9, buffer, font, MLV_COLOR_BLACK);

    snprintf(buffer, sizeof(buffer), "FITNESS: %d", fitness);
    MLV_draw_text_with_font(x, y + OFFSET_Y * 10, buffer, font, MLV_COLOR_BLACK);

    snprintf(buffer, sizeof(buffer), "Taille population:  %d", population);
    MLV_draw_text_with_font(x, y + OFFSET_Y * 11, buffer, font, MLV_COLOR_BLACK);

    snprintf(buffer, sizeof(buffer), "Fitness moyenne:  %ld", mean_fitness);
    MLV_draw_text_with_font(x, y + OFFSET_Y * 12, buffer, font, MLV_COLOR_BLACK);

    MLV_actualise_window();
}


void render(City *cities, 
    int num_cities,
    int nb_hop, 
    int nb_chru, 
    int desert_pop, 
    int desert_city, 
    int generation,
    int fitness,
    int population, 
    long mean_fitness,
    CityHospitalState *cities_with_hospital)
{
    clear_window();
    draw_all_cities(cities, num_cities);
    draw_all_hospitals(cities_with_hospital, cities, num_cities);
    description(nb_hop, nb_chru, desert_pop, desert_city, generation, fitness, population, mean_fitness);
    MLV_actualise_window();
}

void wait_mouse()
{
    MLV_wait_mouse(NULL, NULL);
}


void close_window()
{
    MLV_free_font(font);
    MLV_free_window();
}