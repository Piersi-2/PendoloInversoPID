/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xgerc.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xgerc.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : int m
 *                int n
 *                double alpha1
 *                const double x[4]
 *                int iy0
 *                double A[16]
 *                int ia0
 * Return Type  : void
 */
void xgerc(int m, int n, double alpha1, const double x[4], int iy0,
           double A[16], int ia0)
{
  int ijA;
  int j;
  if (!(alpha1 == 0.0)) {
    int i;
    int jA;
    jA = ia0;
    i = (unsigned char)n;
    for (j = 0; j < i; j++) {
      double temp;
      temp = A[(iy0 + j) - 1];
      if (temp != 0.0) {
        int i1;
        temp *= alpha1;
        i1 = m + jA;
        for (ijA = jA; ijA < i1; ijA++) {
          A[ijA - 1] += x[ijA - jA] * temp;
        }
      }
      jA += 4;
    }
  }
}

/*
 * File trailer for xgerc.c
 *
 * [EOF]
 */
