#include "../include/simulation.h"
#include "../include/matrix.h"
#include "../include/config.h"

#include <complex.h>
#include <stdlib.h>



int main()
{       
    Config cfg;
    read_config("./config/simulation.conf", &cfg);

    int Nx = cfg.NX;
    int Nt = cfg.NT;

    const double xmin = cfg.XMIN;
    const double xmax = cfg.XMAX;

    const double dx = (xmax - xmin)/Nx;
    const double dt = cfg.DT;

    //Initial wavefunction parameters
    int x0 = cfg.X0;
    double sigma = cfg.SIGMA;
    double k0 = cfg.K0;

    //Potential barrier parameters
    double Vm = cfg.V0; 
    double x1 = cfg.X1;
    double delta = cfg.DELTA;

    char gif_options[2][50] = {"gnuplot \"./scripts/plot.gp\"","gnuplot \"./scripts/make_gif.gp\""};

    //Arrays
    double *X = Space(Nx, dx, xmin);
    double *V = Potential(Vm, X, x1, delta, Nx); 
    double complex *psi = initialize(X,x0,sigma,k0, Nx); //initializes a gaussian distribution
    normalize(psi, dx, Nx);
    complex double **H = Hamiltonian(dx,V, Nx);



    FILE *file = fopen("./data/wavepacket.dat", "w");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    FILE *file2 = fopen("./data/Potential.dat", "w");
    if (file2 == NULL) {
        perror("fopen");
        return 1;
    }

    for (int j = 0; j < Nx; j++) 
    {
        fprintf(file2, "%.8f %.8f\n", X[j], V[j]);
        //printf("%lf",V[j]);
    }


    
    solver(psi, H, dt, X, file, Nx, Nt);
    free_Matrix(H, Nx);
    free(V);

    fclose(file);
    fclose(file2);
    system(gif_options[cfg.gif]);

    free(psi);

    return 0;
}


