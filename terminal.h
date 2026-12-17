/* Copyright (c) 2026 Lluis Sala Masdemont. All Rights Reserved. */

/* To print to the console with nice colors. */

#ifndef terminal_h
#define terminal_h

#include <stdio.h>
#include <stdarg.h>

#define esc_char "\033"
#define CSI esc_char "["

#define white_seq  "1;37"
#define yellow_seq "1;33"
#define red_seq    "1;31"
#define green_seq  "1;32"
#define blue_seq   "1;34"

#define reset_seq "0"

#define color_final "m"

#define White  CSI  white_seq color_final
#define Yellow CSI yellow_seq color_final
#define Red    CSI    red_seq color_final
#define Green  CSI  green_seq color_final
#define Blue   CSI   blue_seq color_final
#define Reset  CSI  reset_seq color_final

void cprintf (const char * color, const char * tmpl, ...);

#endif /* terminal_h */

