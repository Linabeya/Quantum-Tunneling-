#ifndef CONFIG_H
#define CONFIG_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

typedef struct
{
    int NX;
    int NT;

    int XMIN;
    int XMAX;
    double DT;

    double X0;
    double SIGMA;
    double K0;

    double V0;
    int X1;
    int DELTA;

    int gif;

} Config;

int read_config(const char *filename, Config *cfg);

#endif