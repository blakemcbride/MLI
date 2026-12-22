# Makefile for the ML/I macro processor (GNU make, gcc or clang)
#
#   make           build ./ml1
#   make test      run the test suite
#   make regen     regenerate src/miLogic.c and src/miData.h from the L sources
#   make selfcheck check that ML/I reproduces its own checked-in C source
#   make clean     remove build products

CC     ?= cc
CFLAGS ?= -O2 -g -Wall -Wextra

# Required whatever CFLAGS is: ML/I stores pointers and integers in the same
# array of cells.
REQUIRED = -std=gnu11 -fno-strict-aliasing

LSRC = src/Lmap.ml1 src/midata.l src/micode.l

all: ml1

ml1: src/ml1.o src/miLogic.o
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

src/ml1.o: src/ml1.c src/ml1.h
	$(CC) $(REQUIRED) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

# Harmless warnings that come from translating L mechanically.
GENERATED = -Wno-unused-label -Wno-unused-variable -Wno-misleading-indentation \
	    -Wno-self-assign

src/miLogic.o: src/miLogic.c src/miData.h src/ml1.h
	$(CC) $(REQUIRED) $(CFLAGS) $(CPPFLAGS) $(GENERATED) -c -o $@ $<

test: ml1
	sh tests/run.sh

# Not automatic, because git does not preserve file times.
regen: ml1
	./ml1 -o miData.new -o miLogic.new $(LSRC)
	mv miData.new src/miData.h
	mv miLogic.new src/miLogic.c

selfcheck: ml1
	./ml1 -o miData.new -o miLogic.new $(LSRC)
	cmp miData.new src/miData.h
	cmp miLogic.new src/miLogic.c
	rm -f miData.new miLogic.new

clean:
	rm -f ml1 src/*.o miData.new miLogic.new
	rm -rf tests/out

.PHONY: all test regen selfcheck clean
