#include <MLV/MLV_all.h>
#include <stdio.h>
#include <time.h>
#include "genetique.h"
#include "interface.h"
#include "parsing.h"

int main(int argc, char const *argv[])
{
    int x, y;

    /* Set the random seed */
    srand(time(NULL));

    MLV_create_window("hopitaux", NULL, 1200, 800);
    MLV_wait_mouse(&x, &y);
    MLV_free_window();
    return 0;
}
