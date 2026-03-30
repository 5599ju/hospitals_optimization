#include <MLV/MLV_all.h>
#include <stdio.h>
#include "genetique.h"
#include "interface.h"
#include "parsing.h"

int main(int argc, char const *argv[])
{
    int x, y;
    create_window();
    draw_city(100, 100);
    draw_hospital(200, 200);
    draw_chru(300, 300);

    MLV_actualise_window();
    MLV_wait_mouse(&x, &y);
    MLV_free_window();
    return 0;
}
