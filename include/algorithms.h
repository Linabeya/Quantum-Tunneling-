#ifndef _ALGORITHMS_H
#define _ALGORITHMS_H

#include "init.h"
#include "matrix.h"
#include <complex.h>

void Crank_Nicholson(_Complex double **M1,_Complex double **M2,_Complex double **H, double dt);
void Thomas_Algorithm(_Complex double **M, _Complex double *X,  _Complex double *Y, int size);

#endif