/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xzsteqr.c
 *
 * MATLAB Coder version            : 25.2
 * C/C++ source code generated on  : 11-Sep-2026 14:41:24
 */

/* Include Files */
#include "xzsteqr.h"
#include "rt_nonfinite.h"
#include "xdlaev2.h"
#include "xzlartg.h"
#include "xzlascl.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Declarations */
static void b_rotateRight(int n, double z[16], int iz0, const double cs[6],
                          int ic0, int is0);

static void rotateRight(int n, double z[16], int iz0, const double cs[6],
                        int ic0, int is0);

/* Function Definitions */
/*
 * Arguments    : int n
 *                double z[16]
 *                int iz0
 *                const double cs[6]
 *                int ic0
 *                int is0
 * Return Type  : void
 */
static void b_rotateRight(int n, double z[16], int iz0, const double cs[6],
                          int ic0, int is0)
{
  int j;
  for (j = 0; j <= n - 2; j++) {
    double ctemp;
    double stemp;
    int offsetj;
    int offsetjp1;
    ctemp = cs[(ic0 + j) - 1];
    stemp = cs[(is0 + j) - 1];
    offsetj = ((j << 2) + iz0) - 2;
    offsetjp1 = (((j + 1) << 2) + iz0) - 2;
    if ((ctemp != 1.0) || (stemp != 0.0)) {
      double d;
      double temp;
      temp = z[offsetjp1 + 1];
      d = z[offsetj + 1];
      z[offsetjp1 + 1] = ctemp * temp - stemp * d;
      d = stemp * temp + ctemp * d;
      z[offsetj + 1] = d;
      temp = z[offsetjp1 + 2];
      d = z[offsetj + 2];
      z[offsetjp1 + 2] = ctemp * temp - stemp * d;
      d = stemp * temp + ctemp * d;
      z[offsetj + 2] = d;
      temp = z[offsetjp1 + 3];
      d = z[offsetj + 3];
      z[offsetjp1 + 3] = ctemp * temp - stemp * d;
      d = stemp * temp + ctemp * d;
      z[offsetj + 3] = d;
      temp = z[offsetjp1 + 4];
      d = z[offsetj + 4];
      z[offsetjp1 + 4] = ctemp * temp - stemp * d;
      d = stemp * temp + ctemp * d;
      z[offsetj + 4] = d;
    }
  }
}

/*
 * Arguments    : int n
 *                double z[16]
 *                int iz0
 *                const double cs[6]
 *                int ic0
 *                int is0
 * Return Type  : void
 */
static void rotateRight(int n, double z[16], int iz0, const double cs[6],
                        int ic0, int is0)
{
  int i;
  int j;
  i = n - 1;
  for (j = i; j >= 1; j--) {
    double ctemp;
    double stemp;
    int offsetj;
    int offsetjp1;
    ctemp = cs[(ic0 + j) - 2];
    stemp = cs[(is0 + j) - 2];
    offsetj = (((j - 1) << 2) + iz0) - 2;
    offsetjp1 = ((j << 2) + iz0) - 2;
    if ((ctemp != 1.0) || (stemp != 0.0)) {
      double d;
      double temp;
      temp = z[offsetjp1 + 1];
      d = z[offsetj + 1];
      z[offsetjp1 + 1] = ctemp * temp - stemp * d;
      d = stemp * temp + ctemp * d;
      z[offsetj + 1] = d;
      temp = z[offsetjp1 + 2];
      d = z[offsetj + 2];
      z[offsetjp1 + 2] = ctemp * temp - stemp * d;
      d = stemp * temp + ctemp * d;
      z[offsetj + 2] = d;
      temp = z[offsetjp1 + 3];
      d = z[offsetj + 3];
      z[offsetjp1 + 3] = ctemp * temp - stemp * d;
      d = stemp * temp + ctemp * d;
      z[offsetj + 3] = d;
      temp = z[offsetjp1 + 4];
      d = z[offsetj + 4];
      z[offsetjp1 + 4] = ctemp * temp - stemp * d;
      d = stemp * temp + ctemp * d;
      z[offsetj + 4] = d;
    }
  }
}

/*
 * Arguments    : double d[4]
 *                double e[3]
 *                double z[16]
 * Return Type  : int
 */
int xzsteqr(double d[4], double e[3], double z[16])
{
  double work[6];
  double g_tmp;
  double r;
  double s;
  double temp;
  int i;
  int ii;
  int info;
  int jtot;
  int l1;
  info = 0;
  for (i = 0; i < 6; i++) {
    work[i] = 0.0;
  }
  jtot = 0;
  l1 = 1;
  int exitg1;
  do {
    exitg1 = 0;
    if (l1 > 4) {
      for (ii = 0; ii < 3; ii++) {
        double p;
        int k;
        k = ii;
        p = d[ii];
        for (i = ii + 2; i < 5; i++) {
          temp = d[i - 1];
          if (temp < p) {
            k = i - 1;
            p = temp;
          }
        }
        if (k != ii) {
          int ix;
          d[k] = d[ii];
          d[ii] = p;
          ix = ii << 2;
          k <<= 2;
          temp = z[ix];
          z[ix] = z[k];
          z[k] = temp;
          temp = z[ix + 1];
          z[ix + 1] = z[k + 1];
          z[k + 1] = temp;
          temp = z[ix + 2];
          z[ix + 2] = z[k + 2];
          z[k + 2] = temp;
          temp = z[ix + 3];
          z[ix + 3] = z[k + 3];
          z[k + 3] = temp;
        }
      }
      exitg1 = 1;
    } else {
      int l;
      int lend;
      int lendsv;
      int lsv;
      int m;
      bool exitg2;
      if (l1 > 1) {
        e[l1 - 2] = 0.0;
      }
      m = l1;
      exitg2 = false;
      while ((!exitg2) && (m < 4)) {
        temp = fabs(e[m - 1]);
        if (temp == 0.0) {
          exitg2 = true;
        } else if (temp <= sqrt(fabs(d[m - 1])) * sqrt(fabs(d[m])) *
                               2.2204460492503131E-16) {
          e[m - 1] = 0.0;
          exitg2 = true;
        } else {
          m++;
        }
      }
      l = l1 - 1;
      lsv = l1;
      lend = m;
      lendsv = m;
      l1 = m + 1;
      if (m != l + 1) {
        double anorm;
        int ix;
        int k;
        int n_tmp;
        n_tmp = m - l;
        if (n_tmp <= 0) {
          anorm = 0.0;
        } else {
          anorm = fabs(d[(l + n_tmp) - 1]);
          k = 0;
          exitg2 = false;
          while ((!exitg2) && (k <= n_tmp - 2)) {
            ix = l + k;
            temp = fabs(d[ix]);
            if (rtIsNaN(temp)) {
              anorm = rtNaN;
              exitg2 = true;
            } else {
              if (temp > anorm) {
                anorm = temp;
              }
              temp = fabs(e[ix]);
              if (rtIsNaN(temp)) {
                anorm = rtNaN;
                exitg2 = true;
              } else {
                if (temp > anorm) {
                  anorm = temp;
                }
                k++;
              }
            }
          }
        }
        ix = 0;
        if (!(anorm == 0.0)) {
          if (rtIsInf(anorm) || rtIsNaN(anorm)) {
            d[0] = rtNaN;
            d[1] = rtNaN;
            d[2] = rtNaN;
            d[3] = rtNaN;
            for (i = 0; i < 16; i++) {
              z[i] = rtNaN;
            }
            exitg1 = 1;
          } else {
            if (anorm > 2.2346346549904327E+153) {
              ix = 1;
              b_xzlascl(anorm, 2.2346346549904327E+153, n_tmp, d, l + 1);
              c_xzlascl(anorm, 2.2346346549904327E+153, n_tmp - 1, e, l + 1);
            } else if (anorm < 3.02546243347603E-123) {
              ix = 2;
              b_xzlascl(anorm, 3.02546243347603E-123, n_tmp, d, l + 1);
              c_xzlascl(anorm, 3.02546243347603E-123, n_tmp - 1, e, l + 1);
            }
            if (fabs(d[m - 1]) < fabs(d[l])) {
              lend = lsv;
              l = m - 1;
            }
            if (lend > l + 1) {
              int exitg4;
              do {
                exitg4 = 0;
                if (l + 1 != lend) {
                  m = l + 1;
                  exitg2 = false;
                  while ((!exitg2) && (m < lend)) {
                    temp = fabs(e[m - 1]);
                    if (temp * temp <=
                        4.9303806576313238E-32 * fabs(d[m - 1]) * fabs(d[m]) +
                            2.2250738585072014E-308) {
                      exitg2 = true;
                    } else {
                      m++;
                    }
                  }
                } else {
                  m = lend;
                }
                if (m < lend) {
                  e[m - 1] = 0.0;
                }
                if (m == l + 1) {
                  l++;
                  if (l + 1 > lend) {
                    exitg4 = 1;
                  }
                } else if (m == l + 2) {
                  d[l] = xdlaev2(d[l], e[l], d[l + 1], &temp, &work[l], &r);
                  d[l + 1] = temp;
                  work[l + 3] = r;
                  rotateRight(2, z, (l << 2) + 1, work, l + 1, l + 4);
                  e[l] = 0.0;
                  l += 2;
                  if (l + 1 > lend) {
                    exitg4 = 1;
                  }
                } else if (jtot == 120) {
                  exitg4 = 1;
                } else {
                  double c;
                  double g;
                  double p;
                  jtot++;
                  g = (d[l + 1] - d[l]) / (2.0 * e[l]);
                  temp = fabs(g);
                  if (temp < 1.0) {
                    temp = sqrt(temp * temp + 1.0);
                  } else if (temp > 1.0) {
                    r = 1.0 / temp;
                    temp *= sqrt(r * r + 1.0);
                  } else {
                    temp *= 1.4142135623730951;
                  }
                  if (!(g >= 0.0)) {
                    temp = -temp;
                  }
                  g = (d[m - 1] - d[l]) + e[l] / (g + temp);
                  s = 1.0;
                  c = 1.0;
                  p = 0.0;
                  k = m - 1;
                  for (i = k; i >= l + 1; i--) {
                    double b;
                    temp = e[i - 1];
                    b = c * temp;
                    c = xzlartg(g, s * temp, &s, &r);
                    if (i != m - 1) {
                      e[i] = r;
                    }
                    g = d[i] - p;
                    temp = (d[i - 1] - g) * s + 2.0 * c * b;
                    p = s * temp;
                    d[i] = g + p;
                    g = c * temp - b;
                    work[i - 1] = c;
                    work[i + 2] = -s;
                  }
                  rotateRight(m - l, z, (l << 2) + 1, work, l + 1, l + 4);
                  d[l] -= p;
                  e[l] = g;
                }
              } while (exitg4 == 0);
            } else {
              int exitg3;
              do {
                exitg3 = 0;
                if (l + 1 != lend) {
                  m = l + 1;
                  exitg2 = false;
                  while ((!exitg2) && (m > lend)) {
                    temp = fabs(e[m - 2]);
                    if (temp * temp <= 4.9303806576313238E-32 * fabs(d[m - 1]) *
                                               fabs(d[m - 2]) +
                                           2.2250738585072014E-308) {
                      exitg2 = true;
                    } else {
                      m--;
                    }
                  }
                } else {
                  m = lend;
                }
                if (m > lend) {
                  e[m - 2] = 0.0;
                }
                if (m == l + 1) {
                  l--;
                  if (l + 1 < lend) {
                    exitg3 = 1;
                  }
                } else if (m == l) {
                  d[l - 1] = xdlaev2(d[l - 1], e[l - 1], d[l], &temp,
                                     &work[m - 1], &r);
                  d[l] = temp;
                  work[m + 2] = r;
                  b_rotateRight(2, z, ((l - 1) << 2) + 1, work, m, m + 3);
                  e[l - 1] = 0.0;
                  l -= 2;
                  if (l + 1 < lend) {
                    exitg3 = 1;
                  }
                } else if (jtot == 120) {
                  exitg3 = 1;
                } else {
                  double c;
                  double g;
                  double p;
                  jtot++;
                  g_tmp = e[l - 1];
                  g = (d[l - 1] - d[l]) / (2.0 * g_tmp);
                  temp = fabs(g);
                  if (temp < 1.0) {
                    temp = sqrt(temp * temp + 1.0);
                  } else if (temp > 1.0) {
                    r = 1.0 / temp;
                    temp *= sqrt(r * r + 1.0);
                  } else {
                    temp *= 1.4142135623730951;
                  }
                  if (!(g >= 0.0)) {
                    temp = -temp;
                  }
                  g = (d[m - 1] - d[l]) + g_tmp / (g + temp);
                  s = 1.0;
                  c = 1.0;
                  p = 0.0;
                  for (i = m; i <= l; i++) {
                    double b;
                    temp = e[i - 1];
                    b = c * temp;
                    c = xzlartg(g, s * temp, &s, &g_tmp);
                    if (i != m) {
                      e[i - 2] = g_tmp;
                    }
                    g = d[i - 1] - p;
                    temp = (d[i] - g) * s + 2.0 * c * b;
                    p = s * temp;
                    d[i - 1] = g + p;
                    g = c * temp - b;
                    work[i - 1] = c;
                    work[i + 2] = s;
                  }
                  b_rotateRight((l - m) + 2, z, ((m - 1) << 2) + 1, work, m,
                                m + 3);
                  d[l] -= p;
                  e[l - 1] = g;
                }
              } while (exitg3 == 0);
            }
            if (ix == 1) {
              k = lendsv - lsv;
              b_xzlascl(2.2346346549904327E+153, anorm, k + 1, d, lsv);
              c_xzlascl(2.2346346549904327E+153, anorm, k, e, lsv);
            } else if (ix == 2) {
              k = lendsv - lsv;
              b_xzlascl(3.02546243347603E-123, anorm, k + 1, d, lsv);
              c_xzlascl(3.02546243347603E-123, anorm, k, e, lsv);
            }
            if (jtot >= 120) {
              if (e[0] != 0.0) {
                info = 1;
              }
              if (e[1] != 0.0) {
                info++;
              }
              if (e[2] != 0.0) {
                info++;
              }
              exitg1 = 1;
            }
          }
        }
      }
    }
  } while (exitg1 == 0);
  return info;
}

/*
 * File trailer for xzsteqr.c
 *
 * [EOF]
 */
