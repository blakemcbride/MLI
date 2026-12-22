# ML/I macro processor

ML/I (the "I" is a Roman numeral, so "ML one") is a general-purpose macro
processor designed by P.J. Brown at Cambridge in the 1960s. Its macros do not
have to look like function calls: you describe the syntax you want to
recognize, and ML/I finds it in the text and replaces it. That makes it suitable
for adding new notation to an existing language.

This repository holds Parzival Herzog's 2002 C implementation of ML/I (version
AIE, August 1971), updated to build on current 64-bit systems.

ML/I is not related to the ML programming language or to machine learning.

## Example

`example.ml1`:

```
MCSKIP MT,{}
MCSKIP DT,""
MCSKIP DT,/ WITH * * WITH /
MCINS ?.
MCDEF unless ( ) AS {if (!(?A2.))}
MCDEF repeat times ; AS {for (int i = 0; i < ?A1.; i++) ?A2.;}
unless (ready) wait();
repeat 10 times step();
puts("unless (ready)");  /* unless (ready) */
```

`./ml1 example.ml1` writes:

```c
if (!(ready)) wait();
for (int i = 0; i < 10; i++) step();
puts("unless (ready)");  /* unless (ready) */
```

The first three lines define quotes for macro bodies, and tell ML/I to leave C
strings and comments alone. `MCINS` chooses the notation for inserting arguments:
`?A1.` is the first argument. The two `MCDEF` lines define the new statements.

There are more in [`examples/`](examples).

## Building

You need GNU make and gcc or clang.

```sh
make            # builds ./ml1
make test       # runs the test suite
```

It is developed on 64-bit Linux. For a 32-bit build use
`make CPPFLAGS=-m32 LDFLAGS=-m32`.

## Usage

```
ml1 [ -h | -v | -w size | -d debugfile | -bo | -o outfile | infile ]...
```

| Option | Meaning |
|---|---|
| `-o file` | Output file. May be repeated; macros choose which files to write to. |
| `-d file` | Send messages to a file instead of standard error. |
| `-w n` | Workspace size in cells (default 32768). |
| `-bo` | Write output in binary mode. |
| `-v`, `-h` | Version, help. |

Input files are read in order, so macro definitions usually go in a file of their
own: `ml1 macros.ml1 source.txt -o result.txt`. With no files, `ml1` reads
standard input and writes standard output. The exit status is nonzero if the
macro process had errors.

## Documentation

- [`doc/UserMan.html`](doc/UserMan.html): the User's Manual, the full language
  reference. Chapter 7 works well as a tutorial.
- [`doc/ml1.html`](doc/ml1.html): manual page for this implementation, including
  the system variables and where it differs from the User's Manual.
- [`doc/Tutorial.html`](doc/Tutorial.html): a tutorial, unfinished.
- [`doc/TheMLIMacroProcessor.html`](doc/TheMLIMacroProcessor.html): Brown's 1967
  paper.
- [`doc/history/`](doc/history): Brown's introductory guide and the 2002 release
  announcement.

GitHub shows HTML files as source; clone the repository to read them in a browser.

## Comparison with M4

M4 is the standard Unix macro processor. The two differ mainly in what a macro
call can look like.

| | ML/I | M4 |
|---|---|---|
| Call syntax | Any pattern of delimiters you define, such as `repeat ... times ... ;` | `name` or `name(arg, arg)` |
| Arguments | Not evaluated until the macro inserts them | Expanded before the call, unless quoted |
| Result of a call | Not scanned again | Scanned again for more macros, unless quoted |
| Strings and comments in the text | You define "skips" for each kind, matching the host language | One comment style at a time; text in strings is expanded |
| Quoting | You define it, with as many kinds as you like | One pair of quotes at a time |
| Built-in macros | About 20, all starting with `MC`, and easily hidden | Many, with common names such as `index`, `len` and `define` |
| String functions | Substring and length only | Substring, search, transliteration; regular expressions in GNU M4 |
| File inclusion, shell commands | None; macros can switch between files given on the command line | Yes |
| Availability | You build it yourself | Installed or packaged on nearly every Unix system |

The example above in M4:

```
define(`unless', `if (!($1))')dnl
define(`repeat', `for (int i = 0; i < $1; i++) $2')dnl
unless(ready) wait();
repeat(10, step());
puts("unless(ready)");  /* unless(ready) */
```

```c
if (!(ready)) wait();
for (int i = 0; i < 10; i++) step();
puts("if (!(ready))");  /* if (!(ready)) */
```

The `repeat` statement has to become a function-style call, and the string and
the comment are changed along with the code.

**Use ML/I** to add statements or notation to a language, to translate one
notation to another, or to process text where strings and comments must be left
alone.

**Use M4** for configuration files and templates, when you need file inclusion,
shell access or string handling, or when others must be able to run your macros
without installing anything.

Neither one parses the host language. Both work on text alone and know nothing
of its types or scopes.

## How it is built from itself

ML/I is written in "L", a small language made for the purpose. ML/I macros
translate L into the target language, so ML/I is used to port ML/I:

```
src/midata.l + src/micode.l  --(ml1 with src/Lmap.ml1)-->  src/miData.h + src/miLogic.c
```

The generated C is checked in, so an existing ML/I is not needed to build it.
After changing the L source or `Lmap.ml1`, run `make regen` and then `make`.
`make selfcheck` confirms that `ml1` reproduces its own C source exactly.

## Changes from the 2002 release

- Builds and runs as a 64-bit program, without compiler warnings.
- Macro-time division is correct. The original gave `1/3 = -1`, and did not round
  negative results down as the User's Manual specifies.
- Smaller fixes to multiple output files and error messages.

See [`src/ChangeLog.txt`](src/ChangeLog.txt). The first commit in this repository
holds the original files, with their contents unchanged.

## Credits and license

- P.J. Brown, University of Cambridge and later the University of Kent: design of
  ML/I and its L source.
- Parzival Herzog, Five Doves Software Inc.: the C implementation and the HTML
  documentation.
- Blake McBride: the 64-bit port.

ML/I is free software under the GNU General Public License, version 2 or (at your
option) any later version. See [`LICENSE`](LICENSE) and [`COPYRIGHT`](COPYRIGHT).
