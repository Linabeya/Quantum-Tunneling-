#ifndef _INIT_H
#define _INIT_H


#define N 10000

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

void initialize(double *x,complex double *psi, double dx, double x0, double sigma, double k0, double xmin);
void normalize(complex double *psi, double dx);
void potential(double *V, double *x, double x1, double delta);

#endif