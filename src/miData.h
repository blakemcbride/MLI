
/*


     The ML/I macro processor
  
     Copyright (C) 2002, Parzival Herzog    
                   Five Doves Software Inc. 
                   Winnipeg, Manitoba, Canada.
     Copyright (C) 1967, 1971 P.J. Brown
                   University of Kent
                   United Kingdom

*/



#include "ml1.h"

enum {FALSE, TRUE}; 
enum {OPMK, LOCMK, UINSMK, PINSMK, STRMK};

enum {
	ENDCHN=0,
	EXCLMK=MaxInt-4,
	WITHMK, WTHSMK, SPCSMK
};


/*ML/I AUG 30 1971*/
/*MI-LOGIC PART 1 -- VARS AND DATA SECTIONS*/

/*
    The ML/I Macro processor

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

/* SECTION VARS
   VARIABLE DECLARATIONS
*/



/*SCANNING DESCRIPTION BLOCK*/
static struct str_SDB {

	cell ARGCT;


	
/*PART OF SDB USED IN ERROR PRINTOUTS*/
struct str_EDB {

		cell *STAKPT;
		cell *ARGPT;
		cell *DBUGPT;
		cell *SPT;
		cell MCHLIN;
		cell LINECT;
		cell ARGNO;
		cell DBUGSW;

	} EDB;
#define EDBSZ 8

	cell *TVARPT;
	cell *HASHPT;
	cell *MTCHPT;
	cell *STOPPT;
	cell *LABPT;
	cell *INFFPT;
	cell SKVAL;
	cell SKLIN;
	cell OHSW;

} SDB;
#define SDBSZ 18




/*OPERATION MACRO DESCRIPTION BLOCK*/
static struct str_OPDB {

	cell *TOPSPT;
	cell *MHSHPT;
	cell *SQPT;
	LinkType LINKPT;
	cell ARGLEN;
	cell OPTYP;
	cell SQNUM;
	cell SQSW;
	cell NTYPSW;

} OPDB;
#define OPDBSZ 9




/*VARIABLES USED IN PROCESSING OPT - ALL BRACKETS*/
static struct str_ALL {

	cell *ALLPT;
	cell *OPTPT;
	cell *OPTHPT;

} ALL;
#define ALLSZ 3




/*VARIABLES REQUIRING DYNAMIC INITIALIZATION*/
static struct str_DIB {

	cell *ENDPT;
	cell *PVARPT;
	cell *LFPT;
	cell PVNUM;
	cell GLBWSW;

} DIB;
#define DIBSZ 5



/*MISCELLANEOUS VARIABLES*/

static cell *KNPT;
static cell *ETEMPT;
static cell *SVARPT;
static cell *FNDPT;
static cell *BFNDPT;
static cell *INFOPT;
static cell *BINFPT;
static cell *FFPT;
static cell *PARPT;
static cell *TEMPT;
static cell *TEMAPT;
static cell *CHANPT;
static cell *ERIAPT;
static cell *BESPT;
static cell *HTABPT;
static cell *IDPT;
static cell *TIDPT;
static cell *TSPT;
static cell *CLLFPT;
static cell *NARGPT;
static cell *STFFPT;
static cell *CINFPT;
static cell *DELPT;
static cell *WNSPT;
static cell *WNIDPT;

static cell SKIPLV;
static cell NESTLV;
static cell OPLEV;
static cell BINDIC;
static cell LEVEL;
static cell INVOCT;
static cell TEMP;
static cell INDIC;
static cell CHLINK;
static cell PARNM;
static cell TYPE;
static cell IDLEN;
static cell BESTPL;
static cell OFFSET;
static cell MEVAL;
static cell BESLIN;
static cell CALTYP;
static cell TLINCT;

static cell TEMPSW;
static cell PARSW;
static cell MASKSW;
static cell COPTSW;
static cell COPDSW;
static cell INSW;


/*VARIABLES USED IN PROCESSING STRUCTURE REPRESENTATIONS*/

static cell *NODEPT;
static cell *NNODPT;
static cell *LNODPT;
static cell *EXIDPT;
static cell *OLLFPT;
static cell *OLDSPT;
static cell *NDEFPT;

static cell DELCT;
static cell OPTLEV;

static cell NODESW;
static cell KEYSW;
static cell CONSW;
static cell EXITSW;


/*VARIABLES USED IN PROCESSING MACRO EXPRESSIONS OR INSERTS*/

static cell *VARPT;
static cell *OLIDPT;
static cell *FLAGPT;

static cell OP1;
static cell SUM;
static cell NEGVAL;

static cell OPSW;
static cell VARSW;
static cell WSW;



/*VARIABLES USED ONLY IN ENVPR SECTION*/

static cell *PRSTPT;
static cell *PRTAPT;
static cell *PRTBPT;
static cell MTYPE;






/*TABLE OF OPERATION MACRO NAMES*/
static cell _Data[] = {

0, ENDCHN, 5,'M','C','D','E','F', 270-8, 1, LOCMK, 4, 
0, ENDCHN, 6,'M','C','S','K','I','P', 358-21, 1, LOCMK, 7, 
0, ENDCHN, 5,'M','C','I','N','S', 358-33, 1, LOCMK, 6, 
0, ENDCHN, 6,'M','C','W','A','R','N', 363-46, 1, LOCMK, 5, 

0, ENDCHN, 6,'M','C','D','E','F','G', 270-59, 1, OPMK, 4, 
0, ENDCHN, 7,'M','C','S','K','I','P','G', 358-73, 1, OPMK, 7, 
0, ENDCHN, 6,'M','C','I','N','S','G', 358-86, 1, OPMK, 6, 
0, ENDCHN, 7,'M','C','W','A','R','N','G', 363-100, 1, OPMK, 5, 

0, ENDCHN, 7,'M','C','N','O','D','E','F', ENDCHN, 1, LOCMK, 0, 
0, ENDCHN, 8,'M','C','N','O','S','K','I','P', ENDCHN, 1, LOCMK, 3, 
0, ENDCHN, 7,'M','C','N','O','I','N','S', ENDCHN, 1, LOCMK, 2, 
0, ENDCHN, 8,'M','C','N','O','W','A','R','N', ENDCHN, 1, LOCMK, 1, 

0, ENDCHN, 5,'M','C','S','E','T', 332-170, 1, OPMK, 8, 
0, ENDCHN, 4,'M','C','G','O', 292-181, 1, OPMK, 9, 
0, ENDCHN, 7,'M','C','A','L','T','E','R', 337-195, 1, OPMK, 10, 
0, ENDCHN, 6,'M','C','N','O','T','E', 363-208, 1, OPMK, 11, 
0, ENDCHN, 6,'M','C','P','V','A','R', 363-221, 1, OPMK, 12, 

0, ENDCHN, 6,'M','C','L','E','N','G', WTHSMK, 1,'(', 353-237, 1, OPMK, 13, 
0, ENDCHN, 5,'M','C','S','U','B', WTHSMK, 1,'(', 343-252, 1, OPMK, 14, 
0, ENDCHN, 6,'M','C','S','T','O','P', 363-265, 1, LOCMK, 15, 



/* SECTION DELS
   TABLE OF DELIMITERS, KEYWORDS, ETC
*/


/*THESE ARE ALL CHAINED TOGETHER FOR USE BY ALTER MACRO*/

/* DELCHN: 269 */	277-269, 
/* DVARS : 270 */	278-270, 4,'V','A','R','S', 278-276, 
/* ACAS  : 277 */	283-277, 
/* DAS   : 278 */	284-278, 2,'A','S', 363-282, 
/* ACSSAS: 283 */	291-283, 
/* DSSAS : 284 */	ENDCHN, 4,'S','S','A','S', 363-290, 

/* ACIF  : 291 */	297-291, 
/* DIF   : 292 */	298-292, 2,'I','F', 308-296, 
/* ACUNLE: 297 */	307-297, 
/* DUNLES: 298 */	363-298, 6,'U','N','L','E','S','S', 308-306, 
/* ACGE  : 307 */	313-307, 
/* DGE   : 308 */	314-308, 2,'G','E', 363-312, 
/* ACGR  : 313 */	319-313, 
/* DGR   : 314 */	320-314, 2,'G','R', 363-318, 
/* ACEN  : 319 */	325-319, 
/* DEN   : 320 */	326-320, 2,'E','N', 363-324, 
/* ACBC  : 325 */	331-325, 
/* DBC   : 326 */	332-326, 2,'B','C', 363-330, 
/* ACEQ  : 331 */	336-331, 
/* DEQ   : 332 */	ENDCHN, 1,'=', 363-335, 

/* ACTO  : 336 */	342-336, 
/* DTO   : 337 */	ENDCHN, 2,'T','O', 363-341, 

/* ACOM1 : 342 */	347-342, 
/* DCOM1 : 343 */	ENDCHN, 1,',', 348-346, 
/* ACOM2 : 347 */	352-347, 
/* DCOM2 : 348 */	ENDCHN, 1,',', 353-351, 
/* ACRBRA: 352 */	357-352, 
/* DRBRAC: 353 */	ENDCHN, 1,')', ENDCHN, 

/* ACOMMA: 357 */	362-357, 
/* DCOMMA: 358 */	363-358, 1,',', 363-361, 
/*OPERATION MACROS ARE NOW TERMINATED WITH NEWLINE, NOT SEMICOLON*/
/* ACNL  : 362 */	367-362, 
/* DNL   : 363 */	ENDCHN, 1,'\n', ENDCHN, 

/*CHAIN OF LAYOUT CHARACTERS*/

/* LAYCHN: 367 */	376-367, 451-368, 5,'S','P','A','C','E', ENDCHN, 
/* KTAB  : 376 */	383-376, 452-377, 3,'T','A','B', ENDCHN, 
/* KSL   : 383 */	389-383, 453-384, 2,'S','L', ENDCHN, 
/* KNL   : 389 */	395-389, 454-390, 2,'N','L', ENDCHN, 
/* KSPACS: 395 */	405-395, 
/* KSPS1 : 396 */	450-396, 6,'S','P','A','C','E','S', ENDCHN, 

/*NODE MARKER*/

/* ACN   : 405 */	410-405, 
	ENDCHN, 1, 
/* KNREP : 408 */	'N', ENDCHN, 

/*KEYWORD CHAIN -- SUBCHAIN OF DELIMITER CHAIN*/

/* KEYCHN: 410 */	418-410, 
	0, 4,'W','I','T','H', ENDCHN, 
/* ACWHS : 418 */	427-418, 
/* KWITHS: 419 */	1, 5,'W','I','T','H','S', ENDCHN, 
/* ACOPT : 427 */	434-427, 
/* KOPT  : 428 */	2, 3,'O','P','T', ENDCHN, 
/* ACOR  : 434 */	440-434, 
/* KOR   : 435 */	3, 2,'O','R', ENDCHN, 
/* ACALL : 440 */	447-440, 
/* KALL  : 441 */	4, 3,'A','L','L', ENDCHN, 
/* ACLAST: 447 */	ENDCHN, 

/*DUMMY LAST ENTRY*/

/* DUMMY : 448 */	ENDCHN, 0, 




/* SPCSRP: 450 */	' ', 


/*MACHINE-DEPENDENT TABLES*/

/* RSPAC : 451 */	' ', 
/* RTAB  : 452 */	'\t', 
/* RSL   : 453 */	StartLineCode, 
/* RNL   : 454 */	'\n', 
	0};
enum { _DataSz = sizeof(_Data)/sizeof(cell) };





/* Return index variables for each SUBROUTINE */

static LinkType Ret_STKHSH;
static LinkType Ret_SMSKSW;
static LinkType Ret_SBSTPL;
static LinkType Ret_GTATOM;
static LinkType Ret_CMPARE;
static LinkType Ret_TEBEST;
static LinkType Ret_ERMTST;
static LinkType Ret_ENCALL;
static LinkType Ret_RESSP;
static LinkType Ret_DECALV;
static LinkType Ret_GSATOM;
static LinkType Ret_ERSNW;
static LinkType Ret_PRSCAN;
static LinkType Ret_STKARG;
static LinkType Ret_GARGCH;
static LinkType Ret_GETEXP;
static LinkType Ret_MDCONV;
static LinkType Ret_UNOPDB;
static LinkType Ret_UNSDB;
static LinkType Ret_ER1TST;
static LinkType Ret_PRARG;
static LinkType Ret_SKLAB;
static LinkType Ret_SETPTS;
static LinkType Ret_PRNAME;
static LinkType Ret_CHATOM;
static LinkType Ret_CHEKID;
static LinkType Ret_CKVALY;
static LinkType Ret_CORECT;
static LinkType Ret_GMEADD;
static LinkType Ret_MDOP;
static LinkType Ret_LUDEL;
static LinkType Ret_LULAYK;
static LinkType Ret_MKROOM;
static LinkType Ret_SUBCHK;
static LinkType Ret_TESDEL;
static LinkType Ret_TEWITH;
static LinkType Ret_GETDEL;
static LinkType Ret_JOINCH;
static LinkType Ret_TESPAC;
static LinkType Ret_ERTEST;
static LinkType Ret_GSRATM;
static LinkType Ret_KEYSRC;
static LinkType Ret_SNODCH;
static LinkType Ret_PLNODE;
static LinkType Ret_PRERR;
static LinkType Ret_PRNUM;
static LinkType Ret_PRCTXT;
static LinkType Ret_ERSIC;
static LinkType Ret_PRVIZ;
static LinkType Ret_PRMISS;
static LinkType Ret_PRLINO;
static LinkType Ret_PRID;
static LinkType Ret_PRLID;
static LinkType Ret_PRNFND;
static LinkType Ret_SETYPE;
static LinkType Ret_PRTYPE;
static LinkType Ret_PRENV;

#if !SwitchedReturn
static LinkType Exit_CMPARE;
static LinkType Exit_RESSP;
static LinkType Exit_DECALV;
static LinkType Exit_GSATOM;
static LinkType Exit_GARGCH;
static LinkType Exit_SKLAB;
static LinkType Exit_CKVALY;
static LinkType Exit_LUDEL;
static LinkType Exit_LULAYK;
static LinkType Exit_TEWITH;
static LinkType Exit_GSRATM;
static LinkType Exit_KEYSRC;
static LinkType Exit_PLNODE;
#endif

#define DELCHN (DataPT+269)
#define DAS (DataPT+278)
#define DIF (DataPT+292)
#define DGE (DataPT+308)
#define LAYCHN (DataPT+367)
#define KSPACS (DataPT+395)
#define KNREP (DataPT+408)
#define KEYCHN (DataPT+410)
#define SPCSRP (DataPT+450)

