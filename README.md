Copyright (c) 2026 Lluis Sala Masdemont. All Rights Reserved.

# To Compute the Black-Scholes equation:

## 1.- Introduction.

It is an ANSI C program to compute the Black-Scholes equation. It uses the explicit
finite difference method. I have to say on my self-defence that it checks the
Von Neumann criteria to ensure the series converge. It also computes the equation
by the analytical solution, mostly for testing the finite differences solution.
The program has been tested on a Linux box and compiled with gcc.

## 2.- Compiling and running.

The executables are created on the "notebook/" directory, that has its own Makefile.
So compiling is trivial:

cd "notebook" ; make

There is a "test/" directory containing a very simple unit test. If you type

"make"

from the main directory it will compile and run the unit tests. The unit tests
also have its own Makefile.

Finally there is a Makefile on the main directory, just for convenience.

