#include "../include/matrix.h"

complex double **CreateMatrix(int i)
{
    complex double **Matrix = (complex double**)malloc(i * (sizeof(complex double *)));
    if (Matrix == NULL)
    {
        printf("Matrix Allocation Error");
        exit(1);
    }
    for (int k = 0; k < i; k++)
    {
        Matrix[k] = (complex double*)malloc(i * sizeof(complex double));
        if (Matrix[k] == NULL)
        {
            printf("Matrix Allocation Error");
            exit(1);
        }
        for (int j = 0;j<i; j++)
        {
            Matrix[k][j] = 0;
        }
    }
    return Matrix;
}

void free_Matrix(complex double **_Memory, int l)
{
    for (int i = 0; i < l; i++)
    {
        free(_Memory[i]);
    }
    free(_Memory);
}


complex double *CreateVector(int i)
{
    complex double *Vector = (complex double*)malloc(i*(sizeof(complex double)));
    if (Vector == NULL)
    {
        printf("Matrix Allocation Error");
        exit(1);
    }

    for (int j = 0;j<i; j++)
        {
            Vector[j] =0;
        }

    return Vector;
}

complex double **identity(int size)
{
    int k = 0;
    complex double **Matrix = CreateMatrix(size);

    for(k = 0; k < size; k++)
    {
        for(int l = 0; l < size; l++)
        {
            Matrix[k][l] = 0;
            if (k == l)
            {
                Matrix[k][k] = 1;
            }
        }
    }
    return Matrix;
}


_Complex double **Hamiltonian(double dx,double*V, int size)
{
    complex double **H = CreateMatrix(size);
    double alpha = 1.0/2*dx*dx;

    for (int i = 0; i<size; i++)
    {
        H[i][i] = 2*alpha+V[i];
        if (i != 0)
        {
            H[i-1][i] = -alpha;
            H[i][i-1] = -alpha;
        }

        if (!isfinite(V[i]))
            printf("NaN in potential at index %d, x = %d\n", i, i);
    }
    return H;
}

_Complex double *Matrix_Vector_Multiply(complex double **M,complex double *x, int size)
{
    _Complex double *Result = CreateVector(size);
    _Complex double Sum = 0;

    for (int i = 0; i < size; i++)
    {
        Sum = 0 ;
        for (int j = 0; j < size; j++)
        {
            Sum += M[i][j] * x[j];  
        }
        Result[i] = Sum;
    }
    return Result;
}

void Matrix_Sum(_Complex double **M1,_Complex double **M2, int size, _Complex double **Result)
{
    for (int i = 0; i< size; i++)
    {
        for ( int j = 0; j< size; j++)
        {
            Result[i][j] = M1[i][j] + M2[i][j];
        }
    }
}



