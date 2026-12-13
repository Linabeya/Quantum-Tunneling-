#ifndef _MATRIX_H
#define _MATRIX_H

#include "init.h"
#include <complex.h>

_Complex double **CreateMatrix(int i);
void free_Matrix(_Complex double **_Memory, int l);
_Complex double *CreateVector(int i);
_Complex double** identity(int i);

_Complex double *Matrix_Vector_Multiply(_Complex double **M, _Complex double *x, int size);
void Matrix_Sum(_Complex double **M1,_Complex double **M2, int size, _Complex double **Result);

_Complex double **Hamiltonian(double dx, double *V, int size);

#endif