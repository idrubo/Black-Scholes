/* Copyright (c) 2026 Lluis Sala Masdemont. All Rights Reserved. */

/* To print to the console with nice colors. */

#include "terminal.h"

void cprintf (const char * color, const char * tmpl, ...)
{
  va_list msg;

  va_start (msg, tmpl);

  printf("%s", color);
  vprintf (tmpl, msg);
  printf("%s", Reset);

  va_end (msg);
}

