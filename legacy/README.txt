The original 2002 makefiles, kept for reference only. They expect the original
directory layout and compilers, and do not build the current source.

  makefile         dmake; contains ML/I macros that turn it into gnu-makefile
  gnu-makefile     GNU make, generated from makefile
  n-makefile       Microsoft nmake, generated from makefile
  dmake2nmake.ml1  the ML/I macros that generate n-makefile
  tests-makefile   dmake makefile for the test suite
