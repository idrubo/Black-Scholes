/* copyright (c) 2026 lluis sala masdemont. all rights reserved. */

/* To compute the Black-Scholes equation. */

#include "bs.h"

/* Analytical solution. */

inline unsigned toInt (double x)
{
  return (unsigned) x + 1;
}

/*
 * Normal cumulative distribution function.
 *
 * C gives the error function that can be transformed to the normal
 * accumulative function like:
 *
 *                               /           \
 *      x - μ       1            |   x - μ   |
 * Φ ( ------- ) = --- ( 1 + erf | --------- | )
 *        σ         2            |      ---  |
 *                               \  σ \/ 2   /
 *
 */
double N (double x, double mu, double sigma)
{
  double F;

  if (x >= 0.0)
    F = 0.5 * (1 + erf ((x - mu) / (sigma * M_SQRT2)));
  else
    F = 1.0 - 0.5 * (1 + erf ((-x - mu) / (sigma * M_SQRT2)));

  return F;
}

/*
 * The Black-Scholes equation analytical solution is:
 *
 *                          -r (T - t)
 * W (S, t) = S N (d1) - K e           N (d2), where,
 *
 * W is the option price.
 * S is the underlaying stock price.
 * K is the strike price.
 * T is the maturity rate.
 * r is the risk-free rate.
 * N (d) is the normal distribution function.
 *
 * And finally:
 *
 *           S          1   2
 *       ln --- + (r + --- σ ) (T - t)
 *           K          2                              -------
 * d1 = -------------------------------, d2 = d1 - σ \/ T - t
 *                     -------
 *                 σ \/ T - t
 *
 * With σ being volatility, annualized standard deviation of log returns.
 */
double d1 (double S, double K, double T, double sigma, double r)
{
  double den, num;

  den = log (S / K) + (r + 0.5 * sigma * sigma) * T;
  num = sigma * sqrt (T);

  return den / num;
}

double d2 (double d1, double sigma, double T)
{
  return d1 - sigma * (sqrt (T));
}

/*
 * Black-scholes formula for call options:
 *
 *                          -r (T - t)
 * W (S, t) = S N (d1) - K e           N (d2).
 */
double Call (double S, double K, double T, double sigma, double r)
{
  double da, db, Nda, Ndb;
  double W;

  da = d1 (S, K, T, sigma, r);
  db = d2 (da, sigma, T);

  Nda = N (da, 0.0, 1.0);
  Ndb = N (db, 0.0, 1.0);

  W = S * Nda - K * exp (-r * T) * Ndb;

  return W;
}

/*
 * Black-scholes formula for put options:
 *
 *                -r (T - t)
 * W (S, t) =  K e           N (-d2) - S N (-d1) 
 */
double Put (double S, double K, double T, double sigma, double r)
{
  double da, db, Nda, Ndb;
  double W;

  da = d1 (S, K, T, sigma, r);
  db = d2 (da, sigma, T);

  Nda = N (-da, 0.0, 1.0);
  Ndb = N (-db, 0.0, 1.0);

  W = K * exp (-r * T) * Ndb - S * Nda;

  return W;
}

/* Finite differences algorithm. */

void prnU (double * u, double I)
{
  unsigned long i;
  unsigned long uI = (unsigned long) I;

  for (i = 0lu; i < uI; i++)
    printf ("%5.3f, ", u [i]);

  printf ("%5.3f\n", u [uI]);
}

inline double max (double x, double y)
{
  if (x < y) return y;

  return  x;
}

double lerp (struct grid * SG, double * u0, double x)
{
  double i;
  double x0, y0, x1, y1;

  for (i = 0.0; i <= SG->I; i++)
    if ((i * SG->dS) >= 100.0) break;

  x0 = (i - 1.0) * SG->dS;
  x1 = i * SG->dS;
  y0 = u0 [(unsigned long) (i - 1.0)];
  y1 = u0 [(unsigned long) i];

  return (y0 + (x - x0) * (y1 - y0) / (x1 - x0));
}

void setSgrid (struct grid * SG, double S0, double S1, double I, double T, double sigma)
{
  SG->S0 = S0, SG->S1 = S1, SG->I = I;
  SG->dS = (SG->S1 - SG->S0) / SG->I;

  /*
   * For the von Neumann convergence criteria, Δt ≤ (ΔS)²/(σ²·Smax²),
   * we choose,
   *
   *       1      (ΔS)²
   * Δt = --- ------------
   *       2   (σ²·Smax²)
   *
   * and so,
   *
   * J = int (T / dt)
   */
  SG->T = T;
  SG->dt = 0.5 * SG->dS * SG->dS / (sigma * sigma * SG->S1 * SG->S1);
  SG->J = (double) ((int) (T / SG->dt));  /* We declared SG->J as a double. */
}

void allocU (double ** u0, double ** u1, size_t s)
{
  xmalloc (u0, s);
  xmalloc (u1, s);
  memset (* u1, 0, s);
}

/* For a call. */

void setUcall (double ** u0, double ** u1, struct grid * SG, double K)
{
  double i;
  unsigned long ui;

  size_t s = (SG->I + 1) * sizeof (double);

  allocU (u0, u1, s);

  (* u0) [0lu] = 0.0;
  /*
   * We have now to compute max (S - K, 0)
   */
  for (i = 1.0; i <= SG->I; i++)
  {
    ui = (unsigned long) i;
    (* u0) [ui] = max (i * SG->dS - K, 0.0);
  }
}

/*
 * Finite differences explicit method.
 *
 * The Black-Scholes equation is written as:
 *
 *        ∂u         ∂u     1          ∂²u
 * r u = ---- + r S ---- + --- (σ S)² -----
 *        ∂t         ∂S     2          ∂S²
 *
 * with u = u (S, t) over a rectangle S0 <= S <= S1, 0 <= t <= T,
 * r, σ are arbitrary constants. Its boundary conditions are:
 *
 * u (S, T) = max (S - K, 0), for S0 <= S <= S1, K is the strike price.
 *
 * u (0, t) = 0,                   for 0 <= t <= T
 *                     -r (T - t)
 * u (S1, t) = S1 - K e          ,  "  0 <= t <= T
 *
 * We discretize u the following way:
 *
 * u    = u (i·dS, T - j·dt), for 0 <= i <= N, 0 <= j <= M
 *  i,j
 *
 *                 S1 - S0         T
 * and with, ds = ---------, dt = ---
 *                    N            M
 *
 * Applying the finite differences method to the Black-Scholes equation, we
 * get:
 *
 *              1            1
 * u      = (- --- r i dt + --- (σ i)² dt) u      +
 *  i,j+1       2            2              i-1,j
 *
 *        + (1 - r dt - (σ i)² dt) u    +
 *                                  i,j
 *
 *            1            1
 *        + (--- r i dt + --- (σ i)² dt) u
 *            2            2              i+1,j
 * Or
 *
 * u      = a u      + b u    + c u
 *  i,j+1      i-1,j      i,j      i+1,j
 */

double expCall (double S, double K, double T, double r, double sigma)
{
  double i, j; /* i keeps track of space steps and j of time steps. */

  /* Tou build the grid. */
  unsigned long S0 = 0.0, S1 = 3.0 * S, I = 4.0e3;
  struct grid SG;

  /* Equation coefficients. */
  double a, b, c;
  double t;
  /* Option value. */
  double * u0, * u1, * uSwp;
  /* Convenience value for u0 and u1 subscripts. */
  unsigned long ui;
  /* Option value. */
  double C;

  setSgrid (& SG, S0, S1, I, T, sigma);

  /*
   * We first need to compute the boudary conditions for u (S, T)
   *
   * u    = max (S - K, 0), ..., u    = max (S - K, 0)
   *  1,0                         I,0
   */
  setUcall (& u0, & u1, & SG, K);

  for (j = 1.0; j <= SG.J; j++)
  {
    t = T - j * SG.dt;
    /* Boundary conditions. */
    ui = (unsigned long) SG.I;
    u1 [0lu] = 0.0;
    u1 [ui] = SG.S1 - K * exp (-r * (T - t));

    for (i = 1.0; i < SG.I; i++)
    {
      ui = (unsigned long) i;

      a = -0.5 * r * i * SG.dt + 0.5 * sigma * sigma * i * i * SG.dt;
      b = 1.0 - r * SG.dt - sigma * sigma * i * i * SG.dt;
      c = 0.5 * r * i * SG.dt + 0.5 * sigma * sigma * i * i * SG.dt;

      u1 [ui] = a * u0 [ui - 1lu] + b * u0 [ui] + c * u0 [ui + 1lu];

    }
    uSwp = u0, u0 = u1, u1 = uSwp;
  }

  /* We extrapolate the value of the call. */
  C = lerp (& SG, u0, S);

  free (u0);
  free (u1);

  return C;
}

/* For a put. */

void setUput (double ** u0, double ** u1, struct grid * SG, double K)
{
  double i;
  unsigned long ui;

  size_t s = (SG->I + 1) * sizeof (double);

  allocU (u0, u1, s);

  (* u0) [0lu] = 0.0;
  /*
   * We have now to compute max (S - K, 0)
   */
  for (i = 1.0; i <= SG->I; i++)
  {
    ui = (unsigned long) i;
    (* u0) [ui] = max (K - i * SG->dS, 0.0);
  }
}

double expPut (double S, double K, double T, double r, double sigma)
{
  double i, j; /* i keeps track of space steps and j of time steps. */

  /* Tou build the grid. */
  unsigned long S0 = 0.0, S1 = 3.0 * S, I = 4.0e3;
  struct grid SG;

  /* Equation coefficients. */
  double a, b, c;
  double t;
  /* Option value. */
  double * u0, * u1, * uSwp;
  /* Convenience value for u0 and u1 subscripts. */
  unsigned long ui;
  /* Option value. */
  double P;

  setSgrid (& SG, S0, S1, I, T, sigma);

  /*
   * We first need to compute the boudary conditions for u (S, T)
   *
   * u    = max (S - K, 0), ..., u    = max (S - K, 0)
   *  1,0                         I,0
   */
  setUput (& u0, & u1, & SG, K);

  for (j = 1.0; j <= SG.J; j++)
  {
    t = T - j * SG.dt;

    /* Boundary conditions. */
    ui = (unsigned long) SG.I;
    u1 [0lu] = K * exp (-r * (T - t));
    u1 [ui] = 0.0;

    for (i = 1.0; i < SG.I; i++)
    {
      ui = (unsigned long) i;

      a = -0.5 * r * i * SG.dt + 0.5 * sigma * sigma * i * i * SG.dt;
      b = 1.0 - r * SG.dt - sigma * sigma * i * i * SG.dt;
      c = 0.5 * r * i * SG.dt + 0.5 * sigma * sigma * i * i * SG.dt;

      u1 [ui] = a * u0 [ui - 1lu] + b * u0 [ui] + c * u0 [ui + 1lu];

    }
    uSwp = u0, u0 = u1, u1 = uSwp;
  }

  /* We extrapolate the value of the call. */
  P = lerp (& SG, u0, S);

  free (u0);
  free (u1);

  return P;
}

