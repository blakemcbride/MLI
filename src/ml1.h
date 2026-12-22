/*
    The ML/I Macro processor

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

    Modified 2026 by Blake McBride: 64-bit port and corrections.
    See ChangeLog.txt.
*/

/*
     ML/I macro processor - L mapped to C
     Target-specific definitions the ML/I: L -> C map
*/

#include <stdint.h>

/* ML/I keeps characters, numbers and pointers interchangeably in one array
   of storage cells, so a cell must be exactly the size of a pointer.
*/
typedef intptr_t cell;
typedef uintptr_t ucell;
_Static_assert(sizeof(cell) == sizeof(void*), "a cell must be the size of a pointer");

#ifndef SwitchedReturn
  /* 1: Use integer indices to select a return location.
     0: Use computed label address to return. (Works with gcc.)
  */
  #if defined(__GNUC__) && !defined(__STRICT_ANSI__)
    #define SwitchedReturn 0
  #else
    /* ANSI C supports only SwitchedReturn = 1 */
    #define SwitchedReturn 1
  #endif
#endif

#if SwitchedReturn
  typedef cell LinkType;
#else
  typedef void* LinkType;
#endif

#ifndef Checked
  #define Checked SupportChecking
#endif

#define adr(X) chkPT((cell*)&(X))
#define indPT(A) chkPT(*((cell**)chkPTn(A)))
#define indNM(A) (*chkPTn(A))
#define indSW(A) chkSW(*chkPTn(A))
#define indCH(A) chkCH(*chkPTn(A))

/* for use as lvalues: */
#define indPTl(A) (*((cell**)chkPTn(A)))
#define indNMl(A) (*chkPTn(A))
#define indSWl(A) (*chkPTn(A))
#define indCHl(A) (*chkPTn(A))

#if Checked
  #define chkPT(A)  (A >= workspace && A <= workend || A == 0 ? A : badptr(A))
  /* A valid dereferenceable pointer: */
  #define chkPTn(A) (A >= workspace && A < workend ? A : badptr(A))
  #define chkSW(A) ((unsigned)A < 8 ? A : badsw(A))
  #define chkCH(A) (A >= MinChar && A <= MaxChar ? A : badchar(A))
#else
  #define chkPT(A) (A)
  #define chkPTn(A) (A)
  #define chkSW(A) (A)
  #define chkCH(A) (A)
#endif

#define cat(A,B) A##B
#define cat4(A,B,C,D) A##B##C##D

#if SwitchedReturn
  /* Use integer indices to select a return location. */
  #define call(S,N) cat(Ret_,S) = N; goto S; cat4(_,S,_,N):
  #define callx(S,N,X) call(S,N)
  #define ReturnFrom(S) goto cat(ReturnFrom_,S);
  #define ExitFrom(S) goto cat(ExitFrom_,S);
#else
  /* Use computed label address to return. (Works with gcc.) */
  #define call(S,N) cat(Ret_,S) = &&cat4(_,S,_,N); goto S; cat4(_,S,_,N):
  #define callx(S,N,X) cat(Exit_,S) = &&X; call(S,N)
  #define ReturnFrom(S) goto *cat(Ret_,S);
  #define ExitFrom(S) goto *cat(Exit_,S);
#endif

#define LinkBack(linkpt,S) \
{ cat(Ret_,S) = linkpt; ReturnFrom(S) }

#define moveB(S,D,L) \
{ cell *LV1 = chkPT(S), *LV2 = LV1+(L), *LV3 = chkPT(D)+(L); \
while ( LV2 > LV1 ) *--LV3 = *--LV2; }

#define move(S,D,L) \
{ cell *LV2 = chkPT(S), *LV3=chkPT(D), *LV1=LV2+(L); \
while ( LV2 < LV1 ) *LV3++ = *LV2++; }

#define isdigit(C)  ( C >= '0' && C <= '9' )
#define isletter(C) ( (C >= 'a' && C <= 'z') || (C >= 'A' && C <= 'Z') )
#define isidentx(C) ( C == svecPT[-6] )

#if Checked
  #define digitchar(N) (N > 0 && N < 9 ? (N) + '0' : baddigit())
  #define digitvalue(C) (isDigit(C) ? (C) - '0' : baddigit())
#else
  #define digitchar(N) ((N) + '0')
  #define digitvalue(C) ((C) - '0')
#endif

#define advnce(spt,stoppt,exit,F,L,LINECT) \
{ if ( chkPT(++spt) == stoppt ) goto exit;\
  if ( spt == F ) read(F,L,LINECT) }

#define bumpff(F,N,L) { if ( (F += N) >= L ) goto ERLSO; }
#define declf(F,N,L) { if ( F >= (L -= N) ) goto ERLSO; }

#define read(F,L,LINECT) \
{ int ch = chkCH(mdread(&LINECT)); \
  if ( ch == STOPCODE ) { \
    if ( LastCh != '\n' ) { \
      indCHl(F) = '\n'; \
      svecPT[-2]++; \
      bumpff(F,1,L) \
    } \
  } else if ( LastCh == '\n' && svecPT[-1] != 0 ) { \
    indCHl(F) = StartLineCode; \
    bumpff(F,1,L) \
  } \
  indCHl(F) = LastCh = ch; \
  if ( ch == '\n' ) \
    svecPT[-2]++; \
  bumpff(F,1,L) \
}


enum {
    LHV             = 59, /* Should be a prime number */
    InitialPVNUM    = 10,
    SVARNUM         = 24,
    MinChar         = -2,
    StartLineCode   = MinChar,
    STOPCODE        = MinChar+1,
    MaxChar         = 255,
    TEXMAX          = 80,
    HTMAX           = TEXMAX/2,
    MaxInt          = (int)(((unsigned)-1) >> 1),
    BitsPerOctet    = 8,
    /* MdConvSize = largest number of characters required for
       a decimal representation, including sign, of a cell.
       301/1000 = 0.301 ~= log10(2)
    */
    MdConvSize      = ((sizeof(cell)*BitsPerOctet*301+500)/1000)+1
};

extern const char VERSION[];

extern int      badchar (int ch);
extern int      baddigit(int ch);
extern cell*    badptr  (cell *ptr);
extern int      badsw   (int sw);
extern void     badswitch(void);
extern void     mderputc(int ch);
extern void     mderputs(char *s);
extern void     mderprintf (char *fmt, ...);
extern int      mdfind  (cell *idpt, int idlen);
extern void     mdfinish(int invoct);
extern void     mdinit  (cell *svarpt);
extern void     mdputc  (int ch);
extern int      mdread  (cell *linectpt);
extern int      milogic (cell *workspace, cell *workend);


