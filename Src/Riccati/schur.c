/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: schur.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "schur.h"
#include "rt_nonfinite.h"
#include "xgerc.h"
#include "xhseqr.h"
#include "xzlarf.h"
#include "xzlarfg.h"
#include "xzunghr.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const double A[16]
 *                double V[16]
 *                double T[16]
 * Return Type  : void
 */
void schur(const double A[16], double V[16], double T[16])
{
  double work[4];
  double alpha1;
  int b_ia;
  int i;
  int k;
  bool p;
  p = true;
  for (k = 0; k < 16; k++) {
    if (p) {
      alpha1 = A[k];
      if (rtIsInf(alpha1) || rtIsNaN(alpha1)) {
        p = false;
      }
    } else {
      p = false;
    }
  }
  if (!p) {
    int istart;
    for (k = 0; k < 16; k++) {
      V[k] = rtNaN;
    }
    istart = 2;
    for (k = 0; k < 3; k++) {
      if (istart <= 4) {
        memset(&V[(k * 4 + istart) + -1], 0,
               (unsigned int)(-istart + 5) * sizeof(double));
      }
      istart++;
    }
    for (k = 0; k < 16; k++) {
      T[k] = rtNaN;
    }
  } else {
    double tau[3];
    memcpy(&T[0], &A[0], 16U * sizeof(double));
    work[0] = 0.0;
    work[1] = 0.0;
    work[2] = 0.0;
    work[3] = 0.0;
    for (i = 0; i < 3; i++) {
      double d;
      int alpha1_tmp_tmp;
      int ia;
      int in;
      int istart;
      int lastc;
      int lastv;
      istart = i << 2;
      in = ((i + 1) << 2) + 1;
      alpha1_tmp_tmp = i + istart;
      alpha1 = T[alpha1_tmp_tmp + 1];
      if (i + 3 <= 4) {
        ia = i + 1;
      } else {
        ia = 2;
      }
      d = xzlarfg(3 - i, &alpha1, T, (ia + istart) + 2);
      tau[i] = d;
      T[alpha1_tmp_tmp + 1] = 1.0;
      if (d != 0.0) {
        bool exitg2;
        lastv = 3 - i;
        istart = (alpha1_tmp_tmp - i) + 3;
        while ((lastv > 0) && (T[istart] == 0.0)) {
          lastv--;
          istart--;
        }
        lastc = 4;
        exitg2 = false;
        while ((!exitg2) && (lastc > 0)) {
          int exitg1;
          istart = (in + lastc) - 1;
          ia = istart;
          do {
            exitg1 = 0;
            if (ia <= istart + ((lastv - 1) << 2)) {
              if (T[ia - 1] != 0.0) {
                exitg1 = 1;
              } else {
                ia += 4;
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
        if (lastc != 0) {
          memset(&work[0], 0, (unsigned int)lastc * sizeof(double));
          istart = alpha1_tmp_tmp + 2;
          ia = in + ((lastv - 1) << 2);
          for (k = in; k <= ia; k += 4) {
            int b_i;
            b_i = k + lastc;
            for (b_ia = k; b_ia < b_i; b_ia++) {
              int work_tmp;
              work_tmp = b_ia - k;
              work[work_tmp] += T[b_ia - 1] * T[istart - 1];
            }
            istart++;
          }
        }
        xgerc(lastc, lastv, -tau[i], work, alpha1_tmp_tmp + 2, T, in);
      }
      xzlarf(3 - i, 3 - i, alpha1_tmp_tmp + 2, tau[i], T, (i + in) + 1, work);
      T[alpha1_tmp_tmp + 1] = alpha1;
    }
    memcpy(&V[0], &T[0], 16U * sizeof(double));
    xzunghr(1, 4, V, tau);
    xhseqr(T, V);
  }
}

/*
 * File trailer for schur.c
 *
 * [EOF]
 */
