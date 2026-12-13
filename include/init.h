#ifndef _INIT_H
#define _INIT_H


#define N 500
#define Frame_Number 1400

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>


_Complex double *initialize(double *x, double dx, double x0, double sigma, double k0, double xmin);
void normalize(_Complex double *psi, double dx);
double *Potential(double *x,double x1,double delta);
#endif