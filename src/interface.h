#ifndef __INTERFACE_H
#define __INTERFACE_H


#define WINDOW_WIDTH (MLV_get_desktop_width()*0.7)
#define WINDOW_HEIGHT (MLV_get_desktop_height()*0.7)
#define OFFSET_X 50
#define OFFSET_Y 50
#define RADIUS_CITY 1
#define RADIUS_HOSPITAL 10
#define RADIUS_CHRU 15
#define MIN_LAT 41.0
#define MAX_LAT 51.5
#define MIN_LON -5.5 
#define MAX_LON 9.5 

int convert_x(double lon);

int convert_y(double lat);

void create_window();

void clear_window();

void draw_city(int x, int y);

void draw_all_cities(City *cities, int n);

void draw_hospital(int x, int y);

void draw_chru(int x, int y);

void description(int nb_hospitals, 
    int nb_chru, 
    int desert_pop,
    int desert_city, 
    int fitness);

void render(City *cities, int n_cities, Hospital *hospitals, int n_hospitals, CHRU *chrus, int n_chrus, int nb_hospitals, int nb_chru, int desert_pop, int desert_city, int fitness);

void close_window();

#endif