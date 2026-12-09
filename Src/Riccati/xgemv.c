/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xgemv.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xgemv.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : int n
 *                const double x[12]
 *                double beta1
 *                double y[16]
 *                int iy0
 * Return Type  : void
 */
void xgemv(int n, const double x[12], double beta1, double y[16], int iy0)
{
  int i;
  int ia;
  int iac;
  int iyend;
  iyend = iy0 + 3;
  if (beta1 != 1.0) {
    if (beta1 == 0.0) {
      if (iy0 <= iyend) {
        memset(&y[iy0 + -1], 0,
               (unsigned int)((iyend - iy0) + 1) * sizeof(double));
      }
    } else {
      for (iac = iy0; iac <= iyend; iac++) {
        y[iac - 1] *= beta1;
      }
    }
  }
  iyend = 8;
  i = ((n - 1) << 2) + 1;
  for (iac = 1; iac <= i; iac += 4) {
    int i1;
    i1 = iac + 3;
    for (ia = iac; ia <= i1; ia++) {
      int i2;
      i2 = ((iy0 + ia) - iac) - 1;
      y[i2] += y[ia - 1] * x[iyend];
    }
    iyend++;
  }
}

/*
 * File trailer for xgemv.c
 *
 * [EOF]
 */
