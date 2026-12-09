/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xdlahqr.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xdlahqr.h"
#include "rt_nonfinite.h"
#include "xdlanv2.h"
#include "xzlarfg.h"
#include <math.h>

/* Function Definitions */
/*
 * Arguments    : int ilo
 *                int ihi
 *                double h[16]
 *                int iloz
 *                int ihiz
 *                double z[16]
 *                double wr[4]
 *                double wi[4]
 * Return Type  : int
 */
int xdlahqr(int ilo, int ihi, double h[16], int iloz, int ihiz, double z[16],
            double wr[4], double wi[4])
{
  double h11;
  double h12;
  double h21;
  double h22;
  double rt1r;
  double rt2r;
  double tr;
  int c_i;
  int i;
  int info;
  int iy;
  info = 0;
  iy = (unsigned char)(ilo - 1);
  for (i = 0; i < iy; i++) {
    wr[i] = h[i + (i << 2)];
    wi[i] = 0.0;
  }
  iy = ihi + 1;
  for (i = iy; i < 5; i++) {
    wr[i - 1] = h[(i + ((i - 1) << 2)) - 1];
    wi[i - 1] = 0.0;
  }
  if (ilo == ihi) {
    wr[ilo - 1] = h[(ilo + ((ilo - 1) << 2)) - 1];
    wi[ilo - 1] = 0.0;
  } else {
    double smlnum;
    int b_i;
    int kdefl;
    int nz;
    bool exitg1;
    iy = ihi - 3;
    for (i = ilo; i <= iy; i++) {
      h[2] = 0.0;
      h[3] = 0.0;
    }
    if (ilo <= ihi - 2) {
      h[(ihi + ((ihi - 3) << 2)) - 1] = 0.0;
    }
    nz = (ihiz - iloz) + 1;
    smlnum = 2.2250738585072014E-308 *
             ((double)((ihi - ilo) + 1) / 2.2204460492503131E-16);
    kdefl = 0;
    b_i = ihi - 1;
    exitg1 = false;
    while ((!exitg1) && (b_i + 1 >= ilo)) {
      int b_temp_tmp_tmp;
      int its;
      int ix;
      int ix_tmp;
      int l;
      int temp_tmp_tmp;
      bool converged;
      bool exitg2;
      l = ilo;
      converged = false;
      its = 0;
      exitg2 = false;
      while ((!exitg2) && (its < 301)) {
        double s;
        int k;
        bool exitg3;
        k = b_i;
        exitg3 = false;
        while ((!exitg3) && (k + 1 > l)) {
          iy = k + ((k - 1) << 2);
          h22 = fabs(h[iy]);
          if (h22 <= smlnum) {
            exitg3 = true;
          } else {
            ix_tmp = k + (k << 2);
            h21 = fabs(h[ix_tmp]);
            h11 = fabs(h[iy - 1]) + h21;
            if (h11 == 0.0) {
              if (k - 1 >= ilo) {
                h11 = fabs(h[(k + ((k - 2) << 2)) - 1]);
              }
              if (k + 2 <= ihi) {
                h11 += fabs(h[ix_tmp + 1]);
              }
            }
            if (h22 <= 2.2204460492503131E-16 * h11) {
              h11 = fabs(h[ix_tmp - 1]);
              h12 = fabs(h[iy - 1] - h[ix_tmp]);
              tr = fmax(h21, h12);
              h12 = fmin(h21, h12);
              s = tr + h12;
              if (fmin(h22, h11) * (fmax(h22, h11) / s) <=
                  fmax(smlnum, 2.2204460492503131E-16 * (h12 * (tr / s)))) {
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
        if (k + 1 > ilo) {
          h[k + ((k - 1) << 2)] = 0.0;
        }
        if (k + 1 >= b_i) {
          converged = true;
          exitg2 = true;
        } else {
          double v[3];
          kdefl++;
          if (kdefl - kdefl / 20 * 20 == 0) {
            s = fabs(h[b_i + ((b_i - 1) << 2)]) +
                fabs(h[(b_i + ((b_i - 2) << 2)) - 1]);
            h11 = 0.75 * s + h[b_i + (b_i << 2)];
            h12 = -0.4375 * s;
            h21 = s;
            h22 = h11;
          } else if (kdefl - kdefl / 10 * 10 == 0) {
            iy = k + (k << 2);
            s = fabs(h[iy + 1]) + fabs(h[(k + ((k + 1) << 2)) + 2]);
            h11 = 0.75 * s + h[iy];
            h12 = -0.4375 * s;
            h21 = s;
            h22 = h11;
          } else {
            ix_tmp = b_i + ((b_i - 1) << 2);
            h11 = h[ix_tmp - 1];
            h21 = h[ix_tmp];
            iy = b_i + (b_i << 2);
            h12 = h[iy - 1];
            h22 = h[iy];
          }
          s = ((fabs(h11) + fabs(h12)) + fabs(h21)) + fabs(h22);
          if (s == 0.0) {
            rt1r = 0.0;
            h11 = 0.0;
            rt2r = 0.0;
            h12 = 0.0;
          } else {
            h11 /= s;
            h21 /= s;
            h12 /= s;
            h22 /= s;
            tr = (h11 + h22) / 2.0;
            h11 = (h11 - tr) * (h22 - tr) - h12 * h21;
            h12 = sqrt(fabs(h11));
            if (h11 >= 0.0) {
              rt1r = tr * s;
              rt2r = rt1r;
              h11 = h12 * s;
              h12 = -h11;
            } else {
              rt1r = tr + h12;
              rt2r = tr - h12;
              if (fabs(rt1r - h22) <= fabs(rt2r - h22)) {
                rt1r *= s;
                rt2r = rt1r;
              } else {
                rt2r *= s;
                rt1r = rt2r;
              }
              h11 = 0.0;
              h12 = 0.0;
            }
          }
          ix = b_i - 1;
          exitg3 = false;
          while ((!exitg3) && (ix >= k + 1)) {
            b_temp_tmp_tmp = ix + ((ix - 1) << 2);
            h21 = h[b_temp_tmp_tmp - 1];
            tr = h21 - rt2r;
            s = (fabs(tr) + fabs(h12)) + fabs(h[b_temp_tmp_tmp]);
            h22 = h[b_temp_tmp_tmp] / s;
            iy = ix + (ix << 2);
            v[0] = (h22 * h[iy - 1] + tr * (tr / s)) - h11 * (h12 / s);
            v[1] = h22 * (((h21 + h[iy]) - rt1r) - rt2r);
            v[2] = h22 * h[iy + 1];
            s = (fabs(v[0]) + fabs(v[1])) + fabs(v[2]);
            v[0] /= s;
            v[1] /= s;
            v[2] /= s;
            if ((ix == k + 1) ||
                (fabs(h[ix - 1]) * (fabs(v[1]) + fabs(v[2])) <=
                 2.2204460492503131E-16 * fabs(v[0]) *
                     ((fabs(h[0]) + fabs(h[b_temp_tmp_tmp - 1])) +
                      fabs(h[iy])))) {
              exitg3 = true;
            } else {
              ix--;
            }
          }
          for (c_i = ix; c_i <= b_i; c_i++) {
            double t1;
            iy = (b_i - c_i) + 2;
            if (iy >= 3) {
              iy = 3;
            }
            if (c_i > ix) {
              b_temp_tmp_tmp = (((c_i - 2) << 2) + c_i) - 1;
              for (i = 0; i < iy; i++) {
                v[i] = h[b_temp_tmp_tmp + i];
              }
            }
            h11 = v[0];
            t1 = b_xzlarfg(iy, &h11, v);
            if (c_i > ix) {
              b_temp_tmp_tmp = c_i + ((c_i - 2) << 2);
              h[b_temp_tmp_tmp - 1] = h11;
              h[b_temp_tmp_tmp] = 0.0;
              if (c_i < b_i) {
                h[c_i + 1] = 0.0;
              }
            } else if (ix > k + 1) {
              h[c_i - 1] *= 1.0 - t1;
            }
            rt2r = v[1];
            rt1r = t1 * v[1];
            if (iy == 3) {
              tr = v[2];
              h22 = t1 * v[2];
              for (i = c_i; i < 5; i++) {
                b_temp_tmp_tmp = c_i + ((i - 1) << 2);
                h11 = h[b_temp_tmp_tmp - 1];
                h12 = h[b_temp_tmp_tmp];
                h21 = h[b_temp_tmp_tmp + 1];
                s = (h11 + rt2r * h12) + tr * h21;
                h11 -= s * t1;
                h[b_temp_tmp_tmp - 1] = h11;
                h12 -= s * rt1r;
                h[b_temp_tmp_tmp] = h12;
                h21 -= s * h22;
                h[b_temp_tmp_tmp + 1] = h21;
              }
              if (c_i + 3 <= b_i + 1) {
                b_temp_tmp_tmp = c_i;
              } else {
                b_temp_tmp_tmp = b_i - 2;
              }
              b_temp_tmp_tmp = (unsigned char)(b_temp_tmp_tmp + 3);
              for (i = 0; i < b_temp_tmp_tmp; i++) {
                iy = i + ((c_i - 1) << 2);
                h11 = h[iy];
                temp_tmp_tmp = i + (c_i << 2);
                h12 = h[temp_tmp_tmp];
                ix_tmp = i + ((c_i + 1) << 2);
                h21 = h[ix_tmp];
                s = (h11 + rt2r * h12) + tr * h21;
                h11 -= s * t1;
                h[iy] = h11;
                h12 -= s * rt1r;
                h[temp_tmp_tmp] = h12;
                h21 -= s * h22;
                h[ix_tmp] = h21;
              }
              for (i = iloz; i <= ihiz; i++) {
                b_temp_tmp_tmp = (i + ((c_i - 1) << 2)) - 1;
                h11 = z[b_temp_tmp_tmp];
                iy = (i + (c_i << 2)) - 1;
                h12 = z[iy];
                temp_tmp_tmp = (i + ((c_i + 1) << 2)) - 1;
                h21 = z[temp_tmp_tmp];
                s = (h11 + rt2r * h12) + tr * h21;
                h11 -= s * t1;
                z[b_temp_tmp_tmp] = h11;
                h12 -= s * rt1r;
                z[iy] = h12;
                h21 -= s * h22;
                z[temp_tmp_tmp] = h21;
              }
            } else if (iy == 2) {
              for (i = c_i; i < 5; i++) {
                b_temp_tmp_tmp = c_i + ((i - 1) << 2);
                h11 = h[b_temp_tmp_tmp - 1];
                h12 = h[b_temp_tmp_tmp];
                s = h11 + rt2r * h12;
                h11 -= s * t1;
                h[b_temp_tmp_tmp - 1] = h11;
                h12 -= s * rt1r;
                h[b_temp_tmp_tmp] = h12;
              }
              b_temp_tmp_tmp = (unsigned char)(b_i + 1);
              for (i = 0; i < b_temp_tmp_tmp; i++) {
                iy = i + ((c_i - 1) << 2);
                h11 = h[iy];
                temp_tmp_tmp = i + (c_i << 2);
                h12 = h[temp_tmp_tmp];
                s = h11 + rt2r * h12;
                h11 -= s * t1;
                h[iy] = h11;
                h12 -= s * rt1r;
                h[temp_tmp_tmp] = h12;
              }
              for (i = iloz; i <= ihiz; i++) {
                b_temp_tmp_tmp = (i + ((c_i - 1) << 2)) - 1;
                h11 = z[b_temp_tmp_tmp];
                iy = (i + (c_i << 2)) - 1;
                h12 = z[iy];
                s = h11 + rt2r * h12;
                h11 -= s * t1;
                z[b_temp_tmp_tmp] = h11;
                h12 -= s * rt1r;
                z[iy] = h12;
              }
            }
          }
          its++;
        }
      }
      if (!converged) {
        info = b_i + 1;
        exitg1 = true;
      } else {
        if (l == b_i + 1) {
          wr[b_i] = h[b_i + (b_i << 2)];
          wi[b_i] = 0.0;
        } else if (l == b_i) {
          kdefl = b_i << 2;
          iy = b_i + kdefl;
          h11 = h[iy - 1];
          temp_tmp_tmp = (b_i - 1) << 2;
          ix_tmp = b_i + temp_tmp_tmp;
          h12 = h[ix_tmp];
          h21 = h[iy];
          wr[b_i - 1] = xdlanv2(&h[ix_tmp - 1], &h11, &h12, &h21, &wi[b_i - 1],
                                &tr, &h22, &rt2r, &rt1r);
          wr[b_i] = tr;
          wi[b_i] = h22;
          h[iy - 1] = h11;
          h[ix_tmp] = h12;
          h[iy] = h21;
          if (b_i + 1 < 4) {
            ix_tmp = ((b_i + 1) << 2) + b_i;
            b_temp_tmp_tmp = (unsigned char)(3 - b_i);
            for (i = 0; i < b_temp_tmp_tmp; i++) {
              iy = ix_tmp + (i << 2);
              h11 = h[iy];
              h12 = h[iy - 1];
              h[iy] = rt2r * h11 - rt1r * h12;
              h[iy - 1] = rt2r * h12 + rt1r * h11;
            }
          }
          if (b_i - 1 >= 1) {
            iy = (unsigned char)(b_i - 1);
            for (i = 0; i < iy; i++) {
              ix_tmp = kdefl + i;
              h11 = h[ix_tmp];
              b_temp_tmp_tmp = temp_tmp_tmp + i;
              h12 = h[b_temp_tmp_tmp];
              h[ix_tmp] = rt2r * h11 - rt1r * h12;
              h[b_temp_tmp_tmp] = rt2r * h12 + rt1r * h11;
            }
          }
          if (nz >= 1) {
            ix = (temp_tmp_tmp + iloz) - 1;
            iy = (kdefl + iloz) - 1;
            ix_tmp = (unsigned char)nz;
            for (i = 0; i < ix_tmp; i++) {
              b_temp_tmp_tmp = iy + i;
              h11 = z[b_temp_tmp_tmp];
              temp_tmp_tmp = ix + i;
              h12 = z[temp_tmp_tmp];
              z[b_temp_tmp_tmp] = rt2r * h11 - rt1r * h12;
              z[temp_tmp_tmp] = rt2r * h12 + rt1r * h11;
            }
          }
        }
        kdefl = 0;
        b_i = l - 2;
      }
    }
    for (i = 0; i < 2; i++) {
      for (c_i = i + 3; c_i < 5; c_i++) {
        h[(c_i + (i << 2)) - 1] = 0.0;
      }
    }
  }
  return info;
}

/*
 * File trailer for xdlahqr.c
 *
 * [EOF]
 */
