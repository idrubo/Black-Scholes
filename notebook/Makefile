# To compute the Black-Scholes equation.

CFLAGS := -Wall -g -O2
LDLIBS := -lm

VPATH := ../ ../matrix/

options  := options
explicit := explicit

tgt := $(options) $(explicit)

all:
	@echo "Compiling ... "
	$(MAKE) -j $(tgt)
	@echo "... done."

# For BS.
bsH := bs.h system.h terminal.h error.h dbg.h
bsC := ../bs.c ../system.c ../precision.c ../terminal.c ../dbg.c

options: $(options).c $(bsC) $(bsH)
explicit: $(explicit).c $(bsC) $(bsH)

.PHONY: clean

clean:
	rm -f $(tgt)
	rm -f core

