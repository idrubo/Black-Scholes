/* Copyright (c) 2026 Lluis Sala Masdemont. All Rights Reserved. */

/*
 * To solve a simple differential equation by the finite differences
 * method.
 */

#include "system.h"

void xmalloc (double ** v, size_t s)
{
  * v = malloc (s);
  if (* v == NULL)
  {
    printf ("Not enough memory.\n");
    exit (EXIT_FAILURE);
  }
}

