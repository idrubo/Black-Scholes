# To compute the Black-Scholes equation.

check:
	make -C test check

build:
	make -C test build

notes:
	make -C notebook

.PHONY: check build notes clean

clean:
	make -C notebook clean
	make -C test clean
	rm -f core

