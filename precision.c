/* Copyright (c) 2026 Lluis Sala Masdemont. All Rights Reserved. */

/* To check if two doubles are equal. */

#include "precision.h"

inline int equal (double x, double y)
{
  if (fabs (x - y) > DEF_PREC) return false;

  return true;
}

inline int isZero (double x)
{
  if (fabs (x) > DEF_PREC) return false;

  return true;
}

