#include "../include/init.h"

_Complex double *initialize(double *x, double dx, double x0, double sigma, double k0, double xmin)
{
    complex double *psi = (complex double*)malloc(N*(sizeof(complex double)));
    if (psi == NULL)
    {
        printf("Matrix Allocation Error");
        exit(1);
    }

    int j = 0;

    x[0] = xmin;
    for (j = 0; j < N; j++)
    {
        x[j] = x[0]+j*dx;
        
        double diff = x[j]-x0;
        double envelope = exp(-(diff*diff)/(4*sigma*sigma));
        psi[j] = envelope*cexp(I*k0*x[j]);
    }
    return psi;
}

void normalize(complex double *psi,double dx)
{
    double norm = 0.0;
    double weight = 0.0;
    int j = 0;

    for (j = 0; j < N; j++) {
        if (j == 0 || j == N-1) {
            weight = 0.5;
        } 
        else {
            weight = 1.0;
        }
        double module = cabs(psi[j]);
        double density = module*module;

        norm += weight * density * dx;
    }
    for (int j = 0; j < N; j++) {
        psi[j] /= sqrt(norm);
    }
}

double *Potential(double *x,double x1,double delta)
{
    double *V = (double*)malloc(N*(sizeof(double)));
    if (V == NULL)
    {
        printf("V Allocation Error");
        exit(1);
    }
    for (int i = 0; i<N; i++)
    {
        if (x[i]> x1-delta/2 && x[i]<x1+delta/2)
        {
            V[i] = 0.15;
        }
        else 
        {
            V[i] = 0;
        }
    }
    return V;
}
