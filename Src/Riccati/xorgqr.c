/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xorgqr.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xorgqr.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : int m
 *                int n
 *                int k
 *                double A_data[]
 *                const int A_size[2]
 *                int lda
 *                const double tau_data[]
 * Return Type  : void
 */
void xorgqr(int m, int n, int k, double A_data[], const int A_size[2], int lda,
            const double tau_data[])
{
  double b_A_data[64];
  double y_data[8];
  int c_ia;
  int i;
  int j;
  if (n >= 1) {
    int ia;
    int itau;
    for (j = k; j < n; j++) {
      ia = j * lda;
      if (m - 1 >= 0) {
        memset(&A_data[ia], 0, (unsigned int)m * sizeof(double));
      }
      A_data[ia + j] = 1.0;
    }
    itau = k - 1;
    ia = (signed char)A_size[1];
    if (ia - 1 >= 0) {
      memset(&y_data[0], 0, (unsigned int)ia * sizeof(double));
    }
    for (i = k; i >= 1; i--) {
      int b_ia;
      int b_loop_ub;
      int iaii;
      int loop_ub;
      iaii = (i + (i - 1) * lda) - 1;
      if (i < n) {
        int jA;
        int lastc;
        int lastv;
        loop_ub = A_size[0] * A_size[1];
        A_data[iaii] = 1.0;
        jA = (iaii + lda) + 1;
        if (tau_data[itau] != 0.0) {
          bool exitg2;
          lastv = m - i;
          ia = (iaii + m) - i;
          while ((lastv + 1 > 0) && (A_data[ia] == 0.0)) {
            lastv--;
            ia--;
          }
          lastc = (n - i) - 1;
          exitg2 = false;
          while ((!exitg2) && (lastc + 1 > 0)) {
            int exitg1;
            ia = jA + lastc * lda;
            b_ia = ia;
            do {
              exitg1 = 0;
              if (b_ia <= ia + lastv) {
                if (A_data[b_ia - 1] != 0.0) {
                  exitg1 = 1;
                } else {
                  b_ia++;
                }
              } else {
                lastc--;
                exitg1 = 2;
              }
            } while (exitg1 == 0);
            if (exitg1 == 1) {
              exitg2 = true;
            }
          }
        } else {
          lastv = -1;
          lastc = -1;
        }
        if (lastv + 1 > 0) {
          double c;
          if (lastc + 1 != 0) {
            if (lastc >= 0) {
              memset(&y_data[0], 0, (unsigned int)(lastc + 1) * sizeof(double));
            }
            ia = 0;
            b_ia = jA + lda * lastc;
            for (j = jA; lda < 0 ? j >= b_ia : j <= b_ia; j += lda) {
              c = 0.0;
              b_loop_ub = j + lastv;
              for (c_ia = j; c_ia <= b_loop_ub; c_ia++) {
                c += A_data[c_ia - 1] * A_data[(iaii + c_ia) - j];
              }
              y_data[ia] += c;
              ia++;
            }
          }
          b_ia = A_size[0];
          b_loop_ub = A_size[1];
          if (loop_ub - 1 >= 0) {
            memcpy(&b_A_data[0], &A_data[0],
                   (unsigned int)loop_ub * sizeof(double));
          }
          if (!(-tau_data[itau] == 0.0)) {
            for (j = 0; j <= lastc; j++) {
              c = y_data[j];
              if (c != 0.0) {
                c *= -tau_data[itau];
                ia = lastv + jA;
                for (c_ia = jA; c_ia <= ia; c_ia++) {
                  b_A_data[c_ia - 1] += b_A_data[(iaii + c_ia) - jA] * c;
                }
              }
              jA += lda;
            }
          }
          for (j = 0; j < b_loop_ub; j++) {
            for (c_ia = 0; c_ia < b_ia; c_ia++) {
              ia = b_ia * j;
              A_data[c_ia + ia] = b_A_data[c_ia + ia];
            }
          }
        }
      }
      if (i < m) {
        b_ia = iaii + 2;
        b_loop_ub = A_size[0];
        loop_ub = A_size[1];
        ia = A_size[0] * A_size[1];
        if (ia - 1 >= 0) {
          memcpy(&b_A_data[0], &A_data[0], (unsigned int)ia * sizeof(double));
        }
        ia = ((iaii + m) - i) + 1;
        for (j = b_ia; j <= ia; j++) {
          b_A_data[j - 1] *= -tau_data[itau];
        }
        for (j = 0; j < loop_ub; j++) {
          for (c_ia = 0; c_ia < b_loop_ub; c_ia++) {
            ia = b_loop_ub * j;
            A_data[c_ia + ia] = b_A_data[c_ia + ia];
          }
        }
      }
      A_data[iaii] = 1.0 - tau_data[itau];
      ia = (unsigned char)(i - 1);
      for (j = 0; j < ia; j++) {
        A_data[iaii - 1] = 0.0;
      }
      itau--;
    }
  }
}

/*
 * File trailer for xorgqr.c
 *
 * [EOF]
 */
