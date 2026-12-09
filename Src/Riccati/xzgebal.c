/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xzgebal.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xzgebal.h"
#include "rt_nonfinite.h"
#include "xnrm2.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * Arguments    : double A[16]
 *                int *ihi
 *                double scale[4]
 * Return Type  : int
 */
int xzgebal(double A[16], int *ihi, double scale[4])
{
  double temp;
  int b_ix;
  int b_j;
  int exitg5;
  int ilo;
  int ix;
  int iy;
  int j;
  int k;
  int l;
  int temp_tmp;
  bool notdone;
  bool skipThisRow;
  scale[0] = 1.0;
  scale[1] = 1.0;
  scale[2] = 1.0;
  scale[3] = 1.0;
  ilo = 1;
  l = 4;
  notdone = true;
  do {
    exitg5 = 0;
    if (notdone) {
      int exitg4;
      notdone = false;
      j = l;
      do {
        exitg4 = 0;
        if (j > 0) {
          bool exitg6;
          skipThisRow = false;
          ix = 0;
          exitg6 = false;
          while ((!exitg6) && (ix <= (unsigned char)l - 1)) {
            if ((ix + 1 == j) || (!(A[(j + (ix << 2)) - 1] != 0.0))) {
              ix++;
            } else {
              skipThisRow = true;
              exitg6 = true;
            }
          }
          if (skipThisRow) {
            j--;
          } else {
            scale[l - 1] = j;
            if (j != l) {
              ix = (j - 1) << 2;
              iy = (l - 1) << 2;
              b_ix = (unsigned char)l;
              for (k = 0; k < b_ix; k++) {
                temp_tmp = ix + k;
                temp = A[temp_tmp];
                b_j = iy + k;
                A[temp_tmp] = A[b_j];
                A[b_j] = temp;
              }
              temp = A[j - 1];
              A[j - 1] = A[l - 1];
              A[l - 1] = temp;
              temp = A[j + 3];
              A[j + 3] = A[l + 3];
              A[l + 3] = temp;
              temp = A[j + 7];
              A[j + 7] = A[l + 7];
              A[l + 7] = temp;
              temp = A[j + 11];
              A[j + 11] = A[l + 11];
              A[l + 11] = temp;
            }
            exitg4 = 1;
          }
        } else {
          exitg4 = 2;
        }
      } while (exitg4 == 0);
      if (exitg4 == 1) {
        if (l == 1) {
          ilo = 1;
          *ihi = 1;
          exitg5 = 1;
        } else {
          l--;
          notdone = true;
        }
      }
    } else {
      notdone = true;
      while (notdone) {
        bool exitg6;
        notdone = false;
        b_j = ilo;
        exitg6 = false;
        while ((!exitg6) && (b_j <= l)) {
          bool exitg7;
          skipThisRow = false;
          ix = ilo;
          exitg7 = false;
          while ((!exitg7) && (ix <= l)) {
            if ((ix == b_j) || (!(A[(ix + ((b_j - 1) << 2)) - 1] != 0.0))) {
              ix++;
            } else {
              skipThisRow = true;
              exitg7 = true;
            }
          }
          if (skipThisRow) {
            b_j++;
          } else {
            scale[ilo - 1] = b_j;
            if (b_j != ilo) {
              ix = (b_j - 1) << 2;
              j = (ilo - 1) << 2;
              iy = (unsigned char)l;
              for (k = 0; k < iy; k++) {
                b_ix = ix + k;
                temp = A[b_ix];
                temp_tmp = j + k;
                A[b_ix] = A[temp_tmp];
                A[temp_tmp] = temp;
              }
              b_ix = (j + b_j) - 1;
              iy = (j + ilo) - 1;
              temp_tmp = (unsigned char)(5 - ilo);
              for (k = 0; k < temp_tmp; k++) {
                ix = k << 2;
                b_j = b_ix + ix;
                temp = A[b_j];
                ix += iy;
                A[b_j] = A[ix];
                A[ix] = temp;
              }
            }
            ilo++;
            notdone = true;
            exitg6 = true;
          }
        }
      }
      *ihi = l;
      skipThisRow = false;
      exitg5 = 2;
    }
  } while (exitg5 == 0);
  if (exitg5 != 1) {
    bool exitg3;
    exitg3 = false;
    while ((!exitg3) && (!skipThisRow)) {
      int exitg2;
      skipThisRow = true;
      b_j = ilo - 1;
      do {
        exitg2 = 0;
        if (b_j + 1 <= l) {
          double b_s;
          double c;
          double ca;
          double r;
          double s;
          ix = (l - ilo) + 1;
          b_ix = b_j << 2;
          c = xnrm2(ix, A, b_ix + ilo);
          temp_tmp = ((ilo - 1) << 2) + b_j;
          j = temp_tmp + 1;
          r = 0.0;
          if (ix >= 1) {
            if (ix == 1) {
              r = fabs(A[temp_tmp]);
            } else {
              temp = 3.3121686421112381E-170;
              iy = (temp_tmp + ((ix - 1) << 2)) + 1;
              for (k = j; k <= iy; k += 4) {
                s = fabs(A[k - 1]);
                if (s > temp) {
                  b_s = temp / s;
                  r = r * b_s * b_s + 1.0;
                  temp = s;
                } else {
                  b_s = s / temp;
                  r += b_s * b_s;
                }
              }
              r = temp * sqrt(r);
              if (rtIsNaN(r)) {
                ix = temp_tmp + 1;
                int exitg8;
                do {
                  exitg8 = 0;
                  if (ix <= iy) {
                    if (rtIsNaN(A[ix - 1])) {
                      exitg8 = 1;
                    } else {
                      ix += 4;
                    }
                  } else {
                    r = rtInf;
                    exitg8 = 1;
                  }
                } while (exitg8 == 0);
              }
            }
          }
          ix = 1;
          if (l > 1) {
            temp = fabs(A[b_ix]);
            for (k = 2; k <= l; k++) {
              s = fabs(A[(b_ix + k) - 1]);
              if (s > temp) {
                ix = k;
                temp = s;
              }
            }
          }
          ca = fabs(A[(ix + b_ix) - 1]);
          ix = 5 - ilo;
          if (5 - ilo < 1) {
            iy = 0;
          } else {
            iy = 1;
            if (5 - ilo > 1) {
              temp = fabs(A[temp_tmp]);
              for (k = 2; k <= ix; k++) {
                s = fabs(A[temp_tmp + ((k - 1) << 2)]);
                if (s > temp) {
                  iy = k;
                  temp = s;
                }
              }
            }
          }
          temp = fabs(A[b_j + (((iy + ilo) - 2) << 2)]);
          if ((c == 0.0) || (r == 0.0)) {
            b_j++;
          } else {
            double f;
            int exitg1;
            s = r / 2.0;
            f = 1.0;
            b_s = c + r;
            do {
              exitg1 = 0;
              if ((c < s) && (fmax(f, fmax(c, ca)) < 4.9896007738368E+291) &&
                  (fmin(r, fmin(s, temp)) > 2.0041683600089728E-292)) {
                if (rtIsNaN(((((c + f) + ca) + r) + s) + temp)) {
                  exitg1 = 1;
                } else {
                  f *= 2.0;
                  c *= 2.0;
                  ca *= 2.0;
                  r /= 2.0;
                  s /= 2.0;
                  temp /= 2.0;
                }
              } else {
                s = c / 2.0;
                while (
                    (s >= r) && (fmax(r, temp) < 4.9896007738368E+291) &&
                    (fmin(fmin(f, c), fmin(s, ca)) > 2.0041683600089728E-292)) {
                  f /= 2.0;
                  c /= 2.0;
                  s /= 2.0;
                  ca /= 2.0;
                  r *= 2.0;
                  temp *= 2.0;
                }
                if ((!(c + r >= 0.95 * b_s)) &&
                    ((!(f < 1.0)) || (!(scale[b_j] < 1.0)) ||
                     (!(f * scale[b_j] <= 1.0020841800044864E-292))) &&
                    ((!(f > 1.0)) || (!(scale[b_j] > 1.0)) ||
                     (!(scale[b_j] >= 9.9792015476736E+291 / f)))) {
                  temp = 1.0 / f;
                  scale[b_j] *= f;
                  ix = (temp_tmp + ((4 - ilo) << 2)) + 1;
                  for (k = j; k <= ix; k += 4) {
                    A[k - 1] *= temp;
                  }
                  ix = b_ix + l;
                  for (k = b_ix + 1; k <= ix; k++) {
                    A[k - 1] *= f;
                  }
                  skipThisRow = false;
                }
                exitg1 = 2;
              }
            } while (exitg1 == 0);
            if (exitg1 == 1) {
              exitg2 = 2;
            } else {
              b_j++;
            }
          }
        } else {
          exitg2 = 1;
        }
      } while (exitg2 == 0);
      if (exitg2 != 1) {
        exitg3 = true;
      }
    }
  }
  return ilo;
}

/*
 * File trailer for xzgebal.c
 *
 * [EOF]
 */
