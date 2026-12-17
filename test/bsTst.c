/* copyright (c) 2026 lluis sala masdemont. all rights reserved. */

/* To test neuron training. */

#include "../bs.h"
#include "../precision.h"
#include "test.h"

int d1Tst (void);
int d2Tst (void);
int NTst (void);

int CallTst (void);
int PutTst (void);

int expCallTst (void);
int expPutTst (void);

int d1Tst (void)
{
  double S = 100.0, K = 100.0, T = 1.0, sigma = 0.2, r = 0.05;
  double da;

  double expd1 = 0.35000000000000003;

  cprintf (Blue, "\nd1, constant.\n");

  da = d1 (S, K, T, sigma, r);

  if (! equal (expd1, da)) return false;

  return true;
}

int d2Tst (void)
{
  double S = 100.0, K = 100.0, T = 1.0, sigma = 0.2, r = 0.05;
  double da, db;

  double expd2 = 0.15000000000000002;

  cprintf (Blue, "\nd2, constant.\n");

  da = d1 (S, K, T, sigma, r);
  db = d2 (da, sigma, T);

  if (! equal (expd2, db)) return false;

  return true;
}

int NTst (void)
{
  double d1 = 0.35, d2 = 0.15;
  double expN1 = 0.63683065117561899, expN2 = 0.55961769237024250;

  cprintf (Blue, "\nN, normal cumulative distribution function.\n");

  if (! equal (expN1, N (d1, 0.0, 1.0))) return false;
  if (! equal (expN2, N (d2, 0.0, 1.0))) return false;

  expN1 = 0.36316934882438101, expN2 = 0.44038230762975750;

  if (! equal (expN1, N (-d1, 0.0, 1.0))) return false;
  if (! equal (expN2, N (-d2, 0.0, 1.0))) return false;

  return true;
}

int CallTst (void)
{
  double S = 100.0, K = 100.0, T = 1.0, sigma = 0.2, r = 0.05;
  double C;

  double expC = 10.45058357218556466;

  cprintf (Blue, "\nCall contract value.\n");

  C = Call (S, K, T, sigma, r);

  if (! equal (expC, C)) return false;

  return true;
}

int PutTst (void)
{
  double S = 100.0, K = 100.0, T = 1.0, sigma = 0.2, r = 0.05;
  double P;

  double expP = 5.57352602225697069;

  cprintf (Blue, "\nPut contract value.\n");

  P = Put (S, K, T, sigma, r);

  if (! equal (expP, P)) return false;

  return true;
}

int expCallTst (void)
{
  double S = 100.0, K = 100.0, T = 1.0, sigma = 0.2, r = 0.05;
  double C;

  double expC = 10.45058357218556466;
  double Eps = 1.0e-4;

  cprintf (Blue, "\nExplicit algorithm call value.\n");

  C = expCall (S, K, T, r, sigma);

  if (fabs (expC - C) > Eps) return false;

  return true;
}

int expPutTst (void)
{
  double S = 100.0, K = 100.0, T = 1.0, sigma = 0.2, r = 0.05;
  double P;

  double expP = 5.57352602225697069;
  double Eps = 1.0e-4;

  cprintf (Blue, "\nExplicit algorithm put value.\n");

  P = expPut (S, K, T, r, sigma);

  if (fabs (expP - P) > Eps) return false;

  return true;
}

int main (void)
{
  check (d1Tst ());
  check (d2Tst ());

  check (NTst ());

  check (CallTst ());
  check (PutTst ());

  check (expCallTst ());
  check (expPutTst ());

  return 0;
}

