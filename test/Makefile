# To test Black-Scholes equation.

CFLAGS := -Wall -g -O2
LDLIBS := -lm
VPATH  := ../

bsTst := bsTst

check: build TrainRun

build:
	$(MAKE) -j $(bsTst)

TrainRun: $(bsTst)
	./$(bsTst)

# For BS.
bsH := bs.h system.h precision.h terminal.h error.h
bsC := ../bs.c ../system.c ../precision.c ../terminal.c

# To compile all tests.
%: %.c
	@echo "$(CC) $@ "
	@$(CC) $(CFLAGS) $< $(src) -o $@ $(LDLIBS)

bsTstH := $(bsH) test.h dbg.h
bsTstC := $(bsC) test.c ../dbg.c
src := $(bsTstC)

$(bsTst): $(bsTst).c $(bsTstC) $(bsTstH)

.PHONY: check build TrainRun clean

clean:
	rm -f $(bsTst)
	rm -f core

