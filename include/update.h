#ifndef _UPDATE_H
#define _UPDATE_H

#include "algorithms.h"
#include "init.h"
#include <complex.h>

void solver(_Complex double* psi, _Complex double** H, double dt, double* x, FILE *file);
void write(FILE *file, _Complex double* psi, double *x);



#endif