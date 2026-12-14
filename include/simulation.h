#ifndef _SIMULATION_H
#define _SIMULATION_H

#include "matrix.h"

//Initializing arrays
double *Space(int Nx, double dx, int xmin);
_Complex double *initialize(double *x,double x0, double sigma, double k0,int Nx);
void normalize(_Complex double *psi, double dx, int Nx);
double *Potential(double Vm, double *x,double x1,double delta, int Nx);
_Complex double **Hamiltonian(double dx, double *V, int size);

//Output
void solver(_Complex double* psi, _Complex double** H, double dt, double* x, FILE *file, int N, int Nt);
void write(FILE *file, _Complex double* psi, double *x, int N);



#endif