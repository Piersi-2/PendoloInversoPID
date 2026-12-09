/*
 * sdre_matrices.h
 *
 * Parametrizzazione SDC del pendolo: A(theta), B(theta).
 * Equivalente C del blocco Simulink "Pendolo/Matrici Sdre".
 *
 * Convenzioni:
 *  - stato x = [dtheta; theta]
 *  - array in ordine COLUMN-MAJOR (come MATLAB / MATLAB Coder):
 *      A[4] = {a11, a21, a12, a22}
 *      B[2] = {b11, b21}
 */

#ifndef SDRE_MATRICES_H
#define SDRE_MATRICES_H

void sdre_matrices(double theta, double A[4], double B[2]);

#endif /* SDRE_MATRICES_H */
