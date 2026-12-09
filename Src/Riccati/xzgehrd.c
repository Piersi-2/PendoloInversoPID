/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xzgehrd.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xzgehrd.h"
#include "rt_nonfinite.h"
#include "xgerc.h"
#include "xzlarf.h"
#include "xzlarfg.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : double a[16]
 *                int ilo
 *                int ihi
 *                double tau[3]
 * Return Type  : void
 */
void xzgehrd(double a[16], int ilo, int ihi, double tau[3])
{
  double work[4];
  double alpha1;
  int b_i;
  int c_i;
  int ia;
  if ((ihi - ilo) + 1 > 1) {
    int i;
    i = (unsigned char)(ilo - 1);
    if (i - 1 >= 0) {
      memset(&tau[0], 0, (unsigned int)i * sizeof(double));
    }
    for (b_i = ihi; b_i < 4; b_i++) {
      tau[b_i - 1] = 0.0;
    }
    work[0] = 0.0;
    work[1] = 0.0;
    work[2] = 0.0;
    work[3] = 0.0;
    for (c_i = ilo; c_i < ihi; c_i++) {
      double d;
      int alpha1_tmp;
      int in;
      int lastc;
      int lastv;
      int n;
      int rowleft;
      i = (c_i - 1) << 2;
      in = (c_i << 2) + 1;
      n = ihi - c_i;
      alpha1_tmp = c_i + i;
      alpha1 = a[alpha1_tmp];
      if (c_i + 2 <= 4) {
        rowleft = c_i + 1;
      } else {
        rowleft = 3;
      }
      d = xzlarfg(n, &alpha1, a, (rowleft + i) + 1);
      tau[c_i - 1] = d;
      a[alpha1_tmp] = 1.0;
      if (d != 0.0) {
        bool exitg2;
        lastv = n;
        i = (alpha1_tmp + n) + 1;
        while ((lastv > 0) && (a[i - 2] == 0.0)) {
          lastv--;
          i--;
        }
        lastc = ihi;
        exitg2 = false;
        while ((!exitg2) && (lastc > 0)) {
          int exitg1;
          rowleft = (in + lastc) - 1;
          i = rowleft;
          do {
            exitg1 = 0;
            if (i <= rowleft + ((lastv - 1) << 2)) {
              if (a[i - 1] != 0.0) {
                exitg1 = 1;
              } else {
                i += 4;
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
          rowleft = (unsigned char)lastc;
          memset(&work[0], 0, (unsigned int)rowleft * sizeof(double));
          i = alpha1_tmp + 1;
          rowleft = in + ((lastv - 1) << 2);
          for (b_i = in; b_i <= rowleft; b_i += 4) {
            int d_i;
            d_i = b_i + lastc;
            for (ia = b_i; ia < d_i; ia++) {
              int work_tmp;
              work_tmp = ia - b_i;
              work[work_tmp] += a[ia - 1] * a[i - 1];
            }
            i++;
          }
        }
        xgerc(lastc, lastv, -tau[c_i - 1], work, alpha1_tmp + 1, a, in);
      }
      xzlarf(n, 4 - c_i, alpha1_tmp + 1, tau[c_i - 1], a, c_i + in, work);
      a[alpha1_tmp] = alpha1;
    }
  }
}

/*
 * File trailer for xzgehrd.c
 *
 * [EOF]
 */
