/* Copyright (c) 2026 Lluis Sala Masdemont. All Rights Reserved. */

/* To compute the Black-Scholes equation. */

#ifndef bs_h
#define bs_h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "system.h"
#include "precision.h"
#include "dbg.h"

struct grid
{
  double S0, S1, I, dS;
  double T, J, dt;
};

/* Analytical solution. */

unsigned toInt (double x);

double d1 (double S, double K, double T, double sigma, double r);
double d2 (double d1, double sigma, double T);

double N (double x, double mu, double sigma);

double Call (double S, double K, double T, double sigma, double r);
double Put (double S, double K, double T, double sigma, double r);

/* Finite differences algorithm. */

double max (double x, double y);
double lerp (struct grid * SG, double * u0, double x);
void setSgrid (struct grid * SG, double S0, double S1, double N, double T, double sigma);
void allocU (double ** u0, double ** u1, size_t s);
/* For a call. */
void setUcall (double ** u0, double ** u1, struct grid * SG, double K);
double expCall (double S, double K, double T, double r, double sigma);
/* For a put. */
void setUput (double ** u0, double ** u1, struct grid * SG, double K);
double expPut (double S, double K, double T, double r, double sigma);

#endif /* bs_h */

