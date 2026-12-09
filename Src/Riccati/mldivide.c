/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: mldivide.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "mldivide.h"
#include "qrsolve.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const double A_data[]
 *                const int A_size[2]
 *                const double B_data[]
 *                int B_size
 *                double Y_data[]
 * Return Type  : int
 */
int mldivide(const double A_data[], const int A_size[2], const double B_data[],
             int B_size, double Y_data[])
{
  double b_A_data[64];
  int Y_size;
  int ijA;
  int j;
  int k;
  if ((A_size[0] == 0) || (A_size[1] == 0) || (B_size == 0)) {
    int yk;
    yk = A_size[1];
    Y_size = A_size[1];
    if (yk - 1 >= 0) {
      memset(&Y_data[0], 0, (unsigned int)yk * sizeof(double));
    }
  } else if (A_size[0] == A_size[1]) {
    double temp;
    int LDA;
    int jA;
    int n;
    int u0;
    int yk;
    signed char ipiv_data[8];
    Y_size = B_size;
    memcpy(&Y_data[0], &B_data[0], (unsigned int)B_size * sizeof(double));
    yk = A_size[0];
    n = A_size[1];
    if (yk <= n) {
      n = yk;
    }
    if (B_size <= n) {
      n = B_size;
    }
    LDA = A_size[0];
    yk = A_size[0] * A_size[1];
    memcpy(&b_A_data[0], &A_data[0], (unsigned int)yk * sizeof(double));
    ipiv_data[0] = 1;
    yk = 1;
    for (k = 2; k <= n; k++) {
      yk++;
      ipiv_data[k - 1] = (signed char)yk;
    }
    u0 = n - 1;
    if (u0 > n) {
      u0 = n;
    }
    for (j = 0; j < u0; j++) {
      int b;
      int jp1j;
      int mmj;
      int temp_tmp;
      mmj = n - j;
      b = j * (LDA + 1);
      jp1j = b + 2;
      if (mmj - 1 < 0) {
        yk = -1;
      } else {
        yk = 0;
        if (mmj - 1 > 0) {
          temp = fabs(b_A_data[b]);
          for (k = 2; k <= mmj; k++) {
            double s;
            s = fabs(b_A_data[(b + k) - 1]);
            if (s > temp) {
              yk = k - 1;
              temp = s;
            }
          }
        }
      }
      if (b_A_data[b + yk] != 0.0) {
        if (yk != 0) {
          jA = j + yk;
          ipiv_data[j] = (signed char)(jA + 1);
          for (k = 0; k < n; k++) {
            yk = k * LDA;
            temp_tmp = j + yk;
            temp = b_A_data[temp_tmp];
            yk += jA;
            b_A_data[temp_tmp] = b_A_data[yk];
            b_A_data[yk] = temp;
          }
        }
        yk = b + mmj;
        for (k = jp1j; k <= yk; k++) {
          b_A_data[k - 1] /= b_A_data[b];
        }
      }
      yk = b + LDA;
      jA = yk;
      for (k = 0; k <= mmj - 2; k++) {
        temp = b_A_data[yk + k * LDA];
        if (temp != 0.0) {
          temp_tmp = jA + 2;
          jp1j = mmj + jA;
          for (ijA = temp_tmp; ijA <= jp1j; ijA++) {
            b_A_data[ijA - 1] += b_A_data[((b + ijA) - jA) - 1] * -temp;
          }
        }
        jA += LDA;
      }
    }
    for (k = 0; k <= n - 2; k++) {
      signed char i;
      i = ipiv_data[k];
      if (i != k + 1) {
        temp = Y_data[k];
        Y_data[k] = Y_data[i - 1];
        Y_data[i - 1] = temp;
      }
    }
    for (k = 0; k < n; k++) {
      yk = LDA * k;
      if (Y_data[k] != 0.0) {
        jA = k + 2;
        for (ijA = jA; ijA <= n; ijA++) {
          Y_data[ijA - 1] -= Y_data[k] * b_A_data[(ijA + yk) - 1];
        }
      }
    }
    for (k = n; k >= 1; k--) {
      yk = LDA * (k - 1);
      temp = Y_data[k - 1];
      if (temp != 0.0) {
        Y_data[k - 1] = temp / b_A_data[(k + yk) - 1];
        for (ijA = 0; ijA <= k - 2; ijA++) {
          Y_data[ijA] -= Y_data[k - 1] * b_A_data[ijA + yk];
        }
      }
    }
  } else {
    Y_size = qrsolve(A_data, A_size, B_data, B_size, Y_data);
  }
  return Y_size;
}

/*
 * File trailer for mldivide.c
 *
 * [EOF]
 */
