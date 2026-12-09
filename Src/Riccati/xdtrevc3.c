/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xdtrevc3.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xdtrevc3.h"
#include "rt_nonfinite.h"
#include "xaxpy.h"
#include "xdlaln2.h"
#include "xgemv.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const double T[16]
 *                double vr[16]
 * Return Type  : void
 */
void xdtrevc3(const double T[16], double vr[16])
{
  double work[12];
  double x[4];
  double smax;
  int i;
  int ip;
  int j;
  int ki;
  memset(&work[0], 0, 12U * sizeof(double));
  x[0] = 0.0;
  x[1] = 0.0;
  x[2] = 0.0;
  x[3] = 0.0;
  work[0] = 0.0;
  for (j = 0; j < 3; j++) {
    work[j + 1] = 0.0;
    for (i = 0; i <= j; i++) {
      work[j + 1] += fabs(T[i + ((j + 1) << 2)]);
    }
  }
  ip = 0;
  for (ki = 3; ki >= 0; ki--) {
    if (ip == -1) {
      ip = 1;
    } else {
      double smin;
      double wi;
      double wr;
      int ii;
      int wr_tmp_tmp;
      if ((ki == 0) || (T[ki + ((ki - 1) << 2)] == 0.0)) {
        ip = 0;
      } else {
        ip = -1;
      }
      wr_tmp_tmp = ki << 2;
      ii = ki + wr_tmp_tmp;
      wr = T[ii];
      wi = 0.0;
      if (ip != 0) {
        wi = sqrt(fabs(T[ki + ((ki - 1) << 2)])) * sqrt(fabs(T[ii - 1]));
      }
      smin = fmax(2.2204460492503131E-16 * (fabs(wr) + wi),
                  4.0083367200179456E-292);
      if (ip == 0) {
        double scale;
        int b_j;
        work[ki + 8] = 1.0;
        for (j = 0; j < ki; j++) {
          work[j + 8] = -T[j + wr_tmp_tmp];
        }
        b_j = ki - 1;
        int exitg1;
        do {
          exitg1 = 0;
          if (b_j + 1 >= 1) {
            int b_i;
            bool guard1;
            guard1 = false;
            if (b_j + 1 == 1) {
              guard1 = true;
            } else {
              b_i = (b_j - 1) << 2;
              ii = b_j + b_i;
              if (T[ii] == 0.0) {
                guard1 = true;
              } else {
                scale = xdlaln2(2, 1, smin, T, ii, work, b_j + 8, wr, 0.0, x,
                                &smax);
                if ((smax > 1.0) && (fmax(work[b_j - 1], work[b_j]) >
                                     2.4948003869183992E+291 / smax)) {
                  x[0] /= smax;
                  x[1] /= smax;
                  scale /= smax;
                }
                if (scale != 1.0) {
                  ii = ki + 9;
                  for (j = 9; j <= ii; j++) {
                    work[j - 1] *= scale;
                  }
                }
                work[b_j + 7] = x[0];
                work[b_j + 8] = x[1];
                xaxpy(b_j - 1, -x[0], T, b_i + 1, work);
                xaxpy(b_j - 1, -x[1], T, (b_j << 2) + 1, work);
                b_j -= 2;
              }
            }
            if (guard1) {
              ii = b_j << 2;
              scale = xdlaln2(1, 1, smin, T, (ii + b_j) + 1, work, b_j + 9, wr,
                              0.0, x, &smax);
              if ((smax > 1.0) &&
                  (work[b_j] > 2.4948003869183992E+291 / smax)) {
                x[0] /= smax;
                scale /= smax;
              }
              if (scale != 1.0) {
                b_i = ki + 9;
                for (j = 9; j <= b_i; j++) {
                  work[j - 1] *= scale;
                }
              }
              work[b_j + 8] = x[0];
              xaxpy(b_j, -x[0], T, ii + 1, work);
              b_j--;
            }
          } else {
            exitg1 = 1;
          }
        } while (exitg1 == 0);
        if (ki > 0) {
          xgemv(ki, work, work[ki + 8], vr, wr_tmp_tmp + 1);
        }
        ii = 0;
        smax = fabs(vr[wr_tmp_tmp]);
        scale = fabs(vr[wr_tmp_tmp + 1]);
        if (scale > smax) {
          ii = 1;
          smax = scale;
        }
        scale = fabs(vr[wr_tmp_tmp + 2]);
        if (scale > smax) {
          ii = 2;
          smax = scale;
        }
        if (fabs(vr[wr_tmp_tmp + 3]) > smax) {
          ii = 3;
        }
        smax = 1.0 / fabs(vr[ii + wr_tmp_tmp]);
        ii = wr_tmp_tmp + 4;
        for (j = wr_tmp_tmp + 1; j <= ii; j++) {
          vr[j - 1] *= smax;
        }
      } else {
        double scale;
        int b_i;
        int b_j;
        int ix0;
        ix0 = (ki - 1) << 2;
        smax = T[ki + ix0];
        scale = T[ii - 1];
        if (fabs(scale) >= fabs(smax)) {
          work[ki + 3] = 1.0;
          work[ki + 8] = wi / scale;
        } else {
          work[ki + 3] = -wi / smax;
          work[ki + 8] = 1.0;
        }
        work[ki + 4] = 0.0;
        work[ki + 7] = 0.0;
        for (j = 0; j <= ki - 2; j++) {
          work[j + 4] = -work[ki + 3] * T[j + ix0];
          work[j + 8] = -work[ki + 8] * T[j + wr_tmp_tmp];
        }
        b_j = ki - 2;
        while (b_j + 1 >= 1) {
          if ((b_j + 1 == 1) || (T[1] == 0.0)) {
            b_i = b_j << 2;
            scale = xdlaln2(1, 2, smin, T, (b_i + b_j) + 1, work, b_j + 5, wr,
                            wi, x, &smax);
            if ((smax > 1.0) && (work[b_j] > 2.4948003869183992E+291 / smax)) {
              x[0] /= smax;
              x[2] /= smax;
              scale /= smax;
            }
            if (scale != 1.0) {
              ii = ki + 5;
              for (j = 5; j <= ii; j++) {
                work[j - 1] *= scale;
              }
              ii = ki + 9;
              for (j = 9; j <= ii; j++) {
                work[j - 1] *= scale;
              }
            }
            work[b_j + 4] = x[0];
            work[b_j + 8] = x[2];
            if ((b_j >= 1) && (!(-x[0] == 0.0))) {
              work[4] += -x[0] * T[b_i];
            }
            xaxpy(b_j, -x[2], T, b_i + 1, work);
            b_j--;
          } else {
            scale = xdlaln2(2, 2, smin, T, 1, work, 5, wr, wi, x, &smax);
            if ((smax > 1.0) &&
                (fmax(work[0], work[1]) > 2.4948003869183992E+291 / smax)) {
              smax = 1.0 / smax;
              x[0] *= smax;
              x[2] *= smax;
              x[1] *= smax;
              x[3] *= smax;
              scale *= smax;
            }
            if (scale != 1.0) {
              ii = ki + 5;
              for (j = 5; j <= ii; j++) {
                work[j - 1] *= scale;
              }
              ii = ki + 9;
              for (j = 9; j <= ii; j++) {
                work[j - 1] *= scale;
              }
            }
            work[4] = x[0];
            work[5] = x[1];
            work[8] = x[2];
            work[9] = x[3];
            xaxpy(0, -x[2], T, 1, work);
            xaxpy(0, -x[3], T, 5, work);
            b_j = -1;
          }
        }
        if (ki + 1 > 2) {
          ii = ix0 + 4;
          smax = work[ki + 3];
          if (smax != 1.0) {
            if (smax == 0.0) {
              if (ix0 + 1 <= ii) {
                memset(&vr[ix0], 0, (unsigned int)(ii - ix0) * sizeof(double));
              }
            } else {
              for (j = ix0 + 1; j <= ii; j++) {
                vr[j - 1] *= smax;
              }
            }
          }
          ii = 4;
          b_i = ((ki - 2) << 2) + 1;
          for (j = 1; j <= b_i; j += 4) {
            b_j = j + 3;
            for (i = j; i <= b_j; i++) {
              int i1;
              i1 = (ix0 + i) - j;
              vr[i1] += vr[i - 1] * work[ii];
            }
            ii++;
          }
          xgemv(ki - 1, work, work[ki + 8], vr, wr_tmp_tmp + 1);
        } else {
          ii = ix0 + 4;
          for (j = ix0 + 1; j <= ii; j++) {
            vr[j - 1] *= work[4];
          }
          ii = wr_tmp_tmp + 4;
          for (j = wr_tmp_tmp + 1; j <= ii; j++) {
            vr[j - 1] *= work[ki + 8];
          }
        }
        smax = 1.0 /
               fmax(fmax(fmax(fmax(0.0, fabs(vr[ix0]) + fabs(vr[wr_tmp_tmp])),
                              fabs(vr[ix0 + 1]) + fabs(vr[wr_tmp_tmp + 1])),
                         fabs(vr[ix0 + 2]) + fabs(vr[wr_tmp_tmp + 2])),
                    fabs(vr[ix0 + 3]) + fabs(vr[wr_tmp_tmp + 3]));
        ii = ix0 + 4;
        for (j = ix0 + 1; j <= ii; j++) {
          vr[j - 1] *= smax;
        }
        ii = wr_tmp_tmp + 4;
        for (j = wr_tmp_tmp + 1; j <= ii; j++) {
          vr[j - 1] *= smax;
        }
      }
    }
  }
}

/*
 * File trailer for xdtrevc3.c
 *
 * [EOF]
 */
