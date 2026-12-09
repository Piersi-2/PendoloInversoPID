/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xzunghr.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xzunghr.h"
#include "rt_nonfinite.h"
#include "xzungqr.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : int ilo
 *                int ihi
 *                double A[16]
 *                const double tau[3]
 * Return Type  : void
 */
void xzunghr(int ilo, int ihi, double A[16], const double tau[3])
{
  int a;
  int b_i;
  int i;
  int ia;
  int j;
  int nh;
  nh = ihi - ilo;
  a = ilo + 1;
  for (j = ihi; j >= a; j--) {
    ia = (j - 1) << 2;
    i = (unsigned char)(j - 1);
    memset(&A[ia], 0, (unsigned int)i * sizeof(double));
    i = j + 1;
    for (b_i = i; b_i <= ihi; b_i++) {
      int i1;
      i1 = ia + b_i;
      A[i1 - 1] = A[i1 - 5];
    }
    i = ihi + 1;
    if (i <= 4) {
      memset(&A[(i + ia) + -1], 0,
             (unsigned int)(((ia - i) - ia) + 5) * sizeof(double));
    }
  }
  i = (unsigned char)ilo;
  for (b_i = 0; b_i < i; b_i++) {
    ia = b_i << 2;
    A[ia] = 0.0;
    A[ia + 1] = 0.0;
    A[ia + 2] = 0.0;
    A[ia + 3] = 0.0;
    A[ia + b_i] = 1.0;
  }
  i = ihi + 1;
  for (b_i = i; b_i < 5; b_i++) {
    ia = (b_i - 1) << 2;
    A[ia] = 0.0;
    A[ia + 1] = 0.0;
    A[ia + 2] = 0.0;
    A[ia + 3] = 0.0;
    A[(ia + b_i) - 1] = 1.0;
  }
  xzungqr(nh, nh, nh, A, (ilo + (ilo << 2)) + 1, tau, ilo);
}

/*
 * File trailer for xzunghr.c
 *
 * [EOF]
 */
