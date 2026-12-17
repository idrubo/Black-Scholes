/* Copyright (c) 2026 Lluis Sala Masdemont. All Rights Reserved. */

/* To set a default float precision. */

#ifndef precision_h
#define precision_h

#include <float.h>
#include <math.h>
#include <stdbool.h>

#define PREC_MULTIPLIER (1000.0f)

#define DEF_PREC (DBL_EPSILON * PREC_MULTIPLIER)

int equal (double x, double y);
int isZero (double x);

#endif

