/* Copyright (c) 2026 Lluis Sala Masdemont. All Rights Reserved. */

/* To print to the console with nice colors. */

#include "dbg.h"

void prnVar (const char * name, const char * tpl, ...)
{
  va_list var;

  va_start (var, tpl);

  cprintf (Blue, "%s: ", name);

  vprintf (tpl, var);

  va_end (var);
}

