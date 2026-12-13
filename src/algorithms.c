#include "../include/algorithms.h"
#include "../include/matrix.h"

void Crank_Nicholson(_Complex double **M1,_Complex double **M2,_Complex double **H, double dt)
{
    _Complex double **Id = identity(N);
    _Complex double **Temp1 = CreateMatrix(N);
    _Complex double **Temp2 = CreateMatrix(N);

    for (int i = 0; i< N; i++)
    {
        for (int j = 0; j <  N; j++)
        {
            Temp1[i][j] = (I*dt/2)*H[i][j];
            Temp2[i][j] = -(I*dt/2)*H[i][j];
        }
    }

    Matrix_Sum(Id, Temp1, N, M1);
    Matrix_Sum(Id, Temp2, N, M2);

    free_Matrix(Temp1,N);
    free_Matrix(Temp2,N);
    free_Matrix(Id, N);

}

void Thomas_Algorithm(_Complex double **M, _Complex double *X,  _Complex double *Y, int size)
{
    //Where MX=Y, solves for X
    _Complex double *c = CreateVector(size-1);
    _Complex double *d = CreateVector(size);

    c[0] = M[0][1]/M[0][0];
    d[0] = Y[0]/M[0][0];

    if (cabs(M[0][0]) == 0.0)
    {
        free(c);
        free(d);
        printf("Error in thomas algorithm");
    }
    for (int i = 1; i < size - 1; i++)
    {
        c[i] = M[i][i+1] /
               (M[i][i] - M[i][i-1] * c[i-1]);

        d[i] = (Y[i] - M[i][i-1] * d[i-1]) /
               (M[i][i] - M[i][i-1] * c[i-1]);
    }
    d[size-1] = (Y[size-1] - M[size-1][size-2] * d[size-2]) /
            (M[size-1][size-1] - M[size-1][size-2] * c[size-2]);
    
    X[size-1] = d[size-1];
    for (int i = size-2; i >= 0; i--)
    {
        X[i] = d[i] - c[i] * X[i+1];
    }
    free(c);
    free(d);
}

