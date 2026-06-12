#ifndef __INTERFACE_H
#define __INTERFACE_H

#include "parsing.h"

#define WINDOW_WIDTH (int)(MLV_get_desktop_width()*0.7)
#define WINDOW_HEIGHT (int)(MLV_get_desktop_height()*0.8)
#define PANEL_LENGTH (int)(WINDOW_WIDTH * 0.3)
#define OFFSET_Y (int)(WINDOW_HEIGHT*0.05)

/* min/max of longitude and latitude extracted from the csv file */
#define MIN_LAT 42.356
#define MAX_LAT 51.073
#define MIN_LON -5.085
#define MAX_LON 8.186


/* Radius of the circles representing each location */
#define RADIUS_CITY 1
#define RADIUS_HOSPITAL 5
#define RADIUS_CHRU 10
#define MAX_RADIUS RADIUS_CHRU /* for normalization */

#define NB_INHABITANTS 65141355
#define NB_CITIES 34437

/**
 * Stores the state of hospital for a city
 * (whether the city has an hospital, CHRU, or nothing).
 */
typedef enum {
    NOTHING,
    HOSPITAL,
    CHRU
} CityHospitalState;

/**
 * Convert lon and lat into (x, y) coordinates in pixels
 * Normalize lon and lat and scale to the window size
 * MIN_LON <-> 0 and MAX_LON <-> WINDOW_WIDTH - PANEL_LENGTH
 * MIN_LAT <-> WINDOW_HEIGHT and MAX_LAT <-> 0
 */
int convert_x(double lon);

int convert_y(double lat);

/**
 * Initialize window and load font
 */
void create_window();

/**
 * Clear the screen and redraw the right panel
 */
void clear_window();

/**
 * Draw circles that represent cities, hospitals and CHRUs
 */
void draw_city(int x, int y);

void draw_hospital(int x, int y);

void draw_chru(int x, int y);

/** 
 * Draw all cities by converting geographic coordinates (lon, lat) to pixel coordinates for each city 
 */ 
void draw_all_cities(City *cities, int n);

/** 
 * Draw all hospitals and CHRUs, skips cities with NOTHING * Draw HOSPITAL as blue circles and CHRU as red circles 
 */ 
void draw_all_hospitals(CityHospitalState *cities_with_hospital, City *cities, int num_cities);

/**
 * Display statistics description of the current solution
 */
void description(int nb_hospitals, 
    int nb_chru, 
    int desert_pop, 
    int desert_city, 
    int generation,
    int fitness, 
    int population, 
    long mean_fitness);

/**
 * Main function that renders the entire interface
 */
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
    CityHospitalState *cities_with_hospital);

/**
 * Pauses the program and window until the window is clicked
 */
void wait_mouse();

/**
 * Free resources and close window
 */
void close_window();

#endif