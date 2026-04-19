#include <stdio.h>
#include <MLV/MLV_all.h>
#include "interface.h"

MLV_Font* font = MLV_load_font("data/D-DIN.ttf", 24);

/*Convert lon and lat into (x, y) pixels*/
int convert_x(double lon)
{
    return (int)((lon - MIN_LON) / (MAX_LON - MIN_LON) * WINDOW_WIDTH);
}

int convert_y(double lat)
{
    return WINDOW_HEIGHT - (int)((lat - MIN_LAT) / (MAX_LAT - MIN_LAT) * WINDOW_HEIGHT);
}


void create_window()
{
    MLV_create_window("Répartition des hôpitaux en France métropolitaine hors Corse", "Hôpitaux", WINDOW_WIDTH, WINDOW_HEIGHT);
    MLV_clear_window(MLV_COLOR_SLATE_GREY);
    MLV_actualise_window();
}

void clear_window()
{
    MLV_clear_window(MLV_COLOR_SLATE_GREY);
    MLV_draw_filled_rectangle(WINDOW_WIDTH - 260, 0, 260, WINDOW_HEIGHT, MLV_COLOR_WHITE);
}

void draw_city(int x, int y)
{
    MLV_draw_circle(x, y, RADIUS_CITY, MLV_COLOR_RED);
}

void draw_all_cities(City *cities, int n)
{
    for(int i = 0; i < n; i++){
        draw_city(cities[i].x, cities[i].y);
    }
}

void draw_hospital(int x, int y)
{
    MLV_draw_filled_circle(x, y, RADIUS_HOSPITAL, MLV_rgba(0, 255, 0, 100));
}


void draw_chru(int x, int y)
{
    MLV_draw_filled_circle(x, y, RADIUS_CHRU, MLV_rgba(0, 0, 255, 100));
}


void description(int nb_hospitals, int nb_chru, int desert_pop, int desert_city, int fitness)
{
    char buffer[256];
    int x = WINDOW_WIDTH - 240;
    int y = 50;

    sprintf(buffer, "%d Hopitaux", nb_hospitals);
    MLV_draw_text_with_font(x, y, buffer, font, MLV_COLOR_BLACK);

    sprintf(buffer, "%d C.H.R.U.", nb_chru);
    MLV_draw_text_with_font(x, y + 30, buffer, font, MLV_COLOR_BLACK);

    sprintf(buffer, "%d Habitants éloignés", desert_pop);
    MLV_draw_text_with_font(x, y + 60, buffer, font, MLV_COLOR_BLACK);

    sprintf(buffer, "%d villes éloignées", desert_city);
    MLV_draw_text_with_font(x, y + 90, buffer, font, MLV_COLOR_BLACK);

    sprintf(buffer, "FITNESS %d", fitness);
    MLV_draw_text_with_font(x, y + 120, buffer, font, MLV_COLOR_BLACK);
    MLV_actualise_window();
}

void render(City *cities, int n, int nb_hop, int nb_chru, int desert_pop, int desert_city, int fitness)
{
    clear_window();
    draw_all_cities(cities, n);
    description(nb_hop, nb_chru, desert_pop, desert_city, fitness);
    MLV_actualise_window();
}


void close_window()
{
    MLV_free_font(font);
    MLV_free_window();
}