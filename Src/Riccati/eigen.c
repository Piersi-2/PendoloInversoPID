/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: eigen.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "eigen.h"
#include "eig.h"
#include "mrdivide_helper.h"
#include "rt_nonfinite.h"
#include "schur.h"
#include "sort.h"
#include <string.h>

/* Function Definitions */
/*
 * Metodo autovalori
 *
 * Arguments    : double R
 *                const double Q[4]
 *                const double B[2]
 *                const double A[4]
 *                double K[2]
 * Return Type  : void
 */
void eigen(double R, const double Q[4], const double B[2], const double A[4],
           double K[2])
{
  creal_T T_ord[16];
  creal_T V_T[16];
  creal_T b_U[16];
  double T_schur[16];
  double U[16];
  double b_A[16];
  double ord_lambda[4];
  double B_idx_0;
  double B_idx_1;
  int iidx[4];
  int T_ord_re_tmp;
  int i;
  int i2;
  int re_tmp;
  B_idx_0 = -(B[0] / R);
  B_idx_1 = -(B[1] / R);
  b_A[0] = A[0];
  b_A[8] = B_idx_0 * B[0];
  b_A[2] = -Q[0];
  b_A[10] = -A[0];
  b_A[1] = A[1];
  b_A[9] = B_idx_1 * B[0];
  b_A[3] = -Q[1];
  b_A[11] = -A[2];
  b_A[4] = A[2];
  b_A[12] = B_idx_0 * B[1];
  b_A[6] = -Q[2];
  b_A[14] = -A[1];
  b_A[5] = A[3];
  b_A[13] = B_idx_1 * B[1];
  b_A[7] = -Q[3];
  b_A[15] = -A[3];
  schur(b_A, U, T_schur);
  /*  Invece di fare eig(H), facciamo eig() sulla matrice di Schur (T_schur). */
  /*  Produce autovettori perfetti. Poi li riportiamo allo spazio di H. */
  eig(T_schur, V_T, T_ord);
  /*  Categorizzazione netta: evita i salti numerici di Simulink */
  if (T_ord[0].re < 0.0) {
    ord_lambda[0] = -1.0;
  } else if (T_ord[0].re > 0.0) {
    ord_lambda[0] = 1.0;
  } else {
    ord_lambda[0] = 0.0;
    /*  Gestisce il caso t=0 perfettamente */
  }
  /*  Categorizzazione netta: evita i salti numerici di Simulink */
  if (T_ord[5].re < 0.0) {
    ord_lambda[1] = -1.0;
  } else if (T_ord[5].re > 0.0) {
    ord_lambda[1] = 1.0;
  } else {
    ord_lambda[1] = 0.0;
    /*  Gestisce il caso t=0 perfettamente */
  }
  /*  Categorizzazione netta: evita i salti numerici di Simulink */
  if (T_ord[10].re < 0.0) {
    ord_lambda[2] = -1.0;
  } else if (T_ord[10].re > 0.0) {
    ord_lambda[2] = 1.0;
  } else {
    ord_lambda[2] = 0.0;
    /*  Gestisce il caso t=0 perfettamente */
  }
  /*  Categorizzazione netta: evita i salti numerici di Simulink */
  if (T_ord[15].re < 0.0) {
    ord_lambda[3] = -1.0;
  } else if (T_ord[15].re > 0.0) {
    ord_lambda[3] = 1.0;
  } else {
    ord_lambda[3] = 0.0;
    /*  Gestisce il caso t=0 perfettamente */
  }
  /*  Ordine 'descend' spinge i -1 (stabili) in fondo (ultime n posizioni) */
  sort(ord_lambda, iidx);
  for (i = 0; i < 16; i++) {
    T_ord[i].re = U[i];
    T_ord[i].im = 0.0;
  }
  for (i = 0; i < 4; i++) {
    double d;
    double d1;
    double d2;
    double d3;
    double d4;
    double d5;
    double d6;
    double d7;
    int i1;
    i1 = i << 2;
    d = 0.0;
    d1 = 0.0;
    d2 = 0.0;
    d3 = 0.0;
    d4 = 0.0;
    d5 = 0.0;
    d6 = 0.0;
    d7 = 0.0;
    for (i2 = 0; i2 < 4; i2++) {
      double im;
      double re;
      re_tmp = i2 + i1;
      re = V_T[re_tmp].re;
      im = V_T[re_tmp].im;
      T_ord_re_tmp = i2 << 2;
      B_idx_0 = T_ord[T_ord_re_tmp].re;
      B_idx_1 = T_ord[T_ord_re_tmp].im;
      d += B_idx_0 * re - B_idx_1 * im;
      d1 += B_idx_0 * im + B_idx_1 * re;
      B_idx_0 = T_ord[T_ord_re_tmp + 1].re;
      B_idx_1 = T_ord[T_ord_re_tmp + 1].im;
      d2 += B_idx_0 * re - B_idx_1 * im;
      d3 += B_idx_0 * im + B_idx_1 * re;
      B_idx_0 = T_ord[T_ord_re_tmp + 2].re;
      B_idx_1 = T_ord[T_ord_re_tmp + 2].im;
      d4 += B_idx_0 * re - B_idx_1 * im;
      d5 += B_idx_0 * im + B_idx_1 * re;
      B_idx_0 = T_ord[T_ord_re_tmp + 3].re;
      B_idx_1 = T_ord[T_ord_re_tmp + 3].im;
      d6 += B_idx_0 * re - B_idx_1 * im;
      d7 += B_idx_0 * im + B_idx_1 * re;
    }
    b_U[i1 + 3].im = d7;
    b_U[i1 + 3].re = d6;
    b_U[i1 + 2].im = d5;
    b_U[i1 + 2].re = d4;
    b_U[i1 + 1].im = d3;
    b_U[i1 + 1].re = d2;
    b_U[i1].im = d1;
    b_U[i1].re = d;
  }
  for (i = 0; i < 4; i++) {
    re_tmp = (iidx[i] - 1) << 2;
    T_ord_re_tmp = i << 2;
    T_ord[T_ord_re_tmp] = b_U[re_tmp];
    T_ord[T_ord_re_tmp + 1] = b_U[re_tmp + 1];
    T_ord[T_ord_re_tmp + 2] = b_U[re_tmp + 2];
    T_ord[T_ord_re_tmp + 3] = b_U[re_tmp + 3];
  }
  creal_T b_T_ord[4];
  creal_T c_T_ord[4];
  creal_T lambda[4];
  /*  Estrazione dei blocchi per l'equazione di Riccati */
  /*  Lasciamo che MATLAB gestisca la divisione in campo complesso */
  B_idx_0 = -(1.0 / R);
  b_T_ord[0] = T_ord[10];
  c_T_ord[0] = T_ord[8];
  b_T_ord[1] = T_ord[11];
  c_T_ord[1] = T_ord[9];
  b_T_ord[2] = T_ord[14];
  c_T_ord[2] = T_ord[12];
  b_T_ord[3] = T_ord[15];
  c_T_ord[3] = T_ord[13];
  b_mrdiv(b_T_ord, c_T_ord, lambda);
  memset(&K[0], 0, sizeof(double) << 1);
  B_idx_1 = B_idx_0 * B[0];
  B_idx_0 *= B[1];
  K[0] = (K[0] + B_idx_1 * lambda[0].re) + B_idx_0 * lambda[1].re;
  K[1] = (K[1] + B_idx_1 * lambda[2].re) + B_idx_0 * lambda[3].re;
}

/*
 * File trailer for eigen.c
 *
 * [EOF]
 */
