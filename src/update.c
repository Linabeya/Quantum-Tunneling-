#include "../include/update.h"
#include <linux/limits.h>
#include <stdio.h>



void write(FILE *file, complex double* psi, double *x)
{
    for (int j = 0; j < N; j++) {
        double density = pow(cabs(psi[j]), 2);
        fprintf(file, "%.8f %.8f\n", x[j], density);
    }
}

void solver(_Complex double* psi, _Complex double** H, double dt, double* x, FILE *file)
{  
    _Complex double** M1 = CreateMatrix(N);
    _Complex double** M2 = CreateMatrix(N);

    fprintf(file, "#frame %d\n", 0);
    write(file,psi, x);

    Crank_Nicholson(M1, M2, H, dt);
    for (int i = 1; i < Frame_Number;i++)
    {
        _Complex double *Temp = Matrix_Vector_Multiply(M2, psi, N);
        Thomas_Algorithm(M1, psi, Temp, N);

        fprintf(file, "\n\n#frame %d\n", i);
        write(file,psi, x);

        free(Temp);
    }
    free_Matrix(M1,N);
    free_Matrix(M2, N);

}
