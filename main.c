#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1000

void initialize(double *x,complex double *psi, double dx, double x0, double sigma, double k0);

int main()
{
    const double xmin = -100;
    const double xmax = 100;
    
    const double dx = (xmax - xmin)/N;

    double x0 = 50;
    double sigma = 5;
    double k0 = 2;
    double norm = 0.0;
    double weight = 0;

    double x[N];
    double complex psi[N];

    initialize(x,psi,dx,x0,sigma,k0);

    

    for (int j = 0; j < N; j++) {
        double module = cabs(psi[j]);
        double density = module*module;
        if (j == 0 || j == N-1) {
            weight = 0.5;
        } 
        else {
            weight = 1.0;
        }
        norm += weight * density * dx;
    }

    for (int j = 0; j < N; j++) {
        psi[j] /= sqrt(norm);
    }

    FILE *file = fopen("wavepacket.dat", "w");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    for (int j = 0; j < N; j++) {
        double density = pow(cabs(psi[j]), 2);
        fprintf(file, "%.8f %.12f\n", x[j], density);
    }

    
}


void initialize(double *x,complex double *psi, double dx, double x0, double sigma, double k0)
{
    int j = 0;

    x[0] = 0;
    for (j = 0; j < N; j++)
    {
        x[j] = x[0]+j*dx;

        double diff = x[j]-x0;
        double envelope = exp(-(diff*diff)/(4*sigma*sigma));


        psi[j] = envelope*cexp(I*k0*x[j]);
    }
}

