/* copyright (c) 2026 lluis sala masdemont. all rights reserved. */

/* To write unit tests. */

#include "test.h"

void check (int condition)
{
  if (condition)
  {
    cprintf (Green, "Passed.\n");
    return;
  }

  cprintf (Red, "Failed !!!\n");

  exit (ERROR);
}

