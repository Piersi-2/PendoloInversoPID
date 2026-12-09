/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xzungqr.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xzungqr.h"
#include "rt_nonfinite.h"
#include "xzlarf.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : int m
 *                int n
 *                int k
 *                double A[16]
 *                int ia0
 *                const double tau[3]
 *                int itau0
 * Return Type  : void
 */
void xzungqr(int m, int n, int k, double A[16], int ia0, const double tau[3],
             int itau0)
{
  int i;
  int j;
  if (n >= 1) {
    double work[4];
    int ia;
    int itau;
    for (j = k; j < n; j++) {
      ia = (ia0 + (j << 2)) - 1;
      if (m - 1 >= 0) {
        memset(&A[ia], 0, (unsigned int)m * sizeof(double));
      }
      A[ia + j] = 1.0;
    }
    itau = (itau0 + k) - 2;
    work[0] = 0.0;
    work[1] = 0.0;
    work[2] = 0.0;
    work[3] = 0.0;
    for (i = k; i >= 1; i--) {
      int iaii;
      iaii = ((ia0 + i) + ((i - 1) << 2)) - 2;
      if (i < n) {
        A[iaii] = 1.0;
        xzlarf((m - i) + 1, n - i, iaii + 1, tau[itau], A, iaii + 5, work);
      }
      if (i < m) {
        int b_i;
        ia = iaii + 2;
        b_i = (iaii + m) - i;
        for (j = ia; j <= b_i + 1; j++) {
          A[j - 1] *= -tau[itau];
        }
      }
      A[iaii] = 1.0 - tau[itau];
      ia = (unsigned char)(i - 1);
      for (j = 0; j < ia; j++) {
        A[(iaii - j) - 1] = 0.0;
      }
      itau--;
    }
  }
}

/*
 * File trailer for xzungqr.c
 *
 * [EOF]
 */
