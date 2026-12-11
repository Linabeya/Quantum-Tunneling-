#include "../include/init.h"

int main()
{
    const double xmin = -100;
    const double xmax = 100;
    const double dx = (xmax - xmin)/N;

    //Initial wavefunction parameters
    int x0 = -60;
    double sigma = 5;
    double k0 = 2;

    //Potential barrier parameters
    double x1 = 40;
    double delta = 10;

    //Arrays
    double x[N];
    double V[N]; //potential
    double complex psi[N];

    initialize(x,psi,dx,x0,sigma,k0,xmin); //initializes a gaussian distribution
    normalize(psi, dx);
    potential(V, x, x1, delta);

    FILE *file = fopen("./data/wavepacket.dat", "w");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    for (int j = 0; j < N; j++) {
        double density = pow(cabs(psi[j]), 2);
        fprintf(file, "%.8f %.12f %.8f\n", x[j], density, V[j]);
    }

    fclose(file);
    system("gnuplot \"./data/plot.gp\"");
    return 0;
}


