/* copyright (c) 2026 lluis sala masdemont. all rights reserved. */

/* To compute the Blck-Scholes equation. */

#include "../bs.h"

int main (void)
{
  /*
   * Canonical test case:
   * .- one-year at-the-money call
   * .- non-dividend stock
   * .- 20% volatility
   * .- 5% risk-free rate
   */
  double S = 100.0, K = 100.0, T = 1.0, sigma = 0.2, r = 0.05;
  double da, db, Nda, Ndb;
  double C, P;

  da = d1 (S, K, T, sigma, r);
  db = d2 (da, sigma, T);

  printf ("d1 (%3.0f, %3.0f, %1.0f, %3.1f, %4.2f) = %6.4f\n", S, K, T, sigma, r, da);
  printf ("d2 (%6.4f, %3.1f, %3.0f) = %6.4f\n", da, sigma, T, db);

  Nda = N (da, 0.0, 1.0);
  Ndb = N (db, 0.0, 1.0);

  printf ("N (%5.2f) = %6.4f\n", da, Nda);
  printf ("N (%5.2f) = %6.4f\n", db, Ndb);

  C = Call (S, K, T, sigma, r);

  printf ("C (%3.0f, %3.0f, %1.0f, %3.1f, %4.2f) = %9.7f\n", S, K, T, sigma, r, C);

  /*
   * With a put option:
   * .- one-year at-the-money put
   * .- non-dividend stock
   * .- 20% volatility
   * .- 5% risk-free rate
   */

  P = Put (S, K, T, sigma, r);

  printf ("P (%3.0f, %3.0f, %1.0f, %3.1f, %4.2f) = %6.4f\n", S, K, T, sigma, r, P);

  return 0;
}

