/*
     The ML/I macro processor

     Copyright (C) 2002 Parzival Herzog
                   Five Doves Software Inc.
                   Winnipeg, Manitoba, Canada.

    This program is free software; you can redistribute it
    and/or modify it under the terms of the GNU General Public
    License as published by the Free Software Foundation;
    either version 2 of the License, or (at your option) any
    later version.

    This program is distributed in the hope that it will be
    useful, but WITHOUT ANY WARRANTY; without even the implied
    warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
    PURPOSE.  See the GNU General Public License for more
    details.

    You should have received a copy of the GNU General Public
    License along with this program; if not, write to the Free
    Software Foundation, Inc., 59 Temple Place, Suite 330,
    Boston, MA  02111-1307  USA
*/

/*   Main program and Target-specific procedures
     supporting the ML/I: L -> C map
*/

static const char CopyRight[] =
"ML/I macro processor - L version %s, compiled " __DATE__ "\n"
"Copyright (C) 2002, Parzival Herzog, Five Doves Software Inc., Winnipeg, Manitoba, Canada.\n"
"Copyright (C) 1967, 1971 P.J. Brown, University of Kent, United Kingdom.\n\n"
"ML/I comes with ABSOLUTELY NO WARRANTY. It may be redistributed only under\n"
"the terms of the GNU General Public Licence.\n\n\n";

struct x_x_x {
/* Cause a compile-time error (negative array dimension) if the basic
   architectural assumption of this ML/I implementation does not hold.
*/
    int ShouldHaveOneElement[-1+2*(sizeof(int) == sizeof(int*) && sizeof(void*) == sizeof(int*))];
};

/* Note to developers:
   This program is written in ANSI C, using only ANSI C
   standard library calls, and POSIX system calls. Any
   non-standard adjustments required to adapt the program
   to some non-conforming environment should be coded
   entirely within this module, preferably with conditionally
   defined macros, so that the code as a whole is free of
   conditional pre-processing directives.
*/

#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include <time.h>
#define TickUnit "seconds"
#ifdef CLOCKS_PER_SEC
    #define ClockTick CLOCKS_PER_SEC
#else
    #ifdef CLOCKS_PER_SECOND
        #define ClockTick CLOCKS_PER_SECOND
    #else
        #ifdef CLK_TCK
            #define ClockTick CLK_TCK
        #else
            #define ClockTick 1
            #define TickUnit "clock ticks"
        #endif
    #endif
#endif

#include "ml1.h"

/* All code following this comment should be free of
   conditional pre-processing directives.
*/

enum {
    minWorksize = 1<<10,
    maxWorksize = 1<< (sizeof(int) > 2 ? 20 : 15),
    defWorksize = 1<< (sizeof(int) > 2 ? 15 : 11),
    MaxOutFiles = sizeof(int)*BitsPerOctet,
    MaxInFiles = 64
};

static int ninputs, noutputs;
static FILE *inputs[MaxInFiles];
static char *infname[MaxInFiles];
static int  linect[MaxInFiles];
static FILE *outputs[MaxOutFiles];
static char *outfname[MaxOutFiles];
static FILE *debugFile;
static char *debugfname;
static int binaryOutput;

static int *Svar;
static int TotalLinect;
static int OutputLinect;
static clock_t StartClock;

#define InsertSL        Svar[-1]
#define SourceLine      Svar[-2]
#define InStream        Svar[-10]
#define ErrCount        Svar[-5]
#define IdentChar       Svar[-6]
#define ErrQuota        Svar[-12]
#define FinishAction    Svar[-18]
#define OutputLine      Svar[-19]
#define OutStream       Svar[-21]
#define OutStream2      Svar[-22]
#define RevertStream    Svar[-23]
#define OutFlags        Svar[-24]


int *mem, *workspace, *workend;
int worksize = defWorksize;

void finish(int success)
{
    int i;

    fflush(stderr);
    fflush(stdout);

    for(i = 0; i < ninputs; i++)
        if ( inputs[i] )
            fclose(inputs[i]);

    for(i = 0; i < noutputs; i++)
        if ( outputs[i] )
            fclose(outputs[i]);

    if ( mem )
        free(mem);

    exit(success ? EXIT_SUCCESS : EXIT_FAILURE);
}

static void oserror(char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    perror(0);
    finish(0);
}

void static version()
{
    fprintf(stderr, CopyRight, VERSION);
}

void usage(char *prog, char *msg, ...)
{
    if ( msg ) {
        va_list ap;
        va_start(ap, msg);
        vfprintf(stderr, msg, ap);
        va_end(ap);
    } else
        version();
    fprintf(stderr,
        "Usage: %s [ -h | -v | -w size | -d debugfile | -bo | -o outfile | infile ]...\n",
            prog);
    finish(msg==0);
}

int main(int argc,char *argv[])
{
    int res;
    int i;
    char *prog = argv[0];

    debugfname = 0;
    mem = 0;
    ninputs = noutputs = 0;
    OutputLinect = TotalLinect = 0;
    binaryOutput = 0;

    for ( i=1; i<argc; ) {
        char* opt = argv[i++];
        if ( strcmp(opt, "-h") == 0 ) {
            usage(prog, 0);
        } else if ( strcmp(opt, "-v") == 0 ) {
            version();
        } else if ( strcmp(opt, "-bo") == 0 ) {
            binaryOutput = 1;
        } else if ( i < argc && strcmp(opt, "-w") == 0 ) {
            char *arg = argv[i++];
            worksize = atoi(arg);
            if ( worksize < minWorksize || worksize > maxWorksize )
                usage(prog, "\"-w %s\" is not in range %d to %d\n",
                    arg, minWorksize, maxWorksize);
        } else if ( i < argc && strcmp(opt, "-o") == 0 ) {
            if ( noutputs > MaxOutFiles ) {
                fprintf(stderr,"Limit of %d output files has been exceeded.\n", MaxOutFiles);
                return EXIT_FAILURE;
            }
            outfname[noutputs++] = argv[i++];
        } else if ( i < argc && strcmp(opt, "-d") == 0 ) {
            debugfname = argv[i++];
        } else if ( opt[0] != '-' || opt[1] == 0 ) {
            if ( ninputs >= MaxInFiles ) {
                fprintf(stderr,"Limit of %d input files has been exceeded.\n", MaxInFiles);
                return EXIT_FAILURE;
            }
            infname[ninputs++] = opt;
        } else {
            usage(prog, "\"%s\" is an illegal option.\n", opt);
        }
    }
    if ( ninputs == 0 ) {
        infname[0] = "-";
        ninputs = 1;
    }
    if ( noutputs == 0 ) {
        outfname[0] = "-";
        noutputs = 1;
    }

    mem = calloc(sizeof(int), worksize + ninputs + noutputs);
    if ( !mem ) {
        fprintf(stderr,"Insufficient storage for %d words of workspace", worksize);
        return EXIT_FAILURE;
    }

    workspace = mem;
    workend = workspace+worksize;

    StartClock = clock();
    res = milogic(workspace, workend);
    finish(res);
    return EXIT_FAILURE; /* keeps compilers happy */
}


int      mdfind  (int *idpt, int idlen)
{   int r = idlen << 9;
    r += idpt[0] + idpt[idlen-1] << 5;
#define _RPL(i,j) if (idlen <= i) goto L1; r += idpt[i] << j;
    _RPL(1,2)
    _RPL(2,4)
    _RPL(3,6)
    _RPL(4,8)
    _RPL(5,10)
    _RPL(6,12)
    _RPL(7,14)
#undef _RPL
L1:
    return r % LHV;
}

void     mdinit  (int* svarpt)
{
    assert (*svarpt == SVARNUM);
    Svar = svarpt;
    InStream = 1;
    OutStream = 1;
    IdentChar = -1;
}

void     mdfinish  (int invoct)
{
    if ( FinishAction & 2 ) {
        clock_t EndClock = clock();
        mderprintf(
            "\nElapsed time: %.3f " TickUnit ",  %d line%s, %d call%s\n",
            (float)(EndClock-StartClock)/ClockTick,
            TotalLinect, (TotalLinect == 1 ? "" : "s"),
            invoct, (invoct == 1 ? "" : "s"));
    }
}

static FILE *iopen(char *filename, int input)
{
    FILE * f;
    if ( filename[0] == '-' && filename[1] == '\0' )
        return input ? stdin : stdout;
    f = fopen(filename,
        input ? "r" : binaryOutput ? "wb" : "w");
    if ( !f )
        oserror("Cannot open file \"%s\" for %s: ",
            input ? "input" : "output");
    return f;
}

static void setDebugFile()
{
    if ( !debugFile ) {
        debugFile = stderr;
        if ( debugfname && !(debugfname[0] == '-' && debugfname[1] == 0) ) {
            mderprintf("Debug output is directed to \"%s\"\n", debugfname);
            debugFile = iopen(debugfname, 0);
        }
    }
}

static int lastStream;

static FILE *infile(int *linectpt)
{
    FILE *f;
    char *filename;
    int i = InStream;

    if ( i == 0 )
        return 0;

    if ( i > 100 )
        i -= 100;
    i--;
    if ( i >= ninputs || i < 0 ) {
        fprintf(stderr, "Illegal value of S10, viz: %d\n", InStream);
        finish(1);
    }
    filename = infname[i];
    f = inputs[i];
    if ( !f ) {
        inputs[i] = f = iopen(filename, 1);
        linect[i] = 1;
        if ( RevertStream == 0 )
            RevertStream = InStream;
        if ( lastStream > 0 )
            *linectpt += 1 - linect[lastStream-1];
        lastStream = InStream;
        if ( f != stdin )
            mderprintf("Processing \"%s\"\n", filename);
    }
    if ( InStream > 100 ) {
        InStream -= 100;
        if ( fseek(f, 0L, SEEK_SET) )
            oserror("Cannot rewind file \"%s\": ", filename);
        linect[i] = 1;
        if ( lastStream > 0 )
            *linectpt += 1 - linect[lastStream-1];
        mderprintf("Re-processing \"%s\"\n", filename);
    }
    return f;
}

int      mdread  (int *linectpt)
{
    FILE* f;
    int ch;
Revert:
    f = infile(linectpt);
Again:
    ch = f ? fgetc(f) : EOF;
    if ( ch == EOF ) {
    NextStream:
        if ( RevertStream != InStream ) {
            if ( RevertStream > 0 )
                *linectpt += linect[RevertStream-1] - linect[InStream-1];
            lastStream = InStream = RevertStream;
            goto Revert;
        } else {
            /* Find the next unopened input stream. */
            int s = 0;
            for (s = InStream+1; s <= ninputs; s++) {
                if ( inputs[s-1] == 0 ) {
                    RevertStream = s;
                    ++*linectpt;
                    goto NextStream;
                }
            }
        }
    }
    if ( ch == '\r' )
        /* If a CR is encountered, it means that either

           1) The input file is being read in binary mode
              on a system which has CR in the line ending.
              This behaviour does not follow POSIX, and there
              is no POSIX or ANSI C way to set the file mode
              to text. It can be set to binary, with mode
              "rb", but "rt", which is permitted by, e.g.
              MSVC, is neither ANSI C nor POSIX.

           2) The input file contains CR, on a system which
              has LF line endings (like UNIX), and so does
              not distinguish between text and binary file
              modes.

           We just silently delete the CR. This will of course
           fail if CR is the only line terminator. But normally,
           it will convert an input file from CR LF or LF CR
           line endings to UNIX-style LF only line endings.

           We could do better than this if we are prepred to
           use system-specific conditional code, and non-
           POSIX or ANSI C system calls, which we are not.
        */
        goto Again;

    if ( ch == '\n' ) {
        TotalLinect++;
        linect[InStream-1]++;
    }
    return ch;
}

static FILE *outfile(int i)
{
    char *filename;
    FILE *f;

    if ( i >= noutputs || i < 0 ) {
        fprintf(stderr,
            "Illegal value of S21 (0x%x) and/or S22 (%d) selects nonexistent output file %d.\n",
            OutStream, OutStream2, i+1);
        finish(1);
    }
    filename = outfname[i];
    f = outputs[i];
    if ( !f ) {
        outputs[i] = f = iopen(filename, 0);
        OutFlags |= 1 << i;
        if ( f != stdout )
            mderprintf("Output is directed to \"%s\"\n", filename);
    }
    return f;
}

static void checkDebugRes(int res)
{
    if ( res < 0 ) {
        debugFile = debugFile == stderr ? stdout : stderr;
        oserror("Error writing to file \"%s\":", debugfname);
    }
}

void     mderputc(int ch)
{
    static errlinect;
    int res;

    if ( errlinect < 0 && ErrQuota > 0 )
        return;

    setDebugFile();

    if ( ch == StartLineCode )
        res = fprintf(debugFile, "(SL)");
    else if ( ch > 0 )
        res = fputc(ch, debugFile);

    checkDebugRes(res);

    if ( ch == '\n' ) {
        if ( ++errlinect >= ErrQuota && ErrQuota > 0 ) {
            res = fprintf(debugFile,
                "\n\nExceeded error output line quota (%d) specified in S12.\n",
                ErrQuota);
            errlinect = -1;
            checkDebugRes(res);
        }
    }
}

void     mderprintf (char *fmt, ...)
{
    int res;
    va_list ap;
    va_start(ap, fmt);
    setDebugFile();
    res = vfprintf(debugFile, fmt, ap);
    va_end(ap);
    checkDebugRes(res);
}


void     mdputc  (int ch)
{
    int i = 0;
    int res;
    int m = OutStream | (OutStream2 ? 2 : 0);
    if ( ch < 0 )
        return;
    while ( m != 0) {
        if ( m & 1 ) {
            FILE *f = outfile(i);
            res = fputc(ch, f);
            if ( res < 0 ) {
                oserror("Error writing to file \"%s\":", outfname[i]);
            }
            if ( ch == '\n' )
                OutFlags |=  1 << i;
            else
                OutFlags &=  !(1 << i);
        }
        m >>= 1;
        i++;
    }
    if ( ch == '\n' )
        OutputLine = OutputLinect += 1;
}

void     mderputs  (char *s)
{
    while (*s)
        mderputc(*s++);
}

int      badchar (int ch)
{
    assert("data type error");
    return ch;
}

int      baddigit (int ch)
{
    assert("data value error");
    return ch;
}

int*     badptr  (int* ptr)
{
    assert("data type error");
    return ptr;
}

int      badsw   (int sw)
{
    assert("data type error");
    return sw;
}

void     badswitch()
{
    assert("data type error");
}
