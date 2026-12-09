/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xhseqr.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xhseqr.h"
#include "rt_nonfinite.h"
#include "xdlanv2.h"
#include "xzlarfg.h"
#include <math.h>

/* Function Definitions */
/*
 * Arguments    : double h[16]
 *                double z[16]
 * Return Type  : int
 */
int xhseqr(double h[16], double z[16])
{
  double h12;
  double h21;
  double h21s;
  double h22;
  double rt1r;
  double rt2r;
  double t3;
  double temp;
  int b_i;
  int i;
  int info;
  int j;
  int kdefl;
  bool exitg1;
  info = 0;
  h[2] = 0.0;
  h[3] = 0.0;
  h[7] = 0.0;
  kdefl = 0;
  i = 3;
  exitg1 = false;
  while ((!exitg1) && (i + 1 >= 1)) {
    int b_temp_tmp_tmp;
    int c_i;
    int its;
    int l;
    int m;
    int nr;
    int temp_tmp_tmp;
    bool converged;
    bool exitg2;
    l = 1;
    converged = false;
    its = 0;
    exitg2 = false;
    while ((!exitg2) && (its < 301)) {
      double s;
      int k;
      bool exitg3;
      k = i;
      exitg3 = false;
      while ((!exitg3) && (k + 1 > l)) {
        temp_tmp_tmp = k + ((k - 1) << 2);
        h21s = fabs(h[temp_tmp_tmp]);
        if (h21s <= 4.0083367200179456E-292) {
          exitg3 = true;
        } else {
          nr = k + (k << 2);
          h12 = fabs(h[nr]);
          temp = fabs(h[temp_tmp_tmp - 1]) + h12;
          if (temp == 0.0) {
            if (k - 1 >= 1) {
              temp = fabs(h[(k + ((k - 2) << 2)) - 1]);
            }
            if (k + 2 <= 4) {
              temp += fabs(h[nr + 1]);
            }
          }
          if (h21s <= 2.2204460492503131E-16 * temp) {
            h21 = fabs(h[nr - 1]);
            temp = fabs(h[temp_tmp_tmp - 1] - h[nr]);
            t3 = fmax(h12, temp);
            temp = fmin(h12, temp);
            s = t3 + temp;
            if (fmin(h21s, h21) * (fmax(h21s, h21) / s) <=
                fmax(4.0083367200179456E-292,
                     2.2204460492503131E-16 * (temp * (t3 / s)))) {
              exitg3 = true;
            } else {
              k--;
            }
          } else {
            k--;
          }
        }
      }
      l = k + 1;
      if (k + 1 > 1) {
        h[k + ((k - 1) << 2)] = 0.0;
      }
      if (k + 1 >= i) {
        converged = true;
        exitg2 = true;
      } else {
        double v[3];
        kdefl++;
        if (kdefl - kdefl / 20 * 20 == 0) {
          s = fabs(h[i + ((i - 1) << 2)]) + fabs(h[(i + ((i - 2) << 2)) - 1]);
          temp = 0.75 * s + h[i + (i << 2)];
          h12 = -0.4375 * s;
          h21 = s;
          h22 = temp;
        } else if (kdefl - kdefl / 10 * 10 == 0) {
          temp_tmp_tmp = k + (k << 2);
          s = fabs(h[temp_tmp_tmp + 1]) + fabs(h[(k + ((k + 1) << 2)) + 2]);
          temp = 0.75 * s + h[temp_tmp_tmp];
          h12 = -0.4375 * s;
          h21 = s;
          h22 = temp;
        } else {
          nr = i + ((i - 1) << 2);
          temp = h[nr - 1];
          h21 = h[nr];
          temp_tmp_tmp = i + (i << 2);
          h12 = h[temp_tmp_tmp - 1];
          h22 = h[temp_tmp_tmp];
        }
        s = ((fabs(temp) + fabs(h12)) + fabs(h21)) + fabs(h22);
        if (s == 0.0) {
          rt1r = 0.0;
          temp = 0.0;
          rt2r = 0.0;
          h12 = 0.0;
        } else {
          temp /= s;
          h21 /= s;
          h12 /= s;
          h22 /= s;
          t3 = (temp + h22) / 2.0;
          temp = (temp - t3) * (h22 - t3) - h12 * h21;
          h12 = sqrt(fabs(temp));
          if (temp >= 0.0) {
            rt1r = t3 * s;
            rt2r = rt1r;
            temp = h12 * s;
            h12 = -temp;
          } else {
            rt1r = t3 + h12;
            rt2r = t3 - h12;
            if (fabs(rt1r - h22) <= fabs(rt2r - h22)) {
              rt1r *= s;
              rt2r = rt1r;
            } else {
              rt2r *= s;
              rt1r = rt2r;
            }
            temp = 0.0;
            h12 = 0.0;
          }
        }
        m = i - 1;
        exitg3 = false;
        while ((!exitg3) && (m >= k + 1)) {
          temp_tmp_tmp = m + ((m - 1) << 2);
          h21 = h[temp_tmp_tmp - 1];
          t3 = h21 - rt2r;
          s = (fabs(t3) + fabs(h12)) + fabs(h[temp_tmp_tmp]);
          h21s = h[temp_tmp_tmp] / s;
          nr = m + (m << 2);
          v[0] = (h21s * h[nr - 1] + t3 * (t3 / s)) - temp * (h12 / s);
          v[1] = h21s * (((h21 + h[nr]) - rt1r) - rt2r);
          v[2] = h21s * h[nr + 1];
          s = (fabs(v[0]) + fabs(v[1])) + fabs(v[2]);
          v[0] /= s;
          v[1] /= s;
          v[2] /= s;
          if ((m == k + 1) ||
              (fabs(h[m - 1]) * (fabs(v[1]) + fabs(v[2])) <=
               2.2204460492503131E-16 * fabs(v[0]) *
                   ((fabs(h[0]) + fabs(h[temp_tmp_tmp - 1])) + fabs(h[nr])))) {
            exitg3 = true;
          } else {
            m--;
          }
        }
        for (b_i = m; b_i <= i; b_i++) {
          nr = (i - b_i) + 2;
          if (nr >= 3) {
            nr = 3;
          }
          if (b_i > m) {
            temp_tmp_tmp = (((b_i - 2) << 2) + b_i) - 1;
            for (j = 0; j < nr; j++) {
              v[j] = h[temp_tmp_tmp + j];
            }
          }
          temp = v[0];
          s = b_xzlarfg(nr, &temp, v);
          if (b_i > m) {
            temp_tmp_tmp = b_i + ((b_i - 2) << 2);
            h[temp_tmp_tmp - 1] = temp;
            h[temp_tmp_tmp] = 0.0;
            if (b_i < i) {
              h[b_i + 1] = 0.0;
            }
          } else if (m > k + 1) {
            h[b_i - 1] *= 1.0 - s;
          }
          h22 = v[1];
          rt2r = s * v[1];
          if (nr == 3) {
            h21s = v[2];
            t3 = s * v[2];
            for (j = b_i; j < 5; j++) {
              temp_tmp_tmp = b_i + ((j - 1) << 2);
              temp = h[temp_tmp_tmp - 1];
              h12 = h[temp_tmp_tmp];
              h21 = h[temp_tmp_tmp + 1];
              rt1r = (temp + h22 * h12) + h21s * h21;
              temp -= rt1r * s;
              h[temp_tmp_tmp - 1] = temp;
              h12 -= rt1r * rt2r;
              h[temp_tmp_tmp] = h12;
              h21 -= rt1r * t3;
              h[temp_tmp_tmp + 1] = h21;
            }
            if (b_i + 3 <= i + 1) {
              temp_tmp_tmp = b_i + 2;
            } else {
              temp_tmp_tmp = i;
            }
            for (j = 0; j <= temp_tmp_tmp; j++) {
              b_temp_tmp_tmp = j + ((b_i - 1) << 2);
              temp = h[b_temp_tmp_tmp];
              nr = j + (b_i << 2);
              h12 = h[nr];
              c_i = j + ((b_i + 1) << 2);
              h21 = h[c_i];
              rt1r = (temp + h22 * h12) + h21s * h21;
              temp -= rt1r * s;
              h[b_temp_tmp_tmp] = temp;
              h12 -= rt1r * rt2r;
              h[nr] = h12;
              h21 -= rt1r * t3;
              h[c_i] = h21;
            }
            temp_tmp_tmp = (b_i - 1) << 2;
            temp = z[temp_tmp_tmp];
            nr = b_i << 2;
            h12 = z[nr];
            b_temp_tmp_tmp = (b_i + 1) << 2;
            h21 = z[b_temp_tmp_tmp];
            rt1r = (temp + v[1] * h12) + v[2] * h21;
            temp -= rt1r * s;
            z[temp_tmp_tmp] = temp;
            h12 -= rt1r * rt2r;
            z[nr] = h12;
            h21 -= rt1r * t3;
            z[b_temp_tmp_tmp] = h21;
            temp = z[temp_tmp_tmp + 1];
            h12 = z[nr + 1];
            h21 = z[b_temp_tmp_tmp + 1];
            rt1r = (temp + v[1] * h12) + v[2] * h21;
            temp -= rt1r * s;
            z[temp_tmp_tmp + 1] = temp;
            h12 -= rt1r * rt2r;
            z[nr + 1] = h12;
            h21 -= rt1r * t3;
            z[b_temp_tmp_tmp + 1] = h21;
            temp = z[temp_tmp_tmp + 2];
            h12 = z[nr + 2];
            h21 = z[b_temp_tmp_tmp + 2];
            rt1r = (temp + v[1] * h12) + v[2] * h21;
            temp -= rt1r * s;
            z[temp_tmp_tmp + 2] = temp;
            h12 -= rt1r * rt2r;
            z[nr + 2] = h12;
            h21 -= rt1r * t3;
            z[b_temp_tmp_tmp + 2] = h21;
            temp = z[temp_tmp_tmp + 3];
            h12 = z[nr + 3];
            h21 = z[b_temp_tmp_tmp + 3];
            rt1r = (temp + v[1] * h12) + v[2] * h21;
            temp -= rt1r * s;
            z[temp_tmp_tmp + 3] = temp;
            h12 -= rt1r * rt2r;
            z[nr + 3] = h12;
            h21 -= rt1r * t3;
            z[b_temp_tmp_tmp + 3] = h21;
          } else if (nr == 2) {
            for (j = b_i; j < 5; j++) {
              temp_tmp_tmp = b_i + ((j - 1) << 2);
              temp = h[temp_tmp_tmp - 1];
              h12 = h[temp_tmp_tmp];
              rt1r = temp + h22 * h12;
              temp -= rt1r * s;
              h[temp_tmp_tmp - 1] = temp;
              h12 -= rt1r * rt2r;
              h[temp_tmp_tmp] = h12;
            }
            for (j = 0; j <= i; j++) {
              temp_tmp_tmp = j + ((b_i - 1) << 2);
              temp = h[temp_tmp_tmp];
              nr = j + (b_i << 2);
              h12 = h[nr];
              rt1r = temp + h22 * h12;
              temp -= rt1r * s;
              h[temp_tmp_tmp] = temp;
              h12 -= rt1r * rt2r;
              h[nr] = h12;
            }
            temp_tmp_tmp = (b_i - 1) << 2;
            temp = z[temp_tmp_tmp];
            nr = b_i << 2;
            h12 = z[nr];
            rt1r = temp + v[1] * h12;
            temp -= rt1r * s;
            z[temp_tmp_tmp] = temp;
            h12 -= rt1r * rt2r;
            z[nr] = h12;
            temp = z[temp_tmp_tmp + 1];
            h12 = z[nr + 1];
            rt1r = temp + v[1] * h12;
            temp -= rt1r * s;
            z[temp_tmp_tmp + 1] = temp;
            h12 -= rt1r * rt2r;
            z[nr + 1] = h12;
            temp = z[temp_tmp_tmp + 2];
            h12 = z[nr + 2];
            rt1r = temp + v[1] * h12;
            temp -= rt1r * s;
            z[temp_tmp_tmp + 2] = temp;
            h12 -= rt1r * rt2r;
            z[nr + 2] = h12;
            temp = z[temp_tmp_tmp + 3];
            h12 = z[nr + 3];
            rt1r = temp + v[1] * h12;
            temp -= rt1r * s;
            z[temp_tmp_tmp + 3] = temp;
            h12 -= rt1r * rt2r;
            z[nr + 3] = h12;
          }
        }
        its++;
      }
    }
    if (!converged) {
      info = i + 1;
      exitg1 = true;
    } else {
      if ((l != i + 1) && (l == i)) {
        c_i = i << 2;
        temp_tmp_tmp = i + c_i;
        temp = h[temp_tmp_tmp - 1];
        m = (i - 1) << 2;
        nr = i + m;
        h12 = h[nr];
        h21 = h[temp_tmp_tmp];
        xdlanv2(&h[nr - 1], &temp, &h12, &h21, &t3, &h21s, &h22, &rt2r, &rt1r);
        h[temp_tmp_tmp - 1] = temp;
        h[nr] = h12;
        h[temp_tmp_tmp] = h21;
        if (i + 1 < 4) {
          temp_tmp_tmp = 2 - i;
          nr = ((i + 1) << 2) + i;
          for (j = 0; j <= temp_tmp_tmp; j++) {
            b_temp_tmp_tmp = nr + (j << 2);
            temp = h[b_temp_tmp_tmp];
            h12 = h[b_temp_tmp_tmp - 1];
            h[b_temp_tmp_tmp] = rt2r * temp - rt1r * h12;
            h[b_temp_tmp_tmp - 1] = rt2r * h12 + rt1r * temp;
          }
        }
        if (i - 1 >= 1) {
          for (j = 0; j <= i - 2; j++) {
            temp_tmp_tmp = c_i + j;
            temp = h[temp_tmp_tmp];
            nr = m + j;
            h12 = h[nr];
            h[temp_tmp_tmp] = rt2r * temp - rt1r * h12;
            h[nr] = rt2r * h12 + rt1r * temp;
          }
        }
        temp = rt2r * z[m] + rt1r * z[c_i];
        z[c_i] = rt2r * z[c_i] - rt1r * z[m];
        z[m] = temp;
        temp = z[c_i + 1];
        h12 = z[m + 1];
        z[c_i + 1] = rt2r * temp - rt1r * h12;
        z[m + 1] = rt2r * h12 + rt1r * temp;
        temp = z[c_i + 2];
        h12 = z[m + 2];
        z[c_i + 2] = rt2r * temp - rt1r * h12;
        z[m + 2] = rt2r * h12 + rt1r * temp;
        temp = z[c_i + 3];
        h12 = z[m + 3];
        z[c_i + 3] = rt2r * temp - rt1r * h12;
        z[m + 3] = rt2r * h12 + rt1r * temp;
      }
      kdefl = 0;
      i = l - 2;
    }
  }
  for (j = 0; j < 2; j++) {
    for (b_i = j + 3; b_i < 5; b_i++) {
      h[(b_i + (j << 2)) - 1] = 0.0;
    }
  }
  return info;
}

/*
 * File trailer for xhseqr.c
 *
 * [EOF]
 */
