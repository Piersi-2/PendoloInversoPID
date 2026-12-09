/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: kron.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "kron.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : const double A_data[]
 *                const int A_size[2]
 *                const double B_data[]
 *                const int B_size[2]
 *                double K_data[]
 *                int K_size[2]
 * Return Type  : void
 */
void kron(const double A_data[], const int A_size[2], const double B_data[],
          const int B_size[2], double K_data[], int K_size[2])
{
  int b_j1;
  int i1;
  int i2;
  int j2;
  int kidx;
  int ma;
  int mb;
  int na;
  int nb;
  ma = A_size[0];
  na = A_size[1];
  mb = B_size[0];
  nb = B_size[1];
  K_size[0] = A_size[0] * B_size[0];
  K_size[1] = A_size[1] * B_size[1];
  kidx = -1;
  for (b_j1 = 0; b_j1 < na; b_j1++) {
    for (j2 = 0; j2 < nb; j2++) {
      for (i1 = 0; i1 < ma; i1++) {
        for (i2 = 0; i2 < mb; i2++) {
          K_data[(kidx + i2) + 1] =
              A_data[i1 + A_size[0] * b_j1] * B_data[i2 + B_size[0] * j2];
        }
        if (mb - 1 >= 0) {
          kidx += mb;
        }
      }
    }
  }
}

/*
 * File trailer for kron.c
 *
 * [EOF]
 */
