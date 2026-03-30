#include <stdio.h>
#include <MLV/MLV_all.h>
#include "interface.h"

/*Convert lon and lat into (x, y) pixels*/
int convert_x(double lon){
    return (int)((lon - MIN_LON) / (MAX_LON - MIN_LON) * WINDOW_WIDTH);
}

int convert_y(double lat){
    return WINDOW_HEIGHT - (int)((lat - MIN_LAT) / (MAX_LAT - MIN_LAT) * WINDOW_HEIGHT);
}

/*
Examples:
communes[i].x = convert_x(communes[i].lon);
communes[i].y = convert_y(communes[i].lat);
*/

void create_window(){
    MLV_create_window("Répartition des hôpitaux en France métropolitaine hors Corse", "Hôpitaux", WINDOW_WIDTH, WINDOW_HEIGHT);
    MLV_clear_window(MLV_COLOR_SLATE_GREY);
    MLV_actualise_window();
}


void draw_city(int x, int y){
    MLV_draw_circle(x, y, RADIUS_CITY, MLV_COLOR_RED);
}


void draw_hospital(int x, int y){
    MLV_draw_filled_circle(x, y, RADIUS_HOSPITAL, MLV_rgba(0, 255, 0, 100));
}


void draw_chru(int x, int y){
    MLV_draw_filled_circle(x, y, RADIUS_HOSPITAL, MLV_rgba(0, 0, 255, 100));
}


/*
void draw_map(Commune *communes, Individu ind, int n){
    for(int i = 0; i < n; i++){
        int x = communes[i].x;
        int y = communes[i].y;

        draw_city(x, y);

        s'il y a un hôpital
        if(ind.genes[i] == 1){
            if(communes[i].population >= 80000){
                draw_chru(x, y);
            } else {
                draw_hospital(x, y);
            }
        }
    }
}
*/