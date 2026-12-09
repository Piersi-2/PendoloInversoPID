/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: qr.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "qr.h"
#include "rt_nonfinite.h"
#include "xgeqrf.h"
#include "xorgqr.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const double A_data[]
 *                const int A_size[2]
 *                double Q_data[]
 *                int Q_size[2]
 *                double R_data[]
 *                int R_size[2]
 * Return Type  : void
 */
void qr(const double A_data[], const int A_size[2], double Q_data[],
        int Q_size[2], double R_data[], int R_size[2])
{
  double b_A_data[16];
  double tau_data[4];
  int b_j;
  int i;
  int j;
  int m;
  int n;
  m = A_size[0] - 1;
  n = A_size[1];
  Q_size[0] = A_size[0];
  Q_size[1] = A_size[0];
  R_size[0] = A_size[0];
  R_size[1] = A_size[1];
  if (A_size[0] > A_size[1]) {
    int Q_data_tmp;
    for (j = 0; j < n; j++) {
      Q_data_tmp = A_size[0] * j;
      memcpy(&Q_data[Q_data_tmp], &A_data[Q_data_tmp],
             (unsigned int)(m + 1) * sizeof(double));
    }
    Q_data_tmp = A_size[1] + 1;
    for (j = Q_data_tmp; j <= m + 1; j++) {
      for (i = 0; i <= m; i++) {
        Q_data[i + Q_size[0] * (j - 1)] = 0.0;
      }
    }
    xgeqrf(Q_data, Q_size, tau_data);
    for (b_j = 0; b_j < n; b_j++) {
      for (i = 0; i <= b_j; i++) {
        R_data[i + R_size[0] * b_j] = Q_data[i + Q_size[0] * b_j];
      }
      Q_data_tmp = b_j + 2;
      for (j = Q_data_tmp; j <= m + 1; j++) {
        R_data[(j + R_size[0] * b_j) - 1] = 0.0;
      }
    }
    xorgqr(A_size[0], A_size[0], A_size[1], Q_data, Q_size, A_size[0],
           tau_data);
  } else {
    int Q_data_tmp;
    Q_data_tmp = A_size[0] * A_size[1];
    if (Q_data_tmp - 1 >= 0) {
      memcpy(&b_A_data[0], &A_data[0],
             (unsigned int)Q_data_tmp * sizeof(double));
    }
    xgeqrf(b_A_data, A_size, tau_data);
    for (j = 0; j <= m; j++) {
      for (i = 0; i <= j; i++) {
        R_data[i + R_size[0] * j] = b_A_data[i + A_size[0] * j];
      }
      if (j + 2 <= m + 1) {
        R_data[R_size[0] * j + 1] = 0.0;
      }
    }
    Q_data_tmp = A_size[0] + 1;
    for (j = Q_data_tmp; j <= n; j++) {
      for (i = 0; i <= m; i++) {
        R_data[i + R_size[0] * (j - 1)] = b_A_data[i + A_size[0] * (j - 1)];
      }
    }
    xorgqr(A_size[0], A_size[0], A_size[0], b_A_data, A_size, A_size[0],
           tau_data);
    for (j = 0; j <= m; j++) {
      for (i = 0; i <= m; i++) {
        Q_data[i + Q_size[0] * j] = b_A_data[i + A_size[0] * j];
      }
    }
  }
}

/*
 * File trailer for qr.c
 *
 * [EOF]
 */
