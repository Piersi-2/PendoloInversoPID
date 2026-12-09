/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xzlarf.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xzlarf.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : int m
 *                int n
 *                int iv0
 *                double tau
 *                double C_data[]
 *                int ic0
 *                int ldc
 *                double work_data[]
 * Return Type  : void
 */
void b_xzlarf(int m, int n, int iv0, double tau, double C_data[], int ic0,
              int ldc, double work_data[])
{
  int b_ia;
  int i;
  int ia;
  int iac;
  int lastc;
  int lastv;
  if (tau != 0.0) {
    bool exitg2;
    lastv = m;
    i = iv0 + m;
    while ((lastv > 0) && (C_data[i - 2] == 0.0)) {
      lastv--;
      i--;
    }
    lastc = n - 1;
    exitg2 = false;
    while ((!exitg2) && (lastc + 1 > 0)) {
      int exitg1;
      i = ic0 + lastc * ldc;
      ia = i;
      do {
        exitg1 = 0;
        if (ia <= (i + lastv) - 1) {
          if (C_data[ia - 1] != 0.0) {
            exitg1 = 1;
          } else {
            ia++;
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
    lastv = 0;
    lastc = -1;
  }
  if (lastv > 0) {
    double c;
    if (lastc + 1 != 0) {
      if (lastc >= 0) {
        memset(&work_data[0], 0, (unsigned int)(lastc + 1) * sizeof(double));
      }
      i = 0;
      ia = ic0 + ldc * lastc;
      for (iac = ic0; ldc < 0 ? iac >= ia : iac <= ia; iac += ldc) {
        int b_i;
        c = 0.0;
        b_i = iac + lastv;
        for (b_ia = iac; b_ia < b_i; b_ia++) {
          c += C_data[b_ia - 1] * C_data[((iv0 + b_ia) - iac) - 1];
        }
        work_data[i] += c;
        i++;
      }
    }
    if (!(-tau == 0.0)) {
      i = ic0;
      for (iac = 0; iac <= lastc; iac++) {
        c = work_data[iac];
        if (c != 0.0) {
          c *= -tau;
          ia = lastv + i;
          for (b_ia = i; b_ia < ia; b_ia++) {
            C_data[b_ia - 1] += C_data[((iv0 + b_ia) - i) - 1] * c;
          }
        }
        i += ldc;
      }
    }
  }
}

/*
 * Arguments    : int m
 *                int n
 *                int iv0
 *                double tau
 *                double C[16]
 *                int ic0
 *                double work[4]
 * Return Type  : void
 */
void xzlarf(int m, int n, int iv0, double tau, double C[16], int ic0,
            double work[4])
{
  int b_ia;
  int i;
  int ia;
  int iac;
  int lastc;
  int lastv;
  if (tau != 0.0) {
    bool exitg2;
    lastv = m;
    i = iv0 + m;
    while ((lastv > 0) && (C[i - 2] == 0.0)) {
      lastv--;
      i--;
    }
    lastc = n;
    exitg2 = false;
    while ((!exitg2) && (lastc > 0)) {
      int exitg1;
      i = ic0 + ((lastc - 1) << 2);
      ia = i;
      do {
        exitg1 = 0;
        if (ia <= (i + lastv) - 1) {
          if (C[ia - 1] != 0.0) {
            exitg1 = 1;
          } else {
            ia++;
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
    lastv = 0;
    lastc = 0;
  }
  if (lastv > 0) {
    double c;
    if (lastc != 0) {
      i = (unsigned char)lastc;
      memset(&work[0], 0, (unsigned int)i * sizeof(double));
      ia = ic0 + ((lastc - 1) << 2);
      for (iac = ic0; iac <= ia; iac += 4) {
        c = 0.0;
        i = iac + lastv;
        for (b_ia = iac; b_ia < i; b_ia++) {
          c += C[b_ia - 1] * C[((iv0 + b_ia) - iac) - 1];
        }
        i = (iac - ic0) >> 2;
        work[i] += c;
      }
    }
    if (!(-tau == 0.0)) {
      int jA;
      jA = ic0;
      i = (unsigned char)lastc;
      for (b_ia = 0; b_ia < i; b_ia++) {
        c = work[b_ia];
        if (c != 0.0) {
          c *= -tau;
          ia = lastv + jA;
          for (iac = jA; iac < ia; iac++) {
            C[iac - 1] += C[((iv0 + iac) - jA) - 1] * c;
          }
        }
        jA += 4;
      }
    }
  }
}

/*
 * File trailer for xzlarf.c
 *
 * [EOF]
 */
