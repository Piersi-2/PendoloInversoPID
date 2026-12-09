/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xgeqrf.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xgeqrf.h"
#include "rt_nonfinite.h"
#include "xzlarf.h"
#include "xzlarfg.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : double A_data[]
 *                const int A_size[2]
 *                double tau_data[]
 * Return Type  : int
 */
int xgeqrf(double A_data[], const int A_size[2], double tau_data[])
{
  double b_A_data[64];
  double work_data[8];
  double atmp;
  int b_i;
  int i;
  int i1;
  int m;
  int minmn;
  int n;
  int tau_size;
  int u0;
  m = A_size[0];
  n = A_size[1];
  u0 = A_size[0];
  tau_size = A_size[1];
  if (u0 <= tau_size) {
    tau_size = u0;
  }
  minmn = A_size[1];
  if (u0 <= minmn) {
    minmn = u0;
  }
  if (tau_size - 1 >= 0) {
    memset(&tau_data[0], 0, (unsigned int)tau_size * sizeof(double));
  }
  if ((A_size[0] != 0) && (A_size[1] != 0) && (minmn >= 1)) {
    if (n - 1 >= 0) {
      memset(&work_data[0], 0, (unsigned int)n * sizeof(double));
    }
    for (i = 0; i < minmn; i++) {
      int ii;
      int mmi;
      ii = i * m + i;
      mmi = m - i;
      if (i + 1 < m) {
        u0 = m * n;
        atmp = A_data[ii];
        if (u0 - 1 >= 0) {
          memcpy(&b_A_data[0], &A_data[0], (unsigned int)u0 * sizeof(double));
        }
        tau_data[i] = c_xzlarfg(mmi, &atmp, b_A_data, ii + 2);
        for (b_i = 0; b_i < n; b_i++) {
          for (i1 = 0; i1 < m; i1++) {
            u0 = m * b_i;
            A_data[i1 + u0] = b_A_data[i1 + u0];
          }
        }
        A_data[ii] = atmp;
      } else {
        tau_data[i] = 0.0;
      }
      if (i + 1 < n) {
        u0 = m * n;
        atmp = A_data[ii];
        A_data[ii] = 1.0;
        if (u0 - 1 >= 0) {
          memcpy(&b_A_data[0], &A_data[0], (unsigned int)u0 * sizeof(double));
        }
        b_xzlarf(mmi, (n - i) - 1, ii + 1, tau_data[i], b_A_data, (ii + m) + 1,
                 m, work_data);
        for (b_i = 0; b_i < n; b_i++) {
          for (i1 = 0; i1 < m; i1++) {
            u0 = m * b_i;
            A_data[i1 + u0] = b_A_data[i1 + u0];
          }
        }
        A_data[ii] = atmp;
      }
    }
  }
  return tau_size;
}

/*
 * File trailer for xgeqrf.c
 *
 * [EOF]
 */
