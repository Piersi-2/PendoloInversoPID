/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: qrsolve.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "qrsolve.h"
#include "rt_nonfinite.h"
#include "xnrm2.h"
#include "xzlarf.h"
#include "xzlarfg.h"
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
int qrsolve(const double A_data[], const int A_size[2], const double B_data[],
            int B_size, double Y_data[])
{
  double b_A_data[64];
  double tau_data[8];
  double vn1_data[8];
  double vn2_data[8];
  double work_data[8];
  double tol;
  int A_size_idx_1;
  int Y_size;
  int b_j;
  int j;
  int m;
  int maxmn;
  int minmana;
  int minmn;
  int n;
  int rankA;
  signed char jpvt_data[8];
  m = A_size[0];
  maxmn = A_size[1];
  A_size_idx_1 = A_size[1];
  minmn = A_size[0] * A_size[1];
  if (minmn - 1 >= 0) {
    memcpy(&b_A_data[0], &A_data[0], (unsigned int)minmn * sizeof(double));
  }
  n = A_size[1] - 1;
  minmn = A_size[0];
  minmana = A_size[1];
  if (minmn <= minmana) {
    minmana = minmn;
  }
  if (minmana - 1 >= 0) {
    memset(&tau_data[0], 0, (unsigned int)minmana * sizeof(double));
  }
  if ((A_size[0] == 0) || (A_size[1] == 0)) {
    if (maxmn - 1 >= 0) {
      memset(&jpvt_data[0], 0, (unsigned int)maxmn * sizeof(signed char));
    }
    for (j = 0; j <= n; j++) {
      jpvt_data[j] = (signed char)(j + 1);
    }
  } else {
    memset(&jpvt_data[0], 0, (unsigned int)maxmn * sizeof(signed char));
    for (j = 0; j <= n; j++) {
      jpvt_data[j] = (signed char)(j + 1);
    }
    memset(&work_data[0], 0, (unsigned int)maxmn * sizeof(double));
    memset(&vn1_data[0], 0, (unsigned int)maxmn * sizeof(double));
    memset(&vn2_data[0], 0, (unsigned int)maxmn * sizeof(double));
    for (j = 0; j <= n; j++) {
      tol = c_xnrm2(m, A_data, j * m + 1);
      vn1_data[j] = tol;
      vn2_data[j] = tol;
    }
    for (b_j = 0; b_j < minmana; b_j++) {
      double temp1;
      int ii;
      int ii_tmp;
      int ip1;
      int mmi;
      int nmi;
      ip1 = b_j + 2;
      ii_tmp = b_j * m;
      ii = ii_tmp + b_j;
      nmi = n - b_j;
      mmi = m - b_j;
      minmn = nmi + 1;
      if (nmi < 0) {
        maxmn = -1;
      } else {
        maxmn = 0;
        if (nmi > 0) {
          tol = fabs(vn1_data[b_j]);
          for (j = 2; j <= minmn; j++) {
            temp1 = fabs(vn1_data[(b_j + j) - 1]);
            if (temp1 > tol) {
              maxmn = j - 1;
              tol = temp1;
            }
          }
        }
      }
      rankA = b_j + maxmn;
      if (rankA != b_j) {
        minmn = rankA * m;
        for (j = 0; j < m; j++) {
          maxmn = minmn + j;
          tol = b_A_data[maxmn];
          Y_size = ii_tmp + j;
          b_A_data[maxmn] = b_A_data[Y_size];
          b_A_data[Y_size] = tol;
        }
        minmn = jpvt_data[rankA];
        jpvt_data[rankA] = jpvt_data[b_j];
        jpvt_data[b_j] = (signed char)minmn;
        vn1_data[rankA] = vn1_data[b_j];
        vn2_data[rankA] = vn2_data[b_j];
      }
      if (b_j + 1 < m) {
        tol = b_A_data[ii];
        temp1 = c_xzlarfg(mmi, &tol, b_A_data, ii + 2);
        tau_data[b_j] = temp1;
        b_A_data[ii] = tol;
      } else {
        temp1 = 0.0;
        tau_data[b_j] = 0.0;
      }
      if (b_j < n) {
        tol = b_A_data[ii];
        b_A_data[ii] = 1.0;
        b_xzlarf(mmi, nmi, ii + 1, temp1, b_A_data, (ii + m) + 1, m, work_data);
        b_A_data[ii] = tol;
      }
      for (j = ip1; j <= n + 1; j++) {
        minmn = b_j + (j - 1) * m;
        tol = vn1_data[j - 1];
        if (tol != 0.0) {
          double temp2;
          temp1 = fabs(b_A_data[minmn]) / tol;
          temp1 = 1.0 - temp1 * temp1;
          if (temp1 < 0.0) {
            temp1 = 0.0;
          }
          temp2 = tol / vn2_data[j - 1];
          temp2 = temp1 * (temp2 * temp2);
          if (temp2 <= 1.4901161193847656E-8) {
            if (b_j + 1 < m) {
              tol = c_xnrm2(mmi - 1, b_A_data, minmn + 2);
              vn1_data[j - 1] = tol;
              vn2_data[j - 1] = tol;
            } else {
              vn1_data[j - 1] = 0.0;
              vn2_data[j - 1] = 0.0;
            }
          } else {
            vn1_data[j - 1] = tol * sqrt(temp1);
          }
        }
      }
    }
  }
  rankA = 0;
  if (A_size[0] < A_size[1]) {
    minmn = A_size[0];
    maxmn = A_size[1];
  } else {
    minmn = A_size[1];
    maxmn = A_size[0];
  }
  if (minmn > 0) {
    tol = 2.2204460492503131E-15 * (double)maxmn * fabs(b_A_data[0]);
    while ((rankA < minmn) && (!(fabs(b_A_data[rankA + m * rankA]) <= tol))) {
      rankA++;
    }
  }
  if (B_size - 1 >= 0) {
    memcpy(&work_data[0], &B_data[0], (unsigned int)B_size * sizeof(double));
  }
  Y_size = A_size[1];
  if (A_size_idx_1 - 1 >= 0) {
    memset(&Y_data[0], 0, (unsigned int)A_size_idx_1 * sizeof(double));
  }
  for (b_j = 0; b_j < minmana; b_j++) {
    if (tau_data[b_j] != 0.0) {
      tol = work_data[b_j];
      minmn = b_j + 2;
      for (j = minmn; j <= m; j++) {
        tol += b_A_data[(j + m * b_j) - 1] * work_data[j - 1];
      }
      tol *= tau_data[b_j];
      if (tol != 0.0) {
        work_data[b_j] -= tol;
        minmn = b_j + 2;
        for (j = minmn; j <= m; j++) {
          work_data[j - 1] -= b_A_data[(j + m * b_j) - 1] * tol;
        }
      }
    }
  }
  for (j = 0; j < rankA; j++) {
    Y_data[jpvt_data[j] - 1] = work_data[j];
  }
  for (j = rankA; j >= 1; j--) {
    signed char i;
    i = jpvt_data[j - 1];
    minmn = m * (j - 1);
    Y_data[i - 1] /= b_A_data[(j + minmn) - 1];
    for (b_j = 0; b_j <= j - 2; b_j++) {
      maxmn = jpvt_data[b_j] - 1;
      Y_data[maxmn] -= Y_data[i - 1] * b_A_data[b_j + minmn];
    }
  }
  return Y_size;
}

/*
 * File trailer for qrsolve.c
 *
 * [EOF]
 */
