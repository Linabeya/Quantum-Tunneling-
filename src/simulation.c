#include "../include/simulation.h"



_Complex double *initialize(double *x,double x0, double sigma, double k0, int Nx)
{
    complex double *psi = CreateVector(Nx);

    int j = 0;


    for (j = 0; j < Nx; j++)
    {
        double diff = x[j]-x0;
        double envelope = exp(-(diff*diff)/(4*sigma*sigma));
        psi[j] = envelope*cexp(I*k0*x[j]);
    }
    return psi;
}

void normalize(complex double *psi,double dx, int Nx)
{
    double norm = 0.0;
    double weight = 0.0;
    int j = 0;

    for (j = 0; j < Nx; j++) {
        if (j == 0 || j == Nx-1) {
            weight = 0.5;
        } 
        else {
            weight = 1.0;
        }
        double module = cabs(psi[j]);
        double density = module*module;

        norm += weight * density * dx;
    }
    for (int j = 0; j < Nx; j++) {
        psi[j] /= sqrt(norm);
    }
}

double *Space(int Nx, double dx, int xmin)
{
    double *X = (double*)malloc(Nx*(sizeof(double)));
    if (X == NULL)
    {
        printf("X Allocation Error");
        exit(1);
    }
    X[0] = xmin;
    for (int i = 0; i<Nx; i++)
    {
        X[i] = X[0]+i*dx;
    }
    return X;
}

double *Potential(double Vm,double *x,double x1,double delta, int Nx)
{
    double *V = (double*)malloc(Nx*(sizeof(double)));
    if (V == NULL)
    {
        printf("V Allocation Error");
        exit(1);
    }
    for (int i = 0; i<Nx; i++)
    {
        if (x[i]> x1-delta/2 && x[i]<x1+delta/2)
        {
            V[i] = Vm;
        }
        else 
        {
            V[i] = 0;
        }
    }
    return V;
}


void Crank_Nicholson(_Complex double **M1,_Complex double **M2,_Complex double **H, double dt, int N)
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

void write(FILE *file, complex double* psi, double *x, int N)
{
    for (int j = 0; j < N; j++) {
        double density = pow(cabs(psi[j]), 2);
        fprintf(file, "%.8f %.8f\n", x[j], density);
    }
}

void solver(_Complex double* psi, _Complex double** H, double dt, double* x, FILE *file, int N, int Nt)
{  
    _Complex double** M1 = CreateMatrix(N);
    _Complex double** M2 = CreateMatrix(N);

    fprintf(file, "#frame %d\n", 0);
    write(file,psi, x, N);

    Crank_Nicholson(M1, M2, H, dt, N);
    for (int i = 1; i < Nt;i++)
    {
        _Complex double *Temp = Matrix_Vector_Multiply(M2, psi, N);
        Thomas_Algorithm(M1, psi, Temp, N);

        fprintf(file, "\n\n#frame %d\n", i);
        write(file,psi, x, N);

        free(Temp);
    }
    free_Matrix(M1,N);
    free_Matrix(M2, N);

}



