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

