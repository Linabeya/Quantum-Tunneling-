#include "../include/init.h"
#include "../include/update.h"
#include "../include/matrix.h"
#include <complex.h>
#include <stdlib.h>



int main()
{
    const double xmin = -100;
    const double xmax = 100;
    const double dx = (xmax - xmin)/N;

    const double dt = 2;

    //Initial wavefunction parameters
    int x0 = -20;
    double sigma = 8;
    double k0 = 4;

    //Potential barrier parameters
    double x1 = 40;
    double delta = 10;

    //Arrays
    double x[N];

    printf("%lf",dx);



    double complex *psi = initialize(x,dx,x0,sigma,k0,xmin); //initializes a gaussian distribution
    double *V = Potential(x, x1, delta); 
    normalize(psi, dx);
    complex double **H = Hamiltonian(dx,V, N);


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



    for (int j = 0; j < N; j++) 
    {
        fprintf(file2, "%.8f %.8f\n", x[j], V[j]);
        //printf("%lf",V[j]);
    }


    
    solver(psi, H, dt, x, file);
    free_Matrix(H, N);
    free(V);

    fclose(file);
    fclose(file2);
    system("gnuplot \"./data/plot.gp\"");

    free(psi);

    return 0;
}


