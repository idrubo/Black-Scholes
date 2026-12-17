/* Copyright (c) 2026 Lluis Sala Masdemont. All Rights Reserved. */

/* To print to the console with nice colors. */

#ifndef dbg_h
#define dbg_h

#include "terminal.h"

#include <stdio.h>
#include <stdarg.h>

void prnVar (const char * name, const char * t, ...);

#endif /* dbg_h */

