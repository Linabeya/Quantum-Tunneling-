#include "../include/init.h"

void initialize(double *x,complex double *psi, double dx, double x0, double sigma, double k0, double xmin)
{
    int j = 0;

    x[0] = xmin;
    for (j = 0; j < N; j++)
    {
        x[j] = x[0]+j*dx;

        double diff = x[j]-x0;
        double envelope = exp(-(diff*diff)/(4*sigma*sigma));


        psi[j] = envelope*cexp(I*k0*x[j]);
    }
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

void potential(double *V, double *x, double x1, double delta)
{
    int i = 0;
    for (i = 0; i<N; i++)
    {
        if (x[i]> x1-delta/2 && x[i]<x1+delta/2)
        {
            V[i] = 0.5;
        }
    }
}
