#include "../include/config.h"
#include <stdio.h>

int read_config(const char *filename, Config *cfg)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        perror("Error opening configuration file");
        return EXIT_FAILURE;
    }

    char line[256];
    char key[64];

    while (fgets(line, sizeof(line), file))
    {
        // Ignore comments and empty lines
        if (line[0] == '#' || line[0] == '\n')
            continue;

        if (sscanf(line, " %63[^= ] = %63s", key, line) != 2)
            continue;

        if (strcmp(key, "NX") == 0)
            cfg->NX = atoi(line);

        else if (strcmp(key, "NT") == 0)
            cfg->NT = atoi(line);

        else if (strcmp(key, "XMIN") == 0)
            cfg->XMIN = atoi(line);

        else if (strcmp(key, "XMAX") == 0)
            cfg->XMAX = atoi(line);

        else if (strcmp(key, "DT") == 0)
            cfg->DT = atof(line);

        else if (strcmp(key, "X0") == 0)
            cfg->X0 = atof(line);

        else if (strcmp(key, "SIGMA") == 0)
            cfg->SIGMA = atof(line);

        else if (strcmp(key, "K0") == 0)
            cfg->K0 = atof(line);

        else if (strcmp(key, "V0") == 0)
            cfg->V0 = atof(line);

        else if (strcmp(key, "X1") == 0)
            cfg->X1 = atoi(line);
        
        else if (strcmp(key, "DELTA") == 0)
            cfg->DELTA = atoi(line);
        else if (strcmp(key, "GIF") == 0)
            cfg->gif = atoi(line);
    }

    fclose(file);
    return EXIT_SUCCESS;
}