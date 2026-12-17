/* Copyright (c) 2026 Lluis Sala Masdemont. All Rights Reserved. */

/* To compute the Blck-Scholes equation wit numeric methods. */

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
  double C, P;

  printf ("\nComputing a call ...\n");

  C = expCall (S, K, T, r, sigma);
  printf ("C = %6.4f\n", C);

  printf ("\n... done.\n");

  printf ("\nComputing a put ...\n");

  P = expPut (S, K, T, r, sigma);
  printf ("P = %6.4f\n", P);

  printf ("\n... done.\n");

  return 0;
}

