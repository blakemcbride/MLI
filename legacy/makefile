#
# Makefile for ML/I macro processor.
#
# (C) Parzival Herzog, Five Doves Software Inc.
#
#[MCWARN #
#MCSKIP T,``
#MCSKIP `#WITH[ #WITH]`
#MCINS `~.`
#MCDEF `*WITH=` AS `?=`
#MCDEF `*WITH= WITHS cl` AS `?= gcc`
#MCDEF `$WITH<` AS `$^`
#MCDEF `. WITH IF =WITH= NL` AS `ifeq (~A1.,~A2.)~WDT1.`
#MCDEF `. WITH ELSE` AS `else`
#MCDEF `. WITH END` AS `endif`
#MCDEF `dmake NL` SSAS `#    make ~WB1.~WD1.`
#MCSKIP `OPT gnu-makefile OR n-makefile ALL`
#MCSET S3 = 1

#[ This makefile uses the syntax of "dmake". If you don't have
# dmake (ftp://plg.uwaterloo.ca/pub/dmake/), you may have to
# edit out the conditionals, or change their syntax for
# your make. Everbody's make is different. Tant pis!
#
# However, if you run this makefile through ML/I, the
# macros in the comments above will generate a makefile
# using GNU make syntax. The macros in dmake2nmake.ml1 will 
# convert this file to Microsoft nmake syntax.
#]

# To make, use the command:
#    dmake -r [BOOT=bootstrap ML/I processor] [CC=C compiler] 
#             [DEBUG=0 or 1] [ML1=ML/I executable name]
#
#MCNOWARN``MCSKIP DT,`# NL`

#[ Import environment variable OS.
.IMPORT: OS
# Tell dmake to rebuild a target if the commands that build
# it change, even if the target is not out-of date w.r.t.
# dependencies.
.KEEP_STATE:
#
# "x *= y" means define variable x = y if x is not already defined. 
#]

#----------- Configuration -----------

# Bootstrap ML/I macro processor
#$
BOOT *= ml1b

# Target ML/I macro processor, should be different from
# Bootstrap processor, or you may destroy the bootstrap.
#$
ML1 *= ml1

# Compiler
#$
CC *= cl

DEBUG *= 1
.IF $(DEBUG) == 1
    CFLAGS = $(dFLAGS)
.ELSE
    CFLAGS = $(oFLAGS)
.END

# Host file delete command
.IF $(OS) == Windows_NT
#[ So that the dmake makefile works with -r:
    .IMPORT:	COMSPEC
    SHELL := $(COMSPEC)
    SHELLMETAS := *"?<>|%][
    SHELLFLAGS := /c
#]  
    RM = -del
.ELSE
    RM = rm -f
.END

ALL = $(ML1)$E gnu-makefile n-makefile

#----------- Compiler-dependent specifications -----------

.IF $(CC) == cl

# Microsoft C compiler, cl
E 	= .exe  # Executables
O 	= .obj  # Objects

.IF $(ML1) == ml1b
# Use static linking for building the bootstrap processor.
# This executable will run without requiring external
# dependencies.
#$
    M	*= -ML  # C Library flag (LIBC)
.ELSE
#$
    M	*= -MD  # C Library flag (MSVCRT.dll)
.END

aFLAGS  =-nologo -Zp4 -GF # CC other flags

oFLAGS  = $(aFLAGS) -O2 -Zd $M
dFLAGS  = $(aFLAGS) -Od -Zi $Md

#----------- Build ML/I (cl) -----------
all:	${ALL}

$(ML1)$E:	ml1.c miLogic.c 
	$(CC) $(CFLAGS) -Fe$@ ml1.c miLogic.c
	$(RM) *$O

clean:
	$(RM) *$O *$E *.ilk *.pdb

.END

.IF $(CC) == gcc 

# GNU C compiler
.IF $(OS) == Windows_NT
    E 	= .exe  # Executables
.ELSE
    E 	=   # Executables
.END

SwitchedReturn *= 0 # or 1

oFLAGS  = -O3 -DSwitchedReturn=$(SwitchedReturn)
dFLAGS	= -g -DSwitchedReturn=$(SwitchedReturn)

#----------- Build ML/I (gcc) -----------
all:	${ALL}

$(ML1)$E:	ml1.c miLogic.c 
	$(CC) $(CFLAGS) -o$@ ml1.c miLogic.c

clean:
	$(RM) *$E

.END

.IF $(CC) == lcc 

# Jacob Navia's lcc for WIN32
E 	= .exe  # Executables
O 	= .obj  # Objects
aFLAGS  = -Zp4  # CC other flags

oFLAGS  = $(aFLAGS) -O
dFLAGS  = $(aFLAGS) -g2 -O

#----------- Build ML/I (lcc) -----------
all:	${ALL}

$(ML1)$E:	ml1.c miLogic.c 
	$(CC) $(CFLAGS) ml1.c
	$(CC) $(CFLAGS) miLogic.c
	lcclnk -o $@ ml1$O miLogic$O
	$(RM) *$O

clean:
	$(RM) *$O *$E

.END

#----------- Generic specifications -----------

$(ML1)$E:	ml1.h miData.h

# miData.h is produced by $(BOOT) below, along with miLogic.c
miData.h:	miLogic.c

#----------- Perform the L-map -----------
miLogic.c:	midata.l micode.l Lmap.ml1
	$(BOOT) -o miData.h -o miLogic.c Lmap.ml1 midata.l micode.l

realclean:	clean
	$(RM) miLogic.c miData.h

#[	
gnu-makefile:	makefile
	$(BOOT) -o $@ $<

n-makefile:	dmake2nmake.ml1 makefile
	$(BOOT) -o $@ $<

#]	
