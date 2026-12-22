# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

ML/I macro processor: Parzival Herzog's 2002 C implementation of P.J. Brown's ML/I, ported to 64-bit. See `README.md` for usage and background.

## Commands

```sh
make                       # build ./ml1
make test                  # all tests
sh tests/run.sh alter s    # only the named tests (needs ./ml1 built)
make regen && make         # after changing Lmap.ml1, micode.l or midata.l
make selfcheck             # ml1 must reproduce the checked-in generated C exactly
```

Before finishing a change to `src/`, also check the other configurations, with `make clean` between them: `CPPFLAGS=-DSwitchedReturn=1`, `CPPFLAGS=-m32 LDFLAGS=-m32`, and `CC=clang`. All build without warnings.

## Architecture

ML/I is written in "L", which ML/I macros translate to C (the "L-map"):

```
midata.l + micode.l  --(ml1 running Lmap.ml1)-->  miData.h + miLogic.c
miLogic.c + ml1.c (with ml1.h)  --(C compiler)-->  ml1
```

- `src/miLogic.c`, `src/miData.h`: **generated; do not edit.** Change the L source or `Lmap.ml1` and run `make regen`. Regeneration uses the existing `./ml1`, so keep a copy of a working one: a bad `Lmap.ml1` produces a broken `ml1`. Recover with `git checkout src/miLogic.c src/miData.h`.
- `src/micode.l`, `src/midata.l`: machine-independent logic and data, still as in the original. Prefer to leave them so.
- `src/ml1.c`: hand-written machine-dependent part: `main`, options, and the `md*` routines the logic calls.
- `src/ml1.h`: macros the generated C expands into (`indPT`, `move`, `call`, `ReturnFrom`, `read`, ...).

The generated code is one large function, `milogic()`. L subroutines are labels in it, with return addresses kept in variables: computed gotos by default, integer indices when `SwitchedReturn=1`.

All storage is one array of `cell` (`intptr_t`) holding characters, numbers and pointers interchangeably. Structs in `miData.h` are copied to and from it one cell per member, so every member must be exactly one cell. This also requires `-fno-strict-aliasing`.

System variables S1-S24 are `Svar[-n]` in `ml1.c`, and are documented in `doc/ml1.html`.

## Pitfalls

- `src/Lmap.ml1` is Latin-1: byte `0xA9` is its comment marker. Edit it only with tools that preserve raw bytes.
- Tests depend on exact whitespace and line numbers. Many provoke errors on purpose, so a nonzero exit from `ml1` is normal there. `SB` in test output means "should be".
- `doc/*.html` are generated from the `.mhtml` files, from within `doc/`: `../ml1 html.ml1 ml1.mhtml -o ml1.html`. The exception is `GNU-GPL.html`. `Tutorial.html` is slightly out of step with its source.
- `legacy/` holds the 2002 makefiles for reference; they do not work with the current layout.
