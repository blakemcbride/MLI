/*


     The ML/I macro processor
  
     Copyright (C) 2002, Parzival Herzog    
                   Five Doves Software Inc. 
                   Winnipeg, Manitoba, Canada.
     Copyright (C) 1967, 1971 P.J. Brown
                   University of Kent
                   United Kingdom
*/



/*MI-LOGIC OF ML/I --- CONTINUED*/
/*PART 2 -- PROGRAM SECTIONS*/
/*VERSION OF AUG 24 1971*/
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

#include "miData.h"

int milogic(cell *workspace, cell *workend)
/* return: 1 -> success, 0 -> failure */
{
	cell *MdConvPT, *svecPT, *erblocPT, *ghshtbPT, *DataPT;
	int LastCh = 0;
	DIB.LFPT = workend;
	FFPT = workspace;
	svecPT = FFPT += SVARNUM;
	*FFPT++ = SVARNUM;
	FFPT += MdConvSize;
	MdConvPT = FFPT;
	DIB.PVNUM = InitialPVNUM;
	FFPT += DIB.PVNUM;
	DIB.PVARPT = FFPT++;
	{ declf(FFPT,_DataSz,DIB.LFPT)
	move(_Data,DIB.LFPT,_DataSz)
	}
	DataPT = DIB.LFPT;
	declf(FFPT,EDBSZ,DIB.LFPT)
	erblocPT = DIB.LFPT;
	declf(FFPT,(LHV + 5),DIB.LFPT)
	DIB.ENDPT = ghshtbPT = DIB.LFPT;
	indPT(ghshtbPT+LHV) = DIB.ENDPT;
	indPT(ghshtbPT+(LHV + 1)) = DIB.ENDPT;
	indPT(ghshtbPT+(LHV + 2)) = DIB.ENDPT;
	indPT(ghshtbPT+(LHV + 3)) = DIB.ENDPT;
	indSW(ghshtbPT+(LHV + 4)) = DIB.GLBWSW = 7;
	



BEGIN: /*IN*/SDB.EDB.ARGPT = SDB.TVARPT = SDB.STOPPT = SDB.LABPT = 0;
	/*IN*/SDB.SKVAL = LEVEL = INVOCT = SKIPLV = NESTLV = OPLEV = 0;
	/*IN*/BINDIC = ENDCHN;
	/*IN*/SDB.EDB.LINECT = 1;
	/*IN*/SDB.EDB.DBUGSW = 0;
	/*IN*/SDB.HASHPT = ghshtbPT;
	/*IN*/KNPT = KNREP;
	/*IN*/SVARPT = svecPT;
	/*IN*/ETEMPT = erblocPT;

/*INITIALIZE THE GLOBAL HASH TABLE*/
	SDB.EDB.SPT = DataPT;
GHSHIN:
	TEMPT = SDB.EDB.SPT;
	IDLEN = indNM(SDB.EDB.SPT+2);
	IDPT = SDB.EDB.SPT + 3;
	SDB.EDB.SPT = IDPT + IDLEN;
	if ( indNM(SDB.EDB.SPT) == WTHSMK ) {
		SDB.EDB.SPT = indNM(SDB.EDB.SPT+1) + SDB.EDB.SPT + 2;
	}
	SDB.EDB.SPT = SDB.EDB.SPT + 4;
	HTABPT = SDB.HASHPT + (OFFSET = mdfind(IDPT, IDLEN)); 
	indPTl(TEMPT) = indPT(HTABPT);
	indPTl(HTABPT) = TEMPT;
	/*CHECK FOR MCSTOPMAC CODE, WHICH IS THE LAST OPMAC*/
	if ( indNM(SDB.EDB.SPT + -1) != 15 )
		goto GHSHIN;

	goto MBEGIN;




/* SECTION MAIN
   SCANNING ROUTINE AND ROUTINES FOR DEALING WITH EACH CONSTRUCTION
*/


/*START OF LOGIC -- MAIN SCANNING ROUTINE*/

MBEGIN:	FFPT = DIB.PVARPT;
	SDB.EDB.SPT = DIB.PVARPT+0;
	{	*FFPT = (cell)(DIB.PVNUM);
		bumpff(FFPT,1,DIB.LFPT)
	}
	SDB.INFFPT = FFPT;
	TEMP = DIB.PVNUM;
	STFFPT = DIB.PVARPT-TEMP;
	TLINCT = 0;
	{	declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(0);
	}
	{ call(STKHSH,1); }
	mdinit(SVARPT);
BSNEXT:	{ call(SMSKSW,1); }
	{ call(SBSTPL,1); }
	BESPT = 0;
BSLOOP:	{ call(GTATOM,1); }
	if ( indCH(IDPT) == STOPCODE )
		goto MNSTOP;
	if ( NESTLV == 0 )
		goto BSNAME;

/*SEARCH DELIMITER CHAIN*/

	HTABPT = 0;
	CHANPT = DELPT;
	if ( CHANPT == 0 ) goto MACERR;
	do { CHLINK = indNM(CHANPT);
		{ PARPT = CHANPT;	callx(CMPARE,1,BSC1); }
		{ call(TEBEST,1); }
BSC1:  CHANPT += CHLINK;
	} while ( CHLINK );
	if ( MASKSW == 5 )
		goto ENEXCL;

/*SEARCH CHAIN OF NAMES*/

BSNAME:	HTABPT = SDB.HASHPT + (OFFSET = mdfind(IDPT, IDLEN)); 
BSN1:  CHANPT = indPT(HTABPT);
BSHASH:	if ( CHANPT == 0 )
		goto BSSWIT;
	{ PARPT = CHANPT+1;	callx(CMPARE,2,BSH1); }
	{ call(TEBEST,2); }
BSH1:  CHANPT = indPT(CHANPT);
	goto BSHASH;

BSSWIT:	switch ( BESTPL ) {
	case 0: goto MNOUT;
	case 1: goto CALLO;
	case 2: goto WARNO;
	case 3: goto CALLO;
	case 4: goto SKIPPO;
	case 5: goto DELLO;
	case 6: goto BSLOOP;
	case 7: goto WRNERR;
	case 8: goto SASTAK;
	case 9: goto STOPPO;
	default: badswitch();}

/*ADD ATOM TO OUTPUT TEXT*/

MNOUT: for (;IDLEN > 0;IDLEN--) mdputc(*IDPT++);
	goto BSLOOP;


/*PLACE ATOM ON FORWARDS STACK*/

SASTAK:	{ cell *LV4 = FFPT;
	bumpff(FFPT,IDLEN,DIB.LFPT)
	move(IDPT,LV4,IDLEN)
	}
	OPDB.ARGLEN = OPDB.ARGLEN+IDLEN;
	goto BSLOOP;


/*ACTION AT END OF SOURCE TEXT*/

MNSTOP:	{ call(ERMTST,1); }
	goto MDHALT;




/*ACTION AT SKIP NAME*/

SKIPPO:	{ call(ENCALL,1); }
	MASKSW = indSW(BINFPT) & 4;
	if ( SKIPLV != 0 )
		goto SKDEL;
	SKIPLV = NESTLV;
	COPDSW = indSW(BINFPT) & 1;
	COPTSW = indSW(BINFPT) & 2;

/*SKIP DELIMITER*/

SKDEL: { call(SBSTPL,2); }
	if ( COPTSW == 0 )
		BESTPL = 6;
	IDLEN = BESPT-IDPT+1;
	{ callx(RESSP,1,SKD1); }

/*END OF SKIP*/

	{ callx(DECALV,1,ENSKIP); }
	if ( SKIPLV > NESTLV )
		goto ENSKIP;

/*END OF NESTED SKIP*/

	MASKSW = 4;
	goto BST1;

/*END OF OUTERMOST SKIP*/

ENSKIP:	SKIPLV = 0;
	if ( COPDSW == 0 )
		goto BSNEXT;
BSTREX:	{ call(SMSKSW,2); }
	{ call(SBSTPL,3); }
	BESPT = 0;
BST1:  if ( IDLEN == 0 )
		goto BSLOOP;
	goto BSSWIT;


/*NON-CLOSING SKIP DELIMITER*/

SKD1:  if ( SKIPLV != NESTLV )
		goto BSSWIT;
	if ( COPDSW == 0 || SDB.SKVAL != 0 )
		goto BSLOOP;
	if ( OPLEV == 0 )
		goto MNOUT;
	goto SASTAK;




/*ACTION AT WARNING MARKER*/

WARNO: { callx(RESSP,2,WRN1); }
WRN1:  WNSPT = SDB.EDB.SPT;
	WNIDPT = IDPT;
	IDLEN = 0;
	{ callx(GSATOM,1,WRNERR); }
	BESTPL = 7;
	MASKSW = 1;
	goto BSNAME;

WRNERR:	if ( indNM(SVARPT-3) == 0 )
		{ call(ERSNW,1); }
	IDPT = WNIDPT;
	SDB.EDB.SPT = WNSPT;
	IDLEN = SDB.EDB.SPT-IDPT+1;
	goto BSTREX;


/*ACTION AT STOP MARKER*/

STOPPO:	SDB.EDB.SPT = IDPT-1;
	if ( indCH(IDPT) == '\n' )
		SDB.EDB.LINECT = SDB.EDB.LINECT-1;
	{ call(ERMTST,2); }
	goto BSNEXT;



/*ACTION AT MACRO OR INSERT NAME*/

CALLO: { call(SMSKSW,3); }
	TEMPT = BINFPT;
	if ( indNM(BINFPT) == STRMK ) {
		MASKSW = 0;
		TEMPT = TEMPT+1;
	}
	if ( NESTLV != 0 )
		goto MN2;
	CINFPT = TEMPT+1;
	CALTYP = indNM(TEMPT);
	if ( CALTYP != LOCMK || SDB.OHSW == TRUE )
		goto MN1;
	{	declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(SDB.HASHPT);
	}
	{ call(STKHSH,2); }
MN1:   declf(FFPT,SDBSZ,DIB.LFPT)
	NARGPT = DIB.LFPT;
	SDB.ARGCT = 0;
	{	declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(IDPT);
		declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(BESPT+1);
	}
	SDB.SKVAL = -SDB.SKVAL-1;
MN2:   { call(ENCALL,2); }
	goto MDEL1;

/*ACTION AT SECONDARY DELIMITER*/

DELLO: if ( SKIPLV != 0 ) {
		DELPT = BINFPT+BINDIC;
		goto SKDEL;
	}
	if ( NESTLV != 1 )
		goto MDEL2;
	SDB.ARGCT = SDB.ARGCT+1;
	{	declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(IDPT);
		declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(BESPT+1);
	}
MDEL2: DELPT = BINFPT+BINDIC;
MDEL1: BESTPL = 6;
	{ callx(RESSP,3,BSLOOP); }

/*PERFORM CALL*/

	{ callx(DECALV,2,MN3); }
	goto BSNEXT;
MN3:   SDB.SKVAL = -SDB.SKVAL-1;
	{	declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(0);
	}
	move(adr(SDB),NARGPT,SDBSZ)

/*TEST FOR INSERT*/

	if ( CALTYP >= 2 )
		goto OPINS;
	if ( SDB.SKVAL != 0 ) {

		/*STILL SEARCHING FOR LABEL*/

		DIB.LFPT = NARGPT+SDBSZ;
		goto BSNEXT;
	}
	/*OVP*/INVOCT = INVOCT+1;

/*TEST FOR OPERATION MACRO*/

	if ( CALTYP >= 0 )
		goto OPINS;

/*CASE OF CALL OF USER MACRO*/

	LEVEL = LEVEL+1;
	SDB.STOPPT = CALTYP+CINFPT-1;
	SDB.EDB.SPT = indNM(CINFPT)+CINFPT-1;
	SDB.EDB.DBUGPT = SDB.MTCHPT;
	SDB.EDB.DBUGSW = 1;
	SDB.EDB.ARGPT = SDB.EDB.STAKPT = NARGPT;
	{ call(PRSCAN,1); }

/*SET UP TEMPORARY VARIABLES*/

	SDB.TVARPT = DIB.LFPT-1;
	TEMP = indNM(CINFPT+1);
	{	declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(TEMP);
		declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(SDB.ARGCT);
		declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(INVOCT);
		declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(LEVEL-OPLEV);
	}
		declf(FFPT,TEMP-3,DIB.LFPT)
	goto BSNEXT;

/*PERFORM OPERATION MACRO CALL OR INSERT*/

OPINS: LEVEL = LEVEL+1;
	if ( OPLEV == 0 )
		goto OPM1;
	{ declf(FFPT,OPDBSZ,DIB.LFPT)
	move(adr(OPDB),DIB.LFPT,OPDBSZ)
	}
OPM1:  OPLEV = OPLEV+1;
	OPDB.MHSHPT = SDB.HASHPT;
	OPDB.TOPSPT = DIB.LFPT;
	OPDB.OPTYP = CALTYP;
	SDB.EDB.DBUGSW = 5;
	SDB.EDB.ARGNO = 1;
	SDB.INFFPT = FFPT;
	SDB.EDB.DBUGPT = SDB.EDB.STAKPT = NARGPT;

/*TEST FOR INSERT*/

	if ( CALTYP >= 2 )
		goto INSRT;
	TYPE = indNM(CINFPT);

/*GO TO CODE ASSOCIATED WITH OPERATION MACRO CALLED*/

	switch ( TYPE ) {
	case 0: goto MNO;
	case 1: goto MWN;
	case 2: goto MNO;
	case 3: goto MNO;
	case 4: goto DEF;
	case 5: goto WRN;
	case 6: goto INS;
	case 7: goto SKIP;
	case 8: goto MSET;
	case 9: goto MGO;
	case 10: goto ALT;
	case 11: goto NTE;
	case 12: goto PVR;
	case 13: goto LNG;
	case 14: goto SUB;
	case 15: goto STP;
	default: badswitch();}




/*PERFORM INSERT*/

INSRT: OPDB.SQNUM = SDB.SKVAL;
	{ call(STKARG,1); }
	{ callx(GARGCH,1,ERLIA); }
	if ( indCH(SDB.EDB.SPT) == 'L' )
		goto INSL;
	if ( OPDB.SQNUM != 0 )
		goto MCEXIT;
	WSW = FALSE;
	if ( indCH(SDB.EDB.SPT) == 'W' ) {
		WSW = TRUE;
		{ callx(GARGCH,2,ERLIA); }
	}
	INSW = 5;
	switch ( *SDB.EDB.SPT ) {
	case 'A': goto INSA;
	case 'B': goto INSB;
	case 'D': goto INSD;
	}	if ( WSW == TRUE )
		goto ERLIA;

/*CASE OF MACRO EXPRESSION*/

	SDB.EDB.SPT = SDB.EDB.SPT-1;
	{ call(GETEXP,1); }
INV1:  { call(MDCONV,1); }
/*CSS*/FNCTEX: {	{ call(UNOPDB,1); }
		{ call(UNSDB,1); }
	}
	goto BSTREX;

/*ARG ETC*/

INSD:  INSW = 6;
	{ call(GETEXP,2); }
	if ( MEVAL == 0 && SDB.EDB.ARGPT != 0 )
		goto INSA1;
	goto INSA2;

INSB:  INSW = 4;
INSA:  { call(GETEXP,3); }
INSA2: VARPT = SDB.EDB.ARGPT;
	{ call(ER1TST,1); }
INSA1: SDB.EDB.DBUGPT = SDB.EDB.ARGPT;
	SDB.EDB.ARGNO = MEVAL;
	{ call(PRARG,1); }
	if ( WSW == TRUE ) {
		IDPT = SDB.EDB.SPT+1;
		IDLEN = SDB.STOPPT-IDPT;
		goto FNCTEX;
	}

/*TEST FOR PROTECTED INSERT*/

	if ( OPDB.OPTYP == PINSMK )
		SDB.HASHPT = ((struct str_SDB *)SDB.EDB.DBUGPT)->HASHPT;
	{ call(UNOPDB,2); }
	DIB.LFPT = SDB.EDB.STAKPT;
	SDB.TVARPT = ((struct str_SDB *)SDB.EDB.DBUGPT)->TVARPT;
	SDB.EDB.ARGPT = ((struct str_SDB *)SDB.EDB.DBUGPT)->EDB.ARGPT;
	goto BSNEXT;


/*CASE OF LABEL*/

INSL:  { call(GETEXP,4); }
	if ( MEVAL > 0 )
		goto INSL1;
	goto ERLME;
INSL1: {	{ call(UNOPDB,3); }
		{ call(UNSDB,2); }
	}
	if ( MEVAL == SDB.SKVAL )
		SDB.SKVAL = 0;

/*REMEMBER LABEL IF NECESSARY*/

	if ( LEVEL == 0 )
		goto BSNEXT;
	{ callx(SKLAB,1,INLMLT); }
	{	declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(SDB.EDB.LINECT);
		declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(SDB.EDB.SPT-SDB.STOPPT);
		declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(MEVAL);
		declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(SDB.LABPT);
	}
	SDB.LABPT = DIB.LFPT;
	goto BSNEXT;

INLMLT:	if ( indNM(CHANPT)+SDB.STOPPT == SDB.EDB.SPT )
		goto BSNEXT;
	goto ERLMD;





/*ACTION AT END OF PIECE OF TEXT*/

/*CSS*/ENTEXT: if ( NESTLV == 0 )
		goto ENTX1;
	if ( SDB.EDB.DBUGSW != 4 && SDB.EDB.DBUGSW != 2 )
		goto ENTX1;

/*END OF ARGUMENT --- LOOK AHEAD FOR EXCLUSIVE DELIMITER*/

	INSW = 6;
	{ call(SETPTS,1); }
	SDB.STOPPT = IDPT+IDLEN;
	SDB.EDB.SPT = IDPT-1;
	MASKSW = 5;
	goto BSLOOP;

/*SUBSEQUENTLY RETURNING AT*/

ENEXCL:	SDB.STOPPT = IDPT;
	if ( BINDIC == EXCLMK )
		goto DELLO;
ENTX1: { call(ERMTST,3); }
ENTX2: if ( SDB.EDB.DBUGSW == 2 )
		goto SAEXIT;
	{ call(UNSDB,3); }
	goto BSNEXT;


/*EXIT FROM OPERATION MACRO*/

MCEXIT:	{	{ call(UNOPDB,4); }
		{ call(UNSDB,4); }
	}
	goto BSNEXT;

/*ERROR EXIT FROM OPERATION MACRO*/

MCABRT:	{	{ call(UNOPDB,5); }
		{ call(UNSDB,5); }
	}
	{ PARPT = SDB.MTCHPT;	call(PRNAME,1); }
	mderputs(" ABORTED DUE TO ABOVE ERROR\n\n");
	goto BSNEXT;




/* SECTION MAINSUBS
   MAIN SUBROUTINES
*/










CHATOM:/* SUBROUTINE */

	if ( OPDB.ARGLEN == 0 )
		goto ERLIA;
	{ call(GTATOM,2); }
	if ( IDLEN == OPDB.ARGLEN )
		ReturnFrom(CHATOM)
	goto ERLIA;

/* ENDSUB */




CHEKID:/* SUBROUTINE */

	{ callx(GSATOM,2,ERLIA); }
	{ callx(GSATOM,3,CKRET); }
	goto ERLIA;
CKRET: ReturnFrom(CHEKID)

/* ENDSUB */




CKVALY:/* SUBROUTINE (PARPT)	EXIT: CONSTRUCTION HAS BEEN REDEFINED */

	if ( PARPT > DIB.ENDPT )
		goto CKVEX;
	TEMP = TYPE;
	TEMAPT = SDB.HASHPT+TEMP+(LHV - 1);
	if ( PARPT >= indPT(TEMAPT) )
		ExitFrom(CKVALY)
CKVEX: ReturnFrom(CKVALY)

/* ENDSUB */




CMPARE:/* SUBROUTINE (PARPT)	EXIT: COMPARISON FAILS */

	TEMAPT = PARPT+1;
	if ( IDLEN != indNM(TEMAPT) )
		ExitFrom(CMPARE)
	TEMAPT = TEMAPT+1;
	INFOPT = TEMAPT+IDLEN;
	TEMPT = IDPT;
CMP1:  if ( indCH(TEMPT) != indCH(TEMAPT) )
		ExitFrom(CMPARE)
	TEMPT = TEMPT+1;
	TEMAPT = TEMAPT+1;
	if ( TEMAPT != INFOPT )
		goto CMP1;
	ReturnFrom(CMPARE)

/* ENDSUB */




CORECT:/* SUBROUTINE */

	if ( NDEFPT > indPT(TEMPT) || indPT(TEMPT) > SDB.INFFPT )
		goto CREXIT;
	indPTl(TEMPT) = indPT(TEMPT)+IDLEN;
CREXIT:	ReturnFrom(CORECT)

/* ENDSUB */




DECALV:/* SUBROUTINE	EXIT: LEVEL OF CALLS HAS BECOME ZERO */

	NESTLV = NESTLV-1;
	if ( NESTLV == 0 )
		ExitFrom(DECALV)
	{	  DELPT = (cell*)indPT(DIB.LFPT++);
		  SDB.MTCHPT = (cell*)indPT(DIB.LFPT++);
		  SDB.EDB.MCHLIN = indNM(DIB.LFPT++);
	}
	CLLFPT = DIB.LFPT;
	ReturnFrom(DECALV)

/* ENDSUB */








ENCALL:/* SUBROUTINE */

	if ( NESTLV == 0 )
		goto ENTC1;
	{	declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(SDB.EDB.MCHLIN);
		declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(SDB.MTCHPT);
		declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(DELPT);
	}
ENTC1: CLLFPT = DIB.LFPT;
	DELPT = BINFPT+BINDIC-2;
	SDB.MTCHPT = BFNDPT;
	SDB.EDB.MCHLIN = SDB.EDB.LINECT;
	NESTLV = NESTLV+1;
	ReturnFrom(ENCALL)

/* ENDSUB */




ER1TST:/* SUBROUTINE */

	if ( VARPT == 0 )
		goto ERLME;
	if ( MEVAL > indNM(VARPT) )
		goto ERLME;
	if ( MEVAL > 0 )
		ReturnFrom(ER1TST)
	goto ERLME;

/* ENDSUB */




GARGCH:/* SUBROUTINE	EXIT: NO CHARACTER FOUND */

GAR1:  advnce(SDB.EDB.SPT,SDB.STOPPT,GAREX,FFPT,DIB.LFPT,SDB.EDB.LINECT)
	if ( indCH(SDB.EDB.SPT) == ' ' )
		goto GAR1;
	ReturnFrom(GARGCH)
GAREX: ExitFrom(GARGCH)

/* ENDSUB */




GETEXP:/* SUBROUTINE */

	SUM = 0;
	OLIDPT = SDB.EDB.SPT;
	VARSW = TRUE;
	MEVAL = 0;
GXP1:  OPSW = 0;
GXP3:  NEGVAL = 0;
GXP6:  { callx(GSATOM,4,GMEXIT); }
	switch ( *IDPT ) {
	case '+': goto GMP;
	case '-': goto GMM;
	case '*': goto GMT;
	case '/': goto GMD;
	}	if ( VARSW == FALSE )
		goto ERLIA;
	{	cell *pt = IDPT, ch = *pt++;
		MEVAL = 0;
		if ( !isdigit(ch) ) goto GXP2;
		for (;;) { 
			MEVAL = MEVAL*10 + digitvalue(ch);
			if ( pt > SDB.EDB.SPT ) break;
			ch = *pt++;
			if ( !isdigit(ch) ) goto ERLIA;
		}
	}
	goto GXP5;

GXP2:  { call(GMEADD,1); }
GXP5:  if ( NEGVAL == 1 )
		/*OVP*/MEVAL = -MEVAL;
	VARSW = FALSE;
	if ( OPSW == 0 )
		goto GXP3;
	{ call(MDOP,1); }
	goto GXP1;

/*MINUS AND PLUS*/

GMM:   NEGVAL = -NEGVAL+1;
GMP:   /*OVP*/SUM = SUM+MEVAL;
GXP4:  VARSW = TRUE;
	MEVAL = 0;
	goto GXP6;

/*DIVIDE AND TIMES*/

GMD:   OPSW = 2;
	goto GMT1;

GMT:   OPSW = 1;
GMT1:  if ( VARSW == TRUE )
		goto ERLIA;
	OP1 = MEVAL;
	goto GXP4;

GMEXIT:	if ( VARSW == TRUE )
		goto ERLIA;
	/*OVP*/MEVAL = MEVAL+SUM;
	IDPT = OLIDPT;
	ReturnFrom(GETEXP)

/* ENDSUB */




GMEADD:/* SUBROUTINE */

	FLAGPT = IDPT;
GMD3:  switch ( *IDPT ) {
	case 'P': goto GMD2;
	case 'S': goto GMD2;
	case 'T': goto GMD2;
	}	if ( IDPT == FLAGPT )
		goto ERLIA;
	{	cell *pt = IDPT, ch = *pt++;
		MEVAL = 0;
		if ( !isdigit(ch) ) goto ERLIA;
		for (;;) { 
			MEVAL = MEVAL*10 + digitvalue(ch);
			if ( pt > SDB.EDB.SPT ) break;
			ch = *pt++;
			if ( !isdigit(ch) ) goto ERLIA;
		}
	}
GMD1:  IDPT = IDPT-1;
	VARPT = DIB.PVARPT;
	if ( indCH(IDPT) == 'T' )
		VARPT = SDB.TVARPT;
	if ( indCH(IDPT) == 'S' )
		VARPT = SVARPT;
	{ call(ER1TST,2); }
		TEMPT = VARPT-MEVAL;
	MEVAL = indNM(TEMPT);
	if ( IDPT == FLAGPT )
		ReturnFrom(GMEADD)
	goto GMD1;

GMD2:  if ( IDPT == SDB.EDB.SPT )
		goto ERLIA;
	IDPT = IDPT+1;
	goto GMD3;

/* ENDSUB */




GSATOM:/* SUBROUTINE	EXIT: NO ATOM FOUND */

	{ callx(GARGCH,3,GSERR); }
	if ( indCH(SDB.EDB.SPT) == STOPCODE )
		goto GSERR;
	SDB.EDB.SPT = SDB.EDB.SPT-1;
	{ call(GTATOM,3); }
	ReturnFrom(GSATOM)

GSERR: SDB.EDB.SPT = SDB.EDB.SPT-1;
	ExitFrom(GSATOM)

/* ENDSUB */




GTATOM:/* SUBROUTINE */

	if ( LEVEL == 0 && SDB.SKVAL >= 0 && FFPT-SDB.EDB.SPT == 1 ) {
		FFPT = SDB.INFFPT;
		SDB.EDB.SPT = FFPT-1;
	}
	advnce(SDB.EDB.SPT,SDB.STOPPT,ENTEXT,FFPT,DIB.LFPT,SDB.EDB.LINECT)
	if ( indCH(SDB.EDB.SPT) == '\n' )
		/*OVP*/SDB.EDB.LINECT = SDB.EDB.LINECT+1;
	IDPT = SDB.EDB.SPT;
	IDLEN = 1;
	{	int ch = indCH(SDB.EDB.SPT);
		if ( !(isdigit(ch) || isletter(ch) || isidentx(ch)) )
			goto GT3;
	}
GT2:   advnce(SDB.EDB.SPT,SDB.STOPPT,ENDID,FFPT,DIB.LFPT,SDB.EDB.LINECT)
	{	int ch = indCH(SDB.EDB.SPT);
		if ( !(isdigit(ch) || isletter(ch) || isidentx(ch)) )
			goto ENDID;
	}
	IDLEN = IDLEN+1;
	goto GT2;

/*END OF IDENTIFIER*/

ENDID: SDB.EDB.SPT = SDB.EDB.SPT-1;
GT3:   ReturnFrom(GTATOM)

/* ENDSUB */




LUDEL:/* SUBROUTINE (PARPT)	EXIT: DELIMITER NOT FOUND */

	CHANPT = PARPT;
	if ( CHANPT == 0 ) goto MACERR;
	do { CHLINK = indNM(CHANPT);
		{ PARPT = CHANPT+1;	callx(CMPARE,3,LDCNT); }
		ReturnFrom(LUDEL)
LDCNT: CHANPT += CHLINK;
	} while ( CHLINK );
	ExitFrom(LUDEL)

/* ENDSUB */




LULAYK:/* SUBROUTINE	EXIT: LAYOUT CHARACTER FOUND */

	CHANPT = LAYCHN;
	if ( CHANPT == 0 ) goto MACERR;
	do { CHLINK = indNM(CHANPT);
		TEMPT = CHANPT+1;
		TIDPT = indNM(TEMPT)+TEMPT;

/*COMPARE WITH LIST OF LAYOUT CHARACTERS UNLESS CALLED FROM PRID ROUTINE*/

		if ( EXITSW != 2 ) {
			{ PARPT = TEMPT;	callx(CMPARE,4,LKCONT); }
			IDPT = TIDPT;
			IDLEN = 1;
		LULRET:	ReturnFrom(LULAYK)
		}
	LKCONT:	if ( indCH(TIDPT) == indCH(IDPT) )
		ExitFrom(LULAYK)
		if ( CHANPT == KSPACS )
		goto LULRET;
	CHANPT += CHLINK;
	} while ( CHLINK );

/* ENDSUB */




MKROOM:/* SUBROUTINE */

	TEMP = DIB.PVNUM;
	NDEFPT = DIB.PVARPT-TEMP;
	bumpff(FFPT,IDLEN,DIB.LFPT)
	moveB(NDEFPT,NDEFPT+IDLEN,FFPT-NDEFPT-IDLEN)
	SDB.EDB.DBUGPT = SDB.EDB.STAKPT;
MKLOOP:	TEMPSW = ((struct str_SDB *)SDB.EDB.DBUGPT)->EDB.DBUGSW;
	if ( TEMPSW == 1 )
		goto MRMAC;
	TEMPT = adr(((struct str_SDB *)SDB.EDB.DBUGPT)->EDB.SPT);
	{ call(CORECT,1); }
	TEMPT = adr(((struct str_SDB *)SDB.EDB.DBUGPT)->INFFPT);
	{ call(CORECT,2); }
	if ( TEMPSW == 0 )
		goto MREXIT;
	TEMPT = adr(((struct str_SDB *)SDB.EDB.DBUGPT)->STOPPT);
	{ call(CORECT,3); }
	if ( TEMPSW == 2 ) {
		TEMPT = ((struct str_SDB *)SDB.EDB.DBUGPT)->EDB.DBUGPT;
		goto MKR2;
	}
MKR1:  SDB.EDB.DBUGPT = ((struct str_SDB *)SDB.EDB.DBUGPT)->EDB.STAKPT;
	goto MKLOOP;

MRMAC: TEMPT = ((struct str_SDB *)SDB.EDB.DBUGPT)->EDB.ARGPT;
MKR2:  TEMPT = TEMPT-1;
	if ( indPT(TEMPT) == 0 )
		goto MKR1;
	{ call(CORECT,4); }
	goto MKR2;

MREXIT:	DIB.PVARPT = DIB.PVARPT+IDLEN;
	SDB.INFFPT = SDB.INFFPT+IDLEN;
	ReturnFrom(MKROOM)

/* ENDSUB */








PRARG:/* SUBROUTINE */

	SDB.HASHPT = OPDB.MHSHPT;
	{ call(SETPTS,2); }
	SDB.EDB.SPT = IDPT-1;
	SDB.STOPPT = IDPT+IDLEN;
	SDB.EDB.DBUGSW = INSW & 6;
	if ( SDB.EDB.DBUGSW == INSW )
		goto PRGEX;

/*DELETE SPACES*/

	{ callx(GSATOM,5,PRGEX); }
	SDB.EDB.SPT = IDPT-1;
PRG1:  SDB.STOPPT = SDB.STOPPT-1;
	if ( indCH(SDB.STOPPT) == ' ' )
		goto PRG1;
	SDB.STOPPT = SDB.STOPPT+1;
PRGEX: { call(PRSCAN,2); }
	ReturnFrom(PRARG)

/* ENDSUB */




PRSCAN:/* SUBROUTINE */

	SDB.OHSW = FALSE;
	SDB.SKVAL = 0;
	SDB.EDB.LINECT = 1;
	SDB.LABPT = 0;
	ReturnFrom(PRSCAN)

/* ENDSUB */




RESSP:/* SUBROUTINE	EXIT: NOT AT END OF CALL */

	SDB.EDB.SPT = BESPT;
	BESPT = 0;
	if ( BINDIC == EXCLMK )
		goto RESEX;
	SDB.EDB.LINECT = BESLIN;
	if ( BINDIC == ENDCHN )
		goto RESRET;
	ExitFrom(RESSP)

	/*EXCLUSIVE DELIMITER*/

RESEX: IDLEN = 0;
	BINDIC = ENDCHN;
	SDB.EDB.SPT = IDPT-1;
	if ( indCH(IDPT) == '\n' )
		SDB.EDB.LINECT = SDB.EDB.LINECT-1;
RESRET:	ReturnFrom(RESSP)

/* ENDSUB */




SBSTPL:/* SUBROUTINE */

	BESTPL = 0;
	if ( OPLEV != 0 )
		BESTPL = 8;
	if ( SDB.SKVAL != 0 )
		BESTPL = 6;
	ReturnFrom(SBSTPL)

/* ENDSUB */




SETPTS:/* SUBROUTINE */

	TEMP = SDB.EDB.ARGNO*2;
	if ( INSW == 6 )
		TEMP = TEMP+1;
	IDPT = indPT(SDB.EDB.DBUGPT-TEMP);
	IDLEN = indPT(SDB.EDB.DBUGPT-TEMP-1)-IDPT;
	ReturnFrom(SETPTS)

/* ENDSUB */




SKLAB:/* SUBROUTINE	EXIT: LABEL FOUND */

	CHANPT = SDB.LABPT;
SKLOOP:	if ( CHANPT == 0 )
		ReturnFrom(SKLAB)
	if ( indNM(CHANPT+1) == MEVAL ) {
		CHANPT = CHANPT+2;
		ExitFrom(SKLAB)
	}
	CHANPT = indPT(CHANPT);
	goto SKLOOP;

/* ENDSUB */




SMSKSW:/* SUBROUTINE */

	MASKSW = indSW(SDB.HASHPT+(LHV + 4)) & DIB.GLBWSW;
	ReturnFrom(SMSKSW)

/* ENDSUB */



STKHSH:/* SUBROUTINE */

	SDB.OHSW = TRUE;
	{ declf(FFPT,(LHV + 5),DIB.LFPT)
	move(SDB.HASHPT,DIB.LFPT,(LHV + 5))
	}
	SDB.HASHPT = DIB.LFPT;
	ReturnFrom(STKHSH)

/* ENDSUB */




SUBCHK:/* SUBROUTINE */

		if ( MEVAL > OPDB.OPTYP )
		goto SUBNUL;
	if ( MEVAL <= 0 )
		MEVAL = MEVAL+OPDB.OPTYP;
	if ( MEVAL > OPDB.SQNUM )
		ReturnFrom(SUBCHK)

/*MCSUB HAS NULL VALUE*/

SUBNUL:	IDLEN = 0;

	/*GO TO LABEL IN CODE TO PERFORM INSERT*/

	goto FNCTEX;

/* ENDSUB */




TESDEL:/* SUBROUTINE (PARPT) */

	INSW = 6;
	{ call(SETPTS,3); }
	MEVAL = 0;
	CHANPT = PARPT;
	if ( CHANPT == 0 ) goto MACERR;
	do { CHLINK = indNM(CHANPT);
		{ PARPT = CHANPT;	callx(CMPARE,5,TDCNT); }
		ReturnFrom(TESDEL)
	TDCNT: MEVAL = MEVAL+1;
	CHANPT += CHLINK;
	} while ( CHLINK );
	goto MACERR;

/* ENDSUB */




TEBEST:/* SUBROUTINE */

	TIDPT = IDPT;
	TSPT = SDB.EDB.SPT;
	TLINCT = SDB.EDB.LINECT;
	FNDPT = INFOPT-IDLEN-2;
TBSWIT:	if ( indNM(INFOPT) == SPCSMK ) {
		INFOPT = INFOPT+1;
		{ callx(GARGCH,4,TBSW1); }
	TBSW1: SDB.EDB.SPT = SDB.EDB.SPT-1;
	}
	{ PARPT = INFOPT;	callx(TEWITH,1,TBWITH); }
	if ( INDIC != EXCLMK )
		goto TB1;

/*EXCLUSIVE DELIMITER*/

	if ( BINDIC != EXCLMK )
		goto TB3;
	goto TB2;

/*NOT EXCLUSIVE DELIMITER*/

TB1:   if ( BINDIC == EXCLMK )
		goto TEBEX;
TB2:   if ( BESPT >= SDB.EDB.SPT )
		goto TEBEX;
TB3:   if ( HTABPT == 0 ) {

		/*SECONDARY DELIMITER CASE*/

		BESTPL = 5;
		goto UPDATE;
	}
	INFOPT = INFOPT+1;
	if ( indSW(INFOPT) != 0 )
		goto NOTSTP;
	/*CASE OF STOP MARKER*/
	if ( LEVEL != 0 )
		goto TEBEX;
	if ( SDB.SKVAL == 0 && SKIPLV == 0 )
		goto TEBEX;
	BESTPL = 9;
	goto UPDATE;
NOTSTP:	TEMPSW = indSW(INFOPT) & MASKSW;
	if ( TEMPSW == 0 )
		goto TEBEX;
	TYPE = indSW(INFOPT);
	if ( TYPE == 3 && MASKSW == 1 )
		goto TEBEX;
	{ PARPT = CHANPT;	callx(CKVALY,1,TEBEX); }
	INFOPT = INFOPT+1;
	BESTPL = TYPE;
UPDATE:	BFNDPT = FNDPT;
	BINFPT = INFOPT;
	BINDIC = INDIC;
	BESPT = SDB.EDB.SPT;
	BESLIN = SDB.EDB.LINECT;
TEBEX: IDPT = TIDPT;
	SDB.EDB.SPT = TSPT;
	IDLEN = SDB.EDB.SPT-IDPT+1;
	SDB.EDB.LINECT = TLINCT;
	ReturnFrom(TEBEST)


	/*COMPOSITE NAME*/

TBWITH:	advnce(SDB.EDB.SPT,SDB.STOPPT,TEBEX,FFPT,DIB.LFPT,SDB.EDB.LINECT)
	SDB.EDB.SPT = SDB.EDB.SPT-1;
	{ call(GTATOM,4); }
	if ( indCH(IDPT) == ' ' && INDIC == WTHSMK )
		goto TBWITH;
	{ PARPT = INFOPT;	callx(CMPARE,6,TEBEX); }
	goto TBSWIT;

/* ENDSUB */




TEWITH:/* SUBROUTINE (PARPT)	EXIT: WITH OR WITHS FOUND */

	INDIC = indNM(PARPT);
	if ( INDIC == WITHMK || INDIC == WTHSMK )
		ExitFrom(TEWITH)
	ReturnFrom(TEWITH)

/* ENDSUB */




UNOPDB:/* SUBROUTINE */

	FFPT = SDB.INFFPT;
	LEVEL = LEVEL-1;
	OPLEV = OPLEV-1;
	if ( OPLEV == 0 )
		ReturnFrom(UNOPDB)
	TEMPT = OPDB.TOPSPT;
	{ move(TEMPT,adr(OPDB),OPDBSZ)
	DIB.LFPT = (TEMPT) + (OPDBSZ);
	}
	ReturnFrom(UNOPDB)

/* ENDSUB */




UNSDB:/* SUBROUTINE */

	if ( SDB.EDB.DBUGSW == 1 )
		LEVEL = LEVEL-1;
	TEMPT = SDB.EDB.STAKPT;
	{ move(TEMPT,adr(SDB),SDBSZ)
	DIB.LFPT = (TEMPT) + (SDBSZ);
	}

/*DELETE TEXT OF CALL IF IN SOURCE TEXT*/

	if ( LEVEL != 0 )
		goto UNSDEX;
	SDB.EDB.SPT = SDB.EDB.SPT+1;
	TEMP = FFPT-SDB.EDB.SPT;
	if ( TEMP != 0 )
		move(SDB.EDB.SPT,SDB.INFFPT,TEMP)
	SDB.EDB.SPT = SDB.INFFPT-1;
	FFPT = SDB.INFFPT+TEMP;
UNSDEX:	ReturnFrom(UNSDB)

/* ENDSUB */




/*THE LINKROUTINE*/

STKARG:/* LINKROUTINE */	OPDB.LINKPT = Ret_STKARG;

	INSW = 3;
	{ call(PRARG,2); }
	OPDB.ARGLEN = 0;
	goto BSNEXT;

/*WHEN ARGUMENT HAS BEEN STACKED CONTROL RETURNS HERE*/

SAEXIT:	DIB.LFPT = OPDB.TOPSPT;
	SDB.STOPPT = FFPT;
	ERIAPT = SDB.STOPPT-OPDB.ARGLEN;
	SDB.EDB.SPT = ERIAPT-1;
	SDB.EDB.DBUGSW = 5;
	LinkBack(OPDB.LINKPT,STKARG)

/* ENDSUB */






/* SECTION OPMACS
   CODE FOR EACH INDIVIDUAL OPERATION MACRO
*/


/*CODE FOR MCALTERMAC*/

ALT:   SDB.EDB.ARGNO = 2;
	{ call(STKARG,2); }
	{ call(CHATOM,1); }
	OPDB.SQNUM = IDLEN;
	OPDB.SQPT = IDPT;
	SDB.EDB.ARGNO = 1;
	{ call(STKARG,3); }
	{ call(CHATOM,2); }
	{ PARPT = DELCHN;	callx(LUDEL,1,ERLIA); }
	OPDB.ARGLEN = OPDB.SQNUM;
	ERIAPT = OPDB.SQPT;
	SDB.EDB.ARGNO = 2;
ALT1:  if ( CHLINK-OPDB.ARGLEN <= 3 )
		goto ERLIA;
	SDB.EDB.SPT = CHANPT+3;

/*TEST FOR CASE OF N*/

	if ( SDB.EDB.SPT == KNPT )
		{	int ch = indCH(ERIAPT);
		if ( !(isdigit(ch) || isletter(ch) || isidentx(ch)) )
			goto ERLIA;
	}
	indNMl(CHANPT+2) = OPDB.ARGLEN;
	TEMPT = SDB.EDB.SPT+OPDB.ARGLEN;

/*MOVE NEXTLINK - TEMP IS NEEDED BECAUSE FIELDS MAY OVERLAP*/

	TEMP = indNM(INFOPT);
	indNMl(TEMPT) = TEMP;
	if ( indNM(TEMPT) != ENDCHN )
		indNMl(TEMPT) = indNM(TEMPT)+INFOPT-TEMPT;
	move(ERIAPT,SDB.EDB.SPT,OPDB.ARGLEN)
	CHANPT = CHANPT+CHLINK;
	{ PARPT = CHANPT;	callx(LUDEL,2,MCEXIT); }
	goto ALT1;




/*CODE FOR MCGOMAC*/

MGO:   if ( SDB.ARGCT == 1 )
		goto GODO;
	{ PARPT = DIF;	call(TESDEL,1); }
	OPDB.OPTYP = MEVAL;
	SDB.EDB.ARGNO = 2;
	{ PARPT = DGE;	call(TESDEL,2); }
	OPDB.SQNUM = 0;
	OPDB.SQSW = FALSE;
	switch ( MEVAL ) {
	case 0: goto GOGREQ;
	case 1: goto GOGRT;
	case 2: goto GOEN;
	case 3: goto GOBC;
	case 4: goto GOEQU;
	default: badswitch();}
/*CHARACTER COMPARISON*/

GOEQU: { call(STKARG,4); }
	OPDB.SQNUM = OPDB.ARGLEN;
	SDB.EDB.ARGNO = 3;
	{ call(STKARG,5); }
	if ( OPDB.ARGLEN != OPDB.SQNUM )
		goto GOFAIL;
	TEMPT = SDB.INFFPT;
GOEQ1: advnce(SDB.EDB.SPT,SDB.STOPPT,GOSUC,FFPT,DIB.LFPT,SDB.EDB.LINECT)
	if ( indCH(SDB.EDB.SPT) != indCH(TEMPT) )
		goto GOFAIL;
	TEMPT = TEMPT+1;
	goto GOEQ1;

/*BELONGS TO CLASS*/

GOBC:  { call(STKARG,6); }
	SDB.EDB.ARGNO = 3;
	{ call(STKARG,7); }
	{ call(CHEKID,1); }
	if ( IDLEN != 1 )
		goto ERLIA;
	goto MDGOBC;

/*NUMERICAL COMPARISON*/

GOGREQ:	OPDB.SQNUM = 1;
GOGRT: OPDB.SQSW = TRUE;
GOEN:  { call(STKARG,8); }
	{ call(GETEXP,5); }
	OPDB.SQNUM = OPDB.SQNUM+MEVAL;
	SDB.EDB.ARGNO = 3;
	{ call(STKARG,9); }
	{ call(GETEXP,6); }
	if ( OPDB.SQSW == FALSE ) {
		if ( MEVAL == OPDB.SQNUM )
		goto GOSUC;
		goto GOFAIL;
	}
	if ( MEVAL >= OPDB.SQNUM )
		goto GOFAIL;
GOSUC: OPDB.OPTYP = OPDB.OPTYP+1;
GOFAIL:	if ( OPDB.OPTYP != 1 )
		goto MCEXIT;
	SDB.EDB.ARGNO = 1;

/*PERFORM GO TO*/

GODO:  { call(STKARG,10); }
	{ callx(GARGCH,5,ERLIA); }
	if ( indCH(SDB.EDB.SPT) != 'L' )
		goto ERLIA;
	{ call(GETEXP,7); }
	if ( MEVAL == 0 ) {
		if ( LEVEL == 1 )
		goto ERLME;
		{	{ call(UNOPDB,6); }
		{ call(UNSDB,6); }
	}
		goto ENTX2;
	}
	if ( MEVAL <= 0 )
		goto ERLME;
	{	{ call(UNOPDB,7); }
		{ call(UNSDB,7); }
	}
	{ callx(SKLAB,2,LABFND); }
	SDB.SKVAL = MEVAL;
	SDB.SKLIN = SDB.EDB.MCHLIN;
	goto BSNEXT;

/*BACKWARDS GO TO*/

LABFND:	SDB.EDB.SPT = indNM(CHANPT)+SDB.STOPPT;
	SDB.EDB.LINECT = indNM(CHANPT+1);
	goto BSNEXT;




/*CODE FOR MCLENGMAC*/

LNG:   { call(STKARG,11); }
	MEVAL = OPDB.ARGLEN;

	/*GO TO LABEL IN CODE TO PERFORM INSERT*/

	goto INV1;





/*CODE FOR MCNOTEMAC*/

NTE:   { call(STKARG,12); }
	mderputs("\n");
	IDPT = ERIAPT;
	IDLEN = OPDB.ARGLEN;
	{	int i; 
		for (i = 0; i < IDLEN; i++)
			mderputc(indCH(IDPT+i));
	}
	{	{ call(UNOPDB,8); }
		{ call(UNSDB,8); }
	}
	if ( indNM(SVARPT-4) == 0 )
		goto ER2A;
	mderputs("\n");
	goto BSNEXT;




/*CODE FOR MCPVARMAC*/

PVR:   { call(STKARG,13); }
	{ call(GETEXP,8); }
	IDLEN = MEVAL-DIB.PVNUM;
	if ( IDLEN <= 0 )
		goto MCEXIT;
		{ call(MKROOM,1); }
	/*ZEROIZE NEW PVARS*/
	TEMPT = NDEFPT+IDLEN;
ZNPLP: TEMPT = TEMPT-1;
	indNMl(TEMPT) = 0;
	if ( TEMPT > NDEFPT )
		goto ZNPLP;
	indNMl(DIB.PVARPT) = DIB.PVNUM = MEVAL;
	goto MCEXIT;




/*CODE FOR MCSETMAC*/

MSET:  { call(STKARG,14); }
	{ call(CHEKID,2); }
	SDB.EDB.SPT = IDPT+IDLEN-1;
	{ call(GMEADD,2); }
	OPDB.SQPT = TEMPT;
	SDB.EDB.ARGNO = 2;
	{ call(STKARG,15); }
	{ call(GETEXP,9); }
	indNMl(OPDB.SQPT) = MEVAL;
	goto MCEXIT;




/*CODE FOR MCSUBMAC*/

SUB:   { call(STKARG,16); }
	OPDB.OPTYP = OPDB.ARGLEN;
	SDB.EDB.ARGNO = 2;
	{ call(STKARG,17); }
	{ call(GETEXP,10); }
	OPDB.SQNUM = 0;
	{ call(SUBCHK,1); }
	OPDB.SQNUM = MEVAL-1;
	SDB.EDB.ARGNO = 3;
	{ call(STKARG,18); }
	{ call(GETEXP,11); }
	{ call(SUBCHK,2); }
	IDLEN = MEVAL-OPDB.SQNUM;
	IDPT = SDB.INFFPT+OPDB.SQNUM;

	/*GO TO LABEL IN CODE TO PERFORM INSERT*/

	goto FNCTEX;





/*CODE FOR MCNO--- MACROS*/


MWN:   indSWl(SDB.HASHPT+(LHV + 4)) = 7;

/*ABOVE STATEMENT APPLIES ONLY TO MCNOWARNMAC*/

MNO:   	indPTl(SDB.HASHPT+TYPE+LHV) = SDB.EDB.DBUGPT+SDBSZ;
	goto MCEXIT;




/*CODE FOR MCWARNMAC*/

WRN:   OPDB.NTYPSW = 2;
	goto EVTREE;


/*CODE FOR MCSTOPMAC*/

STP:   OPDB.NTYPSW = 0;
	goto EVTREE;




/*CODE FOR MCDEFMAC*/

DEF:   SDB.EDB.ARGNO = SDB.ARGCT-1;
	{ PARPT = DAS;	call(TESDEL,3); }
	OPDB.SQSW = FALSE;
	if ( MEVAL != 0 )
		OPDB.SQSW = TRUE;
	OPDB.SQNUM = 3;
	if ( SDB.ARGCT == 2 )
		goto DEF1;
	SDB.EDB.ARGNO = 1;
	{ call(STKARG,19); }
	{ call(GETEXP,12); }
	if ( MEVAL >= 3 )
		OPDB.SQNUM = MEVAL;
	FFPT = SDB.INFFPT;
DEF1:  SDB.EDB.ARGNO = indNM(SDB.EDB.DBUGPT);
	{ call(STKARG,20); }
	SDB.EDB.ARGNO = SDB.EDB.ARGNO-1;
	OPDB.NTYPSW = 1;
	goto EVTREE;




/*CODE FOR MCINSMAC*/

INS:   OPDB.SQNUM = PINSMK;
	OPDB.NTYPSW = 3;
	if ( SDB.ARGCT == 1 )
		goto EVTREE;
	{ call(STKARG,21); }
	{ call(CHEKID,3); }
	if ( IDLEN != 1 )
		goto ERLIA;
	switch ( *IDPT ) {
	case 'P': goto EVTR2;
	case 'U': goto MINSU;
	}	goto ERLIA;

MINSU: OPDB.SQNUM = UINSMK;
	goto EVTR2;




/*CODE FOR MCSKIPMAC*/

SKIP:  OPDB.SQSW = 0;
	OPDB.NTYPSW = 4;
	if ( SDB.ARGCT == 1 )
		goto EVTREE;
	{ call(STKARG,22); }
SK3:   { callx(GARGCH,6,EVTR2); }
	switch ( *SDB.EDB.SPT ) {
	case 'D': goto SKD;
	case 'T': goto SKT;
	case 'M': goto SKM;
	}	goto ERLIA;

SKD:   OPDB.SQSW = OPDB.SQSW | 1;
	goto SK3;

SKT:   OPDB.SQSW = OPDB.SQSW | 2;
	goto SK3;

SKM:   OPDB.SQSW = OPDB.SQSW | 4;
	goto SK3;

EVTR2: SDB.EDB.ARGNO = 2;

/*DEAL WITH STRUCTURE REPRESENTATION*/

EVTREE:	{ call(STKARG,23); }
	NODEPT = 0;
	OPTLEV = DELCT = 0;
	bumpff(FFPT,1,DIB.LFPT)
	EXITSW = FALSE;
	LNODPT = DIB.LFPT;
	KEYSW = NODESW = CONSW = TRUE;
	{ call(GETDEL,1); }
EV1:   {	*FFPT = (cell)(OPDB.NTYPSW);
		bumpff(FFPT,1,DIB.LFPT)
	}
	switch ( OPDB.NTYPSW ) {
	case 0: goto EV2;
	case 1: goto EVMAC;
	case 2: goto EV2;
	case 3: goto EVINS;
	case 4: goto EVSKIP;
	default: badswitch();}
EVMAC: if ( OPDB.SQSW != FALSE )
		{	*FFPT = (cell)(STRMK);
		bumpff(FFPT,1,DIB.LFPT)
	}
	{	*FFPT = (cell)(SDB.STOPPT-FFPT);
		bumpff(FFPT,1,DIB.LFPT)
	}
	{	*FFPT = (cell)(SDB.INFFPT+OPDB.ARGLEN-FFPT);
		bumpff(FFPT,1,DIB.LFPT)
	}
EVINS: {	*FFPT = (cell)(OPDB.SQNUM);
		bumpff(FFPT,1,DIB.LFPT)
	}
	goto EV2;

EVSKIP:	{	*FFPT = (cell)(OPDB.SQSW);
		bumpff(FFPT,1,DIB.LFPT)
	}
EV2:   { call(GETDEL,2); }
	goto EV2;


/*ACTION AT OPT*/

/*CSS*/EVOPT:  OPTLEV = OPTLEV+1;
	{ declf(FFPT,ALLSZ,DIB.LFPT)
	move(adr(ALL),DIB.LFPT,ALLSZ)
	}
	ALL.OPTPT = ALL.OPTHPT = FFPT;
	ALL.ALLPT = 0;
	NODESW = FALSE;
	{ call(GETDEL,3); }
EVCONT:	if ( DELCT == 0 )
		goto EV1;
	goto EV2;


/*ACTION AT OR*/

/*CSS*/EVOR:   { call(JOINCH,1); }
	if ( DELCT == 0 )
		bumpff(FFPT,1,DIB.LFPT)
	NODEPT = ALL.OPTPT;
	ALL.OPTPT = FFPT;
	NODESW = TRUE;
	{ call(GETDEL,4); }

/*CHECK THAT NAME OF BRANCH IS UNIQUE*/

	CHANPT = ALL.OPTHPT;
	if ( CHANPT == 0 ) goto MACERR;
	do { CHLINK = indNM(CHANPT);
		if ( CHANPT == ALL.OPTPT )
		goto EVCONT;
		IDPT = ALL.OPTPT;
		INFOPT = CHANPT;
	EVOR4: IDLEN = indNM(IDPT+1);
		IDPT = IDPT+2;
		{ PARPT = INFOPT;	callx(CMPARE,7,EVDIFF); }
		IDPT = IDPT+IDLEN;

	/*CHECK WITH, WITHS AND SPACES*/

		{ call(TESPAC,1); }
		TEMPT = INFOPT;
		INFOPT = IDPT;
		IDPT = TEMPT;
		{ call(TESPAC,2); }
		{ PARPT = INFOPT;	callx(TEWITH,2,EVOR1); }
		{ PARPT = IDPT;	callx(TEWITH,3,EVDIFF); }
		goto ERLIA;

	EVOR1: { PARPT = IDPT;	callx(TEWITH,4,EVOR4); }
EVDIFF:	CHANPT += CHLINK;
	} while ( CHLINK );


/*ACTION AT END OF STRING*/

/*CSS*/EVEXIT: if ( DELCT == 0 || OPTLEV != 0 )
		goto ERLIA;
	CHANPT = NODEPT;
	if ( CHANPT == 0 ) goto EVEX1;
	do { CHLINK = indNM(CHANPT);
		indNMl(CHANPT) = ENDCHN;
	CHANPT += CHLINK;
	} while ( CHLINK );

/*CHECK THAT ALL NODES HAVE BEEN PLACED*/

EVEX2: if ( DIB.LFPT == OPDB.TOPSPT )
		goto PLDEF;
	if ( indSW(DIB.LFPT+1) == 0 )
		goto ERLIA;
	DIB.LFPT = DIB.LFPT+3;
	goto EVEX2;

EVEX1: if ( EXITSW == FALSE )
		goto ERLIA;
	goto EVEX2;


/*ACTION AFTER PROCESSING OF STRUCTURE REPRESENTATION*/

PLDEF: OFFSET = 1;
	IDLEN = FFPT-SDB.STOPPT;
	switch ( OPDB.NTYPSW ) {
	case 0: goto PLSTOP;
	case 1: goto PLMAC;
	case 2: goto PLWARN;
	case 3: goto PLINS;
	case 4: goto ADDENV;
	default: badswitch();}
/*MACRO CASE -- MAKE DELIMITER STRUCTURE ADJACENT TO REPLACEMENT TEXT*/

PLMAC: move(SDB.STOPPT,ERIAPT,IDLEN)
	SDB.STOPPT = SDB.INFFPT;
	FFPT = FFPT-OPDB.ARGLEN;
	OFFSET = OFFSET+ERIAPT-SDB.STOPPT;
	IDLEN = FFPT-SDB.STOPPT;
	goto ADDENV;

/*WARNING CASE*/

PLWARN:	if ( DELCT != 1 )
		goto ERLIA;
	if ( OPDB.OPTYP == OPMK )
		goto PLWG;
	indSWl(SDB.HASHPT+(LHV + 4)) = 6;
	goto ADDENV;
PLWG:  DIB.GLBWSW = 6;
	goto ADDENV;

/*STOP MARKER CASE*/

PLSTOP:	if ( DELCT != 1 )
		goto ERLIA;
	goto ADDENV;

/*INSERT CASE*/

PLINS: if ( DELCT != 2 )
		goto ERLIA;

/*ADD TO ENVIRONMENT*/

ADDENV:	IDPT = SDB.STOPPT;
	if ( OPDB.OPTYP == LOCMK )
		goto LOCDEF;
	{ call(MKROOM,2); }
	IDPT = IDPT+IDLEN;
	{	{ call(UNOPDB,9); }
		{ call(UNSDB,9); }
	}
	goto PLD1;

/*LOCAL CASE*/

LOCDEF:	{	{ call(UNOPDB,10); }
		{ call(UNSDB,10); }
	}
	declf(FFPT,IDLEN,DIB.LFPT)
	NDEFPT = DIB.LFPT;
PLD1:  BESPT = SDB.EDB.SPT;
	moveB(IDPT,NDEFPT,IDLEN)
	CHANPT = NDEFPT+OFFSET;
	if ( CHANPT == 0 ) goto MACERR;
	do { CHLINK = indNM(CHANPT);
		IDPT = CHANPT+1;
		IDLEN = indNM(IDPT);
		IDPT = IDPT+1;
		SDB.EDB.SPT = IDPT+IDLEN-1;
		HTABPT = SDB.HASHPT + (OFFSET = mdfind(IDPT, IDLEN)); 
		OFFSET = HTABPT-SDB.HASHPT;
		if ( NDEFPT == DIB.LFPT )
		goto FLLCHN;
		/*FIND WHERE TO INSERT GLOBAL NAME*/
	FENLOC:	if ( DIB.LFPT > indPT(HTABPT) )
		goto FLLCHN;
		if ( indPT(HTABPT) > DIB.ENDPT )
		goto FLLCHN;
		HTABPT = indPT(HTABPT);
		goto FENLOC;
	FLLCHN:	TEMPT = CHANPT-1;
		indPTl(TEMPT) = indPT(HTABPT);
		indPTl(HTABPT) = TEMPT;
		if ( NDEFPT == DIB.LFPT )
		goto PLDCH;
		TEMAPT = SDB.HASHPT;
	BCHSH: TEMAPT = indPT(TEMAPT+(LHV + 5));
		if ( TEMAPT == 0 )
		goto PLDCH;
		HTABPT = TEMAPT+OFFSET;
		if ( indPT(HTABPT) == indPT(TEMPT) )
		indPTl(HTABPT) = TEMPT;
		goto BCHSH;
PLDCH: CHANPT += CHLINK;
	} while ( CHLINK );
	SDB.EDB.SPT = BESPT;
	goto BSNEXT;



/* SECTION DEFSUBS
   SUBROUTINES USED IN SETTING UP DELIMITER STRUCTURES
*/



ERTEST:/* SUBROUTINE (PARSW) */

	if ( PARSW == FALSE )
		goto ERLIA;
	if ( OPDB.NTYPSW == 1 || OPDB.NTYPSW == 4 )
		ReturnFrom(ERTEST)
	goto ERLIA;

/* ENDSUB */




GETDEL:/* SUBROUTINE */

GDNEXT:	TYPE = 3;
	{ callx(GSRATM,1,EVEXIT); }
GD1:   OLDSPT = SDB.EDB.SPT;
	{ callx(KEYSRC,1,GDKEY); }
	if ( indCH(IDPT) == indCH(KNPT) && IDLEN != 1 )
		goto TRYNOD;

/*CASE OF DELIMITER*/

GD2:   if ( TYPE != 3 )
		goto GDW1;

	/*PLACE LID ON FSTACK AND LINK IT UP*/

	{ PARPT = FFPT;	call(SNODCH,1); }
	{	*FFPT = (cell)(ENDCHN);
		bumpff(FFPT,1,DIB.LFPT)
	}
GTLOOP:	{	*FFPT = (cell)(IDLEN);
		bumpff(FFPT,1,DIB.LFPT)
	}
	{ cell *LV4 = FFPT;
	bumpff(FFPT,IDLEN,DIB.LFPT)
	move(IDPT,LV4,IDLEN)
	}

/*LOOK AHEAD FOR WITH OR WITHS*/

	EXIDPT = IDPT;
	{ callx(GSRATM,2,GTEXIT); }
	{ callx(KEYSRC,2,GDWITH); }
GTEXIT:	if ( EXIDPT == SPCSRP )
		{	*FFPT = (cell)(SPCSMK);
		bumpff(FFPT,1,DIB.LFPT)
	}
	SDB.EDB.SPT = OLDSPT;
	NODEPT = FFPT;
	{	*FFPT = (cell)(ENDCHN);
		bumpff(FFPT,1,DIB.LFPT)
	}
GD4:   if ( OPTLEV == 0 )
		DELCT = DELCT+1;
	NODESW = KEYSW = TRUE;
	ReturnFrom(GETDEL)


/*TEST FOR WITHS OR WITH*/

GDWITH:	if ( TYPE >= 2 )
		goto GTEXIT;
	if ( TYPE == 0 && EXIDPT != SPCSRP ) {
		{	*FFPT = (cell)(WITHMK);
		bumpff(FFPT,1,DIB.LFPT)
	}
		goto GDW2;
	}
	{	*FFPT = (cell)(WTHSMK);
		bumpff(FFPT,1,DIB.LFPT)
	}
GDW2:  KEYSW = NODESW = FALSE;
	{ callx(GSRATM,3,ERLIA); }
	goto GD1;

/*SUBSEQUENTLY RETURNING HERE TO PERFORM CHECKING*/

GDW1:  if ( TYPE == 1 ) {
		if ( indCH(IDPT) != ' ' )
		goto GTLOOP;

	/*CONVERT   WITHS SPACE   TO   WITH SPACES*/

		indNMl(FFPT-1) = WITHMK;
		IDPT = SPCSRP;
		goto GTLOOP;
	}
	{	int ch = indCH(IDPT);
		if ( !(isdigit(ch) || isletter(ch) || isidentx(ch)) )
			goto GTLOOP;
	}
	{	int ch = indCH(FFPT-2);
		if ( !(isdigit(ch) || isletter(ch) || isidentx(ch)) )
			goto GTLOOP;
	}
	goto ERLIA;


/*CASE OF KEYWORD*/

GDKEY: { PARSW = KEYSW;	call(ERTEST,1); }
	KEYSW = FALSE;
	switch ( TYPE ) {
	case 0: goto ERLIA;
	case 1: goto ERLIA;
	case 2: goto EVOPT;
	case 3: goto EVOR;
	case 4: goto GDALL;
	default: badswitch();}

/*ACTION AT ALL*/

GDALL: { call(JOINCH,2); }
	NODEPT = ALL.ALLPT;
	CONSW = FALSE;
	{ move(DIB.LFPT,adr(ALL),ALLSZ)
	DIB.LFPT = (DIB.LFPT) + (ALLSZ);
	}
	OPTLEV = OPTLEV-1;
	goto GD4;



/*NODE IS FALSE ALARM*/

GD3:   IDPT = IDPT-1;
	goto GD2;


/*TEST FOR NODE*/

TRYNOD:	IDPT = IDPT+1;
	{	cell *pt = IDPT, ch = *pt++;
		MEVAL = 0;
		if ( !isdigit(ch) ) goto GD3;
		for (;;) { 
			MEVAL = MEVAL*10 + digitvalue(ch);
			if ( pt > SDB.EDB.SPT ) break;
			ch = *pt++;
			if ( !isdigit(ch) ) goto ERLIA;
		}
	}
	{ PARSW = NODESW;	call(ERTEST,2); }
	NODESW = FALSE;

/*TEST WHETHER PLACING OR GO TO*/

	{ callx(GSRATM,4,NDGO); }
	{ callx(KEYSRC,3,NDKEY); }

/*CASE OF PLACING*/

NDPLAC:	if ( MEVAL == 0 )
		goto ERLIA;
	CONSW = TRUE;
	{ callx(PLNODE,1,GNOD1); }
	if ( indSW(NNODPT) == 1 )
		goto ERLIA;
	{ PARPT = FFPT;	call(SNODCH,2); }
	NODEPT = TEMPT;
GNOD1: indSWl(NNODPT) = 1;
	indPTl(NNODPT+1) = FFPT;
	goto GNOD4;


NDKEY: switch ( TYPE ) {
	case 0: goto ERLIA;
	case 1: goto ERLIA;
	case 2: goto NDPLAC;
	case 3: goto NDGO;
	case 4: goto NDGO;
	default: badswitch();}

/*NODE IS GONE TO*/

NDGO:  if ( MEVAL == 0 )
		goto NDN0;
	if ( NODEPT == 0 )
		goto ERLIA;
	{ callx(PLNODE,2,NUNODE); }
	if ( indSW(NNODPT) == 1 )
		goto OLDNOD;
	CHANPT = TEMPT;
	if ( CHANPT == 0 ) goto NUND1;
	do { CHLINK = indNM(CHANPT);
	CHANPT += CHLINK;
	} while ( CHLINK );
	indNMl(CHANPT) = NODEPT-CHANPT;
	goto GNOD3;

NUNODE:	indSWl(NNODPT) = 0;
NUND1: indPTl(NNODPT+1) = NODEPT;
GNOD3: NODEPT = 0;
GNOD4: SDB.EDB.SPT = OLDSPT;
	goto GDNEXT;


/*GOING TO OLD NODE*/

OLDNOD:	{ PARPT = TEMPT;	call(SNODCH,3); }
	goto GNOD3;


/*NODE N0*/

NDN0:  CHANPT = NODEPT;
	if ( CHANPT == 0 ) goto ERLIA;
	do { CHLINK = indNM(CHANPT);
		indNMl(CHANPT) = EXCLMK;
	CHANPT += CHLINK;
	} while ( CHLINK );
	EXITSW = TRUE;
	goto GNOD3;

/* ENDSUB */




GSRATM:/* SUBROUTINE	EXIT: END OF STRUCTURE REPRESENTATION */

GSR1:  if ( SDB.STOPPT-SDB.EDB.SPT == 1 )
		ExitFrom(GSRATM)
	{ call(GTATOM,5); }
	{ callx(LULAYK,1,GSR1); }
	ReturnFrom(GSRATM)

/* ENDSUB */




JOINCH:/* SUBROUTINE */

	if ( OPTLEV == 0 )
		goto ERLIA;

/*ADD NODEPT CHAIN TO HEAD OF ALLPT CHAIN*/

	CHANPT = NODEPT;
	if ( CHANPT == 0 ) goto JC1;
	do { CHLINK = indNM(CHANPT);
	CHANPT += CHLINK;
	} while ( CHLINK );
	if ( ALL.ALLPT != 0 )
		indNMl(CHANPT) = ALL.ALLPT-CHANPT;
	ALL.ALLPT = NODEPT;
JC1:   ReturnFrom(JOINCH)

/* ENDSUB */




KEYSRC:/* SUBROUTINE	EXIT: KEYWORD FOUND */

	{ PARPT = KEYCHN;	callx(LUDEL,3,KEYRET); }
	TYPE = indNM(CHANPT+1);
	ExitFrom(KEYSRC)

KEYRET:	ReturnFrom(KEYSRC)

/* ENDSUB */




PLNODE:/* SUBROUTINE	EXIT: NODE IS NEW */

	NNODPT = LNODPT;
PLN2:  if ( NNODPT == OPDB.TOPSPT )
		goto PLN1;
	if ( indNM(NNODPT) == MEVAL ) {
		NNODPT = NNODPT+1;
		TEMPT = indPT(NNODPT+1);
		ReturnFrom(PLNODE)
	}
	NNODPT = NNODPT+3;
	goto PLN2;


/*RESERVE NEW NODE*/

PLN1:  OLLFPT = DIB.LFPT;
	declf(FFPT,3,DIB.LFPT)
	if ( LNODPT != OLLFPT ) {
		move(OLLFPT,DIB.LFPT,LNODPT-OLLFPT)
	}
	LNODPT = LNODPT-3;
	indNMl(LNODPT) = MEVAL;
	NNODPT = LNODPT+1;
	ExitFrom(PLNODE)

/* ENDSUB */




SNODCH:/* SUBROUTINE (PARPT) */

	TEMAPT = PARPT;
	CHANPT = NODEPT;
	if ( CHANPT == 0 ) goto SND1;
	do { CHLINK = indNM(CHANPT);
		indNMl(CHANPT) = TEMAPT-CHANPT;
	CHANPT += CHLINK;
	} while ( CHLINK );
	ReturnFrom(SNODCH)

SND1:  if ( CONSW == FALSE )
		goto ERLIA;
	ReturnFrom(SNODCH)

/* ENDSUB */




TESPAC:/* SUBROUTINE */

	if ( indNM(INFOPT) != SPCSMK && indNM(INFOPT) != WTHSMK )
		goto TSP1;
TSP2:  if ( indNM(IDPT) == WITHMK && indCH(IDPT+2) == ' ' ) {
		IDPT = IDPT+3;
		goto TSP2;
	}
TSP1:  ReturnFrom(TESPAC)

/* ENDSUB */




/* SECTION ERR
   ERROR ROUTINES
*/



/*ILLEGAL MACRO ELEMENT*/

/*CSS*/ERLME:  { call(PRERR,1); }
	IDLEN = 1;
	{	int i; 
		for (i = 0; i < IDLEN; i++)
			mderputc(indCH(IDPT+i));
	}
	{ PARNM = MEVAL;	call(PRNUM,1); }
	mderputs(" IS ILLEGAL MACRO ELEMENT");
ER1A:  { call(PRCTXT,1); }
	goto MCABRT;




/*MULTIPLY-DEFINED LABEL*/

ERLMD: { call(PRERR,2); }
	mderputs("LABEL ");
	{ PARNM = MEVAL;	call(PRNUM,2); }
	mderputs(" IS MULTIPLY-DEFINED");
ER2A:  { call(PRCTXT,2); }
	goto BSNEXT;




/*ILLEGAL INPUT CHARACTER*/

ERSIC:/* SUBROUTINE */

	{	declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(IDPT);
		declf(FFPT,1,DIB.LFPT)
		*DIB.LFPT = (cell)(IDLEN);
	}
	{ call(PRERR,3); }
	mderputs("ILLEGAL INPUT CHARACTER");
	{ call(PRCTXT,3); }
	{	  IDLEN = indNM(DIB.LFPT++);
		  IDPT = (cell*)indPT(DIB.LFPT++);
	}
	ReturnFrom(ERSIC)

/* ENDSUB */




/*ILLEGAL NAME AFTER WARNING*/

ERSNW:/* SUBROUTINE */

	{ call(PRERR,4); }
	mderputs("ILLEGAL MACRO NAME AFTER WARNING");
	{ call(PRVIZ,1); }
	ReturnFrom(ERSNW)

/* ENDSUB */




/*TEST FOR MISMATCHES*/

ERMTST:/* SUBROUTINE */

	if ( SKIPLV == 0 && SDB.SKVAL == 0 )
		ReturnFrom(ERMTST)
	{ call(PRERR,5); }
	{ call(PRMISS,1); }
	ReturnFrom(ERMTST)

/* ENDSUB */




/*STACK OVERFLOW*/

/*CSS*/ERLSO:  { call(PRERR,6); }
	mderputs("PROCESS ABORTED FOR LACK OF STORAGE");
	if ( SDB.EDB.DBUGSW != 0 )
		goto ER7A;
	if ( SKIPLV == 0 && SDB.SKVAL == 0 )
		goto ER7A;
	mderputs(" POSSIBLY DUE TO\n");
	{ call(PRMISS,2); }
	goto MDABRT;

ER7A:  { call(PRCTXT,4); }
	goto MDABRT;




/*ARITHMETIC OVERFLOW*/

/*CSS*/ERLOVF: { call(PRERR,7); }
	mderputs("ARITHMETIC OVERFLOW");
	goto ER1A;




/*ILLEGAL ARGUMENT*/

/*CSS*/ERLIA:  { call(PRERR,8); }
	mderputs("ARGUMENT ");
	{ PARNM = SDB.EDB.ARGNO;	call(PRNUM,3); }
	mderputs(" HAS ILLEGAL VALUE");
	IDLEN = OPDB.ARGLEN;
	IDPT = ERIAPT;
	{ call(PRVIZ,2); }
	goto MCABRT;




/*SYSTEM ERROR*/

/*CSS*/MACERR: { call(PRERR,9); }
	mderputs("SYSTEM ERROR\n\n");
	goto MDABRT;



/*SUBROUTINES FOR ERROR PRINT-OUTS*/

PRCTXT:/* SUBROUTINE */

	move(adr(SDB.EDB),ETEMPT,EDBSZ)
	mderputs("\n\nDETECTED IN\n");
	if ( SDB.EDB.DBUGSW == 5 )
		goto EROP;
PRCT2: { PARNM = SDB.EDB.LINECT;	call(PRLINO,1); }
PRCT3: mderputs(" OF ");
	switch ( SDB.EDB.DBUGSW ) {
	case 0: goto ERPSRC;
	case 1: goto ERMAC;
	case 2: goto ERARG;
	case 3: goto MACERR;
	case 4: goto ERARG;
	case 5: goto MACERR;
	case 6: goto ERDEL;
	default: badswitch();}

/*IN MACRO*/

ERMAC: { PARPT = SDB.EDB.DBUGPT;	call(PRNAME,2); }
	mderputs(" WITH ");
	if ( indNM(SDB.EDB.ARGPT) == 0 )
		mderputs("NO ");
	mderputs("ARGUMENTS");
	SDB.EDB.ARGNO = 0;
	INSW = 4;
	SDB.EDB.DBUGPT = SDB.EDB.ARGPT;
PALOOP:	if ( indNM(SDB.EDB.ARGPT) == SDB.EDB.ARGNO )
		goto PRCT1;
	mderputs("\n");
	SDB.EDB.ARGNO = SDB.EDB.ARGNO+1;
	{ PARNM = SDB.EDB.ARGNO;	call(PRNUM,4); }
	mderputs(")    ");
	{ call(SETPTS,4); }
	{ call(PRID,1); }
	goto PALOOP;

PRCT1: mderputs("\nCALLED FROM\n");
PRNEXT:	TEMPT = SDB.EDB.STAKPT+1;
	move(TEMPT,adr(SDB.EDB),EDBSZ)
	if ( SDB.EDB.MCHLIN == SDB.EDB.LINECT )
		goto PRCT2;
	if ( indCH(SDB.EDB.SPT) == '\n' ) {
		SDB.EDB.LINECT = SDB.EDB.LINECT-1;
		if ( SDB.EDB.LINECT == SDB.EDB.MCHLIN )
		goto PRCT2;
	}
	mderputs("LINES ");
	{ PARNM = SDB.EDB.MCHLIN;	call(PRNUM,5); }
	mderputs(" TO ");
	{ PARNM = SDB.EDB.LINECT;	call(PRNUM,6); }
	goto PRCT3;


/*IN ARGUMENT*/

ERARG: mderputs("ARGUMENT ");
	goto ERDL1;


/*IN DELIMITER*/

ERDEL: mderputs("DELIMITER ");
ERDL1: { PARNM = SDB.EDB.ARGNO;	call(PRNUM,7); }
	mderputs(" OF ");

/*IN OPERATION MACRO, ARGUMENT OR DELIMITER*/

EROP:  SDB.EDB.ARGPT = SDB.EDB.DBUGPT;
	SDB.EDB.DBUGPT = ((struct str_SDB *)SDB.EDB.DBUGPT)->MTCHPT;
	if ( SDB.EDB.DBUGSW == 5 )
		goto ERMAC;
	{ PARPT = SDB.EDB.DBUGPT;	call(PRNAME,3); }
	mderputs(" EVALUATED IN\n");
	if ( SDB.EDB.DBUGSW == 2 )
		goto ERMAC;
	goto PRNEXT;



/*IN SOURCE TEXT*/

ERPSRC:	mderputs("SOURCE TEXT\n\n\n");
	move(ETEMPT,adr(SDB.EDB),EDBSZ)
	ReturnFrom(PRCTXT)

/* ENDSUB */




PRERR:/* SUBROUTINE */

	mderputs("\n\n\nERROR(S)\n");
	/*OVP*/indNMl(SVARPT-5*1) = indNM(SVARPT-5*1) + 1;
	ReturnFrom(PRERR)

/* ENDSUB */




PRID:/* SUBROUTINE */

	if ( IDLEN == 0 ) {
		mderputs("(NULL)");
		goto PRIDEX;
	}
	if ( IDLEN != 1 )
		goto PRID1;

/*TEST IF LAYOUT CHARACTER*/

	EXITSW = 2;
	{ callx(LULAYK,2,PRID2); }
	goto PRID1;

/*PRINT KEYWORD FOR LAYOUT CHARACTER*/

PRID2: IDLEN = indNM(CHANPT+2);
	IDPT = CHANPT+3;
	mderputs("(");
	{	int i; 
		for (i = 0; i < IDLEN; i++)
			mderputc(indCH(IDPT+i));
	}
	mderputs(")");
PRIDEX:	ReturnFrom(PRID)

/*PRINT ORDINARY TEXT*/

PRID1: TEMPSW = FALSE;
	if ( IDLEN > TEXMAX ) {
		TEMPSW = TRUE;
		TEMPT = IDPT+IDLEN-HTMAX;
		IDLEN = HTMAX;
	}
	{	int i; 
		for (i = 0; i < IDLEN; i++)
			mderputc(indCH(IDPT+i));
	}
	if ( TEMPSW == FALSE )
		goto PRIDEX;
	IDPT = TEMPT;
	mderputs("  ---  ");
	goto PRID1;

/* ENDSUB */




PRLID:/* SUBROUTINE (PARPT) */

	TEMAPT = PARPT;
PRL1:  IDLEN = indNM(TEMAPT+1);
	IDPT = TEMAPT+2;
	TEMAPT = IDPT+IDLEN;
	{ call(PRID,2); }
	if ( indNM(TEMAPT) == WITHMK )
		goto PRL1;
	if ( indNM(TEMAPT) != WTHSMK )
		ReturnFrom(PRLID)
	mderputs(" ");
	goto PRL1;

/* ENDSUB */




PRLINO:/* SUBROUTINE (PARNM) */

	mderputs("LINE ");
	{ PARNM = PARNM;	call(PRNUM,8); }
	ReturnFrom(PRLINO)

/* ENDSUB */




PRMISS:/* SUBROUTINE */

	if ( NESTLV == 0 )
		goto PMLAB;
	DIB.LFPT = CLLFPT;
PMDEL: mderputs("DELIMITER ");
PMOR:  { PARPT = DELPT;	call(PRLID,1); }
	CHLINK = indNM(DELPT);
	if ( CHLINK != ENDCHN ) {
		mderputs(" OR ");
		DELPT = DELPT+CHLINK;
		goto PMOR;
	}
	mderputs(" OF ");
	{ PARPT = SDB.MTCHPT;	call(PRNAME,4); }
	{ PARNM = SDB.EDB.MCHLIN;	call(PRNFND,1); }
	{ callx(DECALV,3,PMD1); }
	goto PMDEL;
PMD1:  SKIPLV = 0;
	if ( SDB.SKVAL >= 0 )
		goto PMLAB;
	SDB.SKVAL = -SDB.SKVAL-1;
PMLAB: if ( SDB.SKVAL == 0 )
		goto PMTHRU;
	mderputs("LABEL ");
	{ PARNM = SDB.SKVAL;	call(PRNUM,9); }
	mderputs(" REFERENCED");
	{ PARNM = SDB.SKLIN;	call(PRNFND,2); }
	SDB.SKVAL = 0;
PMTHRU:	{ call(PRCTXT,5); }
	ReturnFrom(PRMISS)

/* ENDSUB */




PRNAME:/* SUBROUTINE (PARPT) */

	IDPT = PARPT;
	{ PARPT = PARPT;	call(SETYPE,1); }
	{ call(PRTYPE,1); }
	mderputs(" ");
	{ PARPT = IDPT;	call(PRLID,2); }
	ReturnFrom(PRNAME)

/* ENDSUB */




PRNFND:/* SUBROUTINE (PARNM) */

	mderputs(" IN ");
	{ PARNM = PARNM;	call(PRLINO,2); }
	mderputs(" OF CURRENT TEXT NOT FOUND\n");
	ReturnFrom(PRNFND)

/* ENDSUB */




PRNUM:/* SUBROUTINE (PARNM) */

	MEVAL = PARNM;
	{ call(MDCONV,2); }
	{	int i; 
		for (i = 0; i < IDLEN; i++)
			mderputc(indCH(IDPT+i));
	}
	ReturnFrom(PRNUM)

/* ENDSUB */




PRTYPE:/* SUBROUTINE */

	switch ( TYPE ) {
	case 0: goto PRT0;
	case 1: goto PRT1;
	case 2: goto PRT2;
	case 3: goto PRT3;
	case 4: goto PRT4;
	default: badswitch();}
PRT0:  mderputs("STOP");
	goto PREXIT;

PRT1:  mderputs("MACRO");
	goto PREXIT;

PRT2:  mderputs("WARNING");
	goto PREXIT;

PRT3:  mderputs("INSERT");
	goto PREXIT;

PRT4:  mderputs("SKIP");
PREXIT:	ReturnFrom(PRTYPE)

/* ENDSUB */




PRVIZ:/* SUBROUTINE */

	mderputs(", VIZ ");
	mderputc('\'');
	{ call(PRID,3); }
	mderputc('\'');
	{ call(PRCTXT,6); }
	ReturnFrom(PRVIZ)

/* ENDSUB */




SETYPE:/* SUBROUTINE (PARPT) */

	TEMAPT = PARPT+1;
STP1:  TEMPT = indNM(TEMAPT)+TEMAPT+1;
	TEMAPT = TEMPT+1;
	if ( indNM(TEMPT) == WITHMK || indNM(TEMPT) == WTHSMK )
		goto STP1;
	if ( indNM(TEMPT) == SPCSMK )
		TEMAPT = TEMAPT+1;
	TYPE = indSW(TEMAPT);
	ReturnFrom(SETYPE)

/* ENDSUB */




/* SECTION ENVPR
   CODE TO PRINT OUT ENVIRONMENT
*/

PRENV:/* SUBROUTINE */

	mderprintf("\nVERSION %s\n\n", VERSION);
	MTYPE = 0;
ENV1:  mderputs("\n");
	if ( MTYPE == 5 )
		ReturnFrom(PRENV)
	TYPE = MTYPE;
	{ call(PRTYPE,2); }
	mderputs("S ARE\n\n");
	PRTAPT = PRSTPT = SDB.HASHPT;
TAB3:  PRTBPT = PRTAPT;
TAB1:  PRTBPT = indPT(PRTBPT);
	if ( PRTBPT == 0 )
		goto TAB2;
/*ELIMINATE BUILT-IN MACROS*/
	if ( STFFPT > PRTBPT || PRTBPT >= DIB.ENDPT )
		goto TAB1;
	{ PARPT = PRTBPT+1;	call(SETYPE,2); }
	if ( TYPE != MTYPE )
		goto TAB1;
	if ( TYPE != 0 )
		{ PARPT = PRTBPT;	callx(CKVALY,2,TAB1); }
	{ PARPT = PRTBPT+1;	call(PRLID,3); }
	mderputs("\n");
	goto TAB1;

TAB2:  PRTAPT = PRTAPT+1;
	if ( PRTAPT-PRSTPT != LHV )
		goto TAB3;
	MTYPE = MTYPE+1;
	goto ENV1;

/* ENDSUB */


/*END OF MI-LOGIC OF ML/I*/


MDOP:/* SUBROUTINE */
	if ( OPSW == 1 ) {
		MEVAL = OP1 * MEVAL;
	} else if ( MEVAL == 0 ) {
		goto ERLOVF;
	} else if ( (OP1 ^ MEVAL) >= 0 ) {
		MEVAL = OP1 / MEVAL;
	} else {
		cell n1 = OP1 < 0 ? -OP1 : OP1;
		cell n2 = MEVAL < 0 ? -MEVAL : MEVAL;
		MEVAL = -(cell)(((ucell)(n1+n2-1))/(ucell)n2);
	}
	ReturnFrom(MDOP)
/* ENDSUB */

MDCONV:/* SUBROUTINE */
{	int NEG = FALSE;
	IDPT = MdConvPT;
	if ( 0 > MEVAL ) {
		MEVAL = -MEVAL;
		NEG = TRUE;
	}
MdConvLoop:
	IDPT = IDPT - 1;
	indCHl(IDPT) = digitchar(MEVAL % 10);
	MEVAL = MEVAL / 10;
	if ( MEVAL > 0 )
		goto MdConvLoop;
	if ( NEG == TRUE ) {
		IDPT = IDPT - 1;
		indCHl(IDPT) = '-';
	}
	IDLEN = MdConvPT - IDPT;
	ReturnFrom(MDCONV)
}
/* ENDSUB */


MDABRT:
	mderputs("\nPROCESS ABORTED DUE TO ABOVE ERROR\n");
	return 0;
MDHALT:
	svecPT[-12] = 0;
	if ( svecPT[-18] & 1) { call(PRENV,1); }
	mdfinish(INVOCT);
	return svecPT[-5] == 0;
	

MDGOBC:
{ 	cell ch, *pt = SDB.INFFPT;
	switch ( *IDPT ) {
	case 'N':
		while ( pt < ERIAPT ) {
			ch = *pt;
			if ( !( ch == ' ' || ch == '+' || ch == '-') )
				break;
			pt++;
		}
		if ( pt >= ERIAPT )
			/* entire string consists of '+', '-' or ' ' */
			goto GOFAIL;
		while ( pt < ERIAPT ) {
			ch = *pt++;
			if ( !isdigit(ch) )
				goto GOFAIL;
		}
		break;
	case 'L':
		while ( pt < ERIAPT ) {
			ch = *pt++;
			if ( !isletter(ch) )
				goto GOFAIL;
		}
		break;
	case 'I':
		while ( pt < ERIAPT ) {
			ch = *pt++;
			if ( !(isletter(ch) || isdigit(ch) || isidentx(ch) ) )
				goto GOFAIL;
		}
		break;
	default:
		goto ERLIA;
	}
	if ( SDB.INFFPT >= ERIAPT )
		goto GOFAIL;
	goto GOSUC;
}

#if SwitchedReturn



ReturnFrom_STKHSH:
	if ( Ret_STKHSH == 1 ) goto _STKHSH_1;
	goto _STKHSH_2;



ReturnFrom_SMSKSW:
	if ( Ret_SMSKSW == 1 ) goto _SMSKSW_1;
	if ( Ret_SMSKSW == 2 ) goto _SMSKSW_2;
	goto _SMSKSW_3;



ReturnFrom_SBSTPL:
	if ( Ret_SBSTPL == 1 ) goto _SBSTPL_1;
	if ( Ret_SBSTPL == 2 ) goto _SBSTPL_2;
	goto _SBSTPL_3;



ReturnFrom_GTATOM:
	switch (Ret_GTATOM) {
	  case 1: goto _GTATOM_1;
	  case 2: goto _GTATOM_2;
	  case 3: goto _GTATOM_3;
	  case 4: goto _GTATOM_4;
	  default: goto _GTATOM_5;
	}



ReturnFrom_CMPARE:
	switch (Ret_CMPARE) {
	  case 1: goto _CMPARE_1;
	  case 2: goto _CMPARE_2;
	  case 3: goto _CMPARE_3;
	  case 4: goto _CMPARE_4;
	  case 5: goto _CMPARE_5;
	  case 6: goto _CMPARE_6;
	  default: goto _CMPARE_7;
	}

ExitFrom_CMPARE:
	switch (Ret_CMPARE) {
	  case 1: goto BSC1;
	  case 2: goto BSH1;
	  case 3: goto LDCNT;
	  case 4: goto LKCONT;
	  case 5: goto TDCNT;
	  case 6: goto TEBEX;
	  default: goto EVDIFF;
	}



ReturnFrom_TEBEST:
	if ( Ret_TEBEST == 1 ) goto _TEBEST_1;
	goto _TEBEST_2;



ReturnFrom_ERMTST:
	if ( Ret_ERMTST == 1 ) goto _ERMTST_1;
	if ( Ret_ERMTST == 2 ) goto _ERMTST_2;
	goto _ERMTST_3;



ReturnFrom_ENCALL:
	if ( Ret_ENCALL == 1 ) goto _ENCALL_1;
	goto _ENCALL_2;



ReturnFrom_RESSP:
	if ( Ret_RESSP == 1 ) goto _RESSP_1;
	if ( Ret_RESSP == 2 ) goto _RESSP_2;
	goto _RESSP_3;

ExitFrom_RESSP:
	if ( Ret_RESSP == 1 ) goto SKD1;
	if ( Ret_RESSP == 2 ) goto WRN1;
	goto BSLOOP;



ReturnFrom_DECALV:
	if ( Ret_DECALV == 1 ) goto _DECALV_1;
	if ( Ret_DECALV == 2 ) goto _DECALV_2;
	goto _DECALV_3;

ExitFrom_DECALV:
	if ( Ret_DECALV == 1 ) goto ENSKIP;
	if ( Ret_DECALV == 2 ) goto MN3;
	goto PMD1;



ReturnFrom_GSATOM:
	switch (Ret_GSATOM) {
	  case 1: goto _GSATOM_1;
	  case 2: goto _GSATOM_2;
	  case 3: goto _GSATOM_3;
	  case 4: goto _GSATOM_4;
	  default: goto _GSATOM_5;
	}

ExitFrom_GSATOM:
	switch (Ret_GSATOM) {
	  case 1: goto WRNERR;
	  case 2: goto ERLIA;
	  case 3: goto CKRET;
	  case 4: goto GMEXIT;
	  default: goto PRGEX;
	}



ReturnFrom_ERSNW:
	goto _ERSNW_1;



ReturnFrom_PRSCAN:
	if ( Ret_PRSCAN == 1 ) goto _PRSCAN_1;
	goto _PRSCAN_2;



ReturnFrom_STKARG:
	switch (Ret_STKARG) {
	  case 1: goto _STKARG_1;
	  case 2: goto _STKARG_2;
	  case 3: goto _STKARG_3;
	  case 4: goto _STKARG_4;
	  case 5: goto _STKARG_5;
	  case 6: goto _STKARG_6;
	  case 7: goto _STKARG_7;
	  case 8: goto _STKARG_8;
	  case 9: goto _STKARG_9;
	  case 10: goto _STKARG_10;
	  case 11: goto _STKARG_11;
	  case 12: goto _STKARG_12;
	  case 13: goto _STKARG_13;
	  case 14: goto _STKARG_14;
	  case 15: goto _STKARG_15;
	  case 16: goto _STKARG_16;
	  case 17: goto _STKARG_17;
	  case 18: goto _STKARG_18;
	  case 19: goto _STKARG_19;
	  case 20: goto _STKARG_20;
	  case 21: goto _STKARG_21;
	  case 22: goto _STKARG_22;
	  default: goto _STKARG_23;
	}



ReturnFrom_GARGCH:
	switch (Ret_GARGCH) {
	  case 1: goto _GARGCH_1;
	  case 2: goto _GARGCH_2;
	  case 3: goto _GARGCH_3;
	  case 4: goto _GARGCH_4;
	  case 5: goto _GARGCH_5;
	  default: goto _GARGCH_6;
	}

ExitFrom_GARGCH:
	switch (Ret_GARGCH) {
	  case 1: goto ERLIA;
	  case 2: goto ERLIA;
	  case 3: goto GSERR;
	  case 4: goto TBSW1;
	  case 5: goto ERLIA;
	  default: goto EVTR2;
	}



ReturnFrom_GETEXP:
	switch (Ret_GETEXP) {
	  case 1: goto _GETEXP_1;
	  case 2: goto _GETEXP_2;
	  case 3: goto _GETEXP_3;
	  case 4: goto _GETEXP_4;
	  case 5: goto _GETEXP_5;
	  case 6: goto _GETEXP_6;
	  case 7: goto _GETEXP_7;
	  case 8: goto _GETEXP_8;
	  case 9: goto _GETEXP_9;
	  case 10: goto _GETEXP_10;
	  case 11: goto _GETEXP_11;
	  default: goto _GETEXP_12;
	}



ReturnFrom_MDCONV:
	if ( Ret_MDCONV == 1 ) goto _MDCONV_1;
	goto _MDCONV_2;



ReturnFrom_UNOPDB:
	switch (Ret_UNOPDB) {
	  case 1: goto _UNOPDB_1;
	  case 2: goto _UNOPDB_2;
	  case 3: goto _UNOPDB_3;
	  case 4: goto _UNOPDB_4;
	  case 5: goto _UNOPDB_5;
	  case 6: goto _UNOPDB_6;
	  case 7: goto _UNOPDB_7;
	  case 8: goto _UNOPDB_8;
	  case 9: goto _UNOPDB_9;
	  default: goto _UNOPDB_10;
	}



ReturnFrom_UNSDB:
	switch (Ret_UNSDB) {
	  case 1: goto _UNSDB_1;
	  case 2: goto _UNSDB_2;
	  case 3: goto _UNSDB_3;
	  case 4: goto _UNSDB_4;
	  case 5: goto _UNSDB_5;
	  case 6: goto _UNSDB_6;
	  case 7: goto _UNSDB_7;
	  case 8: goto _UNSDB_8;
	  case 9: goto _UNSDB_9;
	  default: goto _UNSDB_10;
	}



ReturnFrom_ER1TST:
	if ( Ret_ER1TST == 1 ) goto _ER1TST_1;
	goto _ER1TST_2;



ReturnFrom_PRARG:
	if ( Ret_PRARG == 1 ) goto _PRARG_1;
	goto _PRARG_2;



ReturnFrom_SKLAB:
	if ( Ret_SKLAB == 1 ) goto _SKLAB_1;
	goto _SKLAB_2;

ExitFrom_SKLAB:
	if ( Ret_SKLAB == 1 ) goto INLMLT;
	goto LABFND;



ReturnFrom_SETPTS:
	if ( Ret_SETPTS == 1 ) goto _SETPTS_1;
	if ( Ret_SETPTS == 2 ) goto _SETPTS_2;
	if ( Ret_SETPTS == 3 ) goto _SETPTS_3;
	goto _SETPTS_4;



ReturnFrom_PRNAME:
	if ( Ret_PRNAME == 1 ) goto _PRNAME_1;
	if ( Ret_PRNAME == 2 ) goto _PRNAME_2;
	if ( Ret_PRNAME == 3 ) goto _PRNAME_3;
	goto _PRNAME_4;



ReturnFrom_CHATOM:
	if ( Ret_CHATOM == 1 ) goto _CHATOM_1;
	goto _CHATOM_2;



ReturnFrom_CHEKID:
	if ( Ret_CHEKID == 1 ) goto _CHEKID_1;
	if ( Ret_CHEKID == 2 ) goto _CHEKID_2;
	goto _CHEKID_3;



ReturnFrom_CKVALY:
	if ( Ret_CKVALY == 1 ) goto _CKVALY_1;
	goto _CKVALY_2;

ExitFrom_CKVALY:
	if ( Ret_CKVALY == 1 ) goto TEBEX;
	goto TAB1;



ReturnFrom_CORECT:
	if ( Ret_CORECT == 1 ) goto _CORECT_1;
	if ( Ret_CORECT == 2 ) goto _CORECT_2;
	if ( Ret_CORECT == 3 ) goto _CORECT_3;
	goto _CORECT_4;



ReturnFrom_GMEADD:
	if ( Ret_GMEADD == 1 ) goto _GMEADD_1;
	goto _GMEADD_2;



ReturnFrom_MDOP:
	goto _MDOP_1;



ReturnFrom_LUDEL:
	if ( Ret_LUDEL == 1 ) goto _LUDEL_1;
	if ( Ret_LUDEL == 2 ) goto _LUDEL_2;
	goto _LUDEL_3;

ExitFrom_LUDEL:
	if ( Ret_LUDEL == 1 ) goto ERLIA;
	if ( Ret_LUDEL == 2 ) goto MCEXIT;
	goto KEYRET;



ReturnFrom_LULAYK:
	if ( Ret_LULAYK == 1 ) goto _LULAYK_1;
	goto _LULAYK_2;

ExitFrom_LULAYK:
	if ( Ret_LULAYK == 1 ) goto GSR1;
	goto PRID2;



ReturnFrom_MKROOM:
	if ( Ret_MKROOM == 1 ) goto _MKROOM_1;
	goto _MKROOM_2;



ReturnFrom_SUBCHK:
	if ( Ret_SUBCHK == 1 ) goto _SUBCHK_1;
	goto _SUBCHK_2;



ReturnFrom_TESDEL:
	if ( Ret_TESDEL == 1 ) goto _TESDEL_1;
	if ( Ret_TESDEL == 2 ) goto _TESDEL_2;
	goto _TESDEL_3;



ReturnFrom_TEWITH:
	if ( Ret_TEWITH == 1 ) goto _TEWITH_1;
	if ( Ret_TEWITH == 2 ) goto _TEWITH_2;
	if ( Ret_TEWITH == 3 ) goto _TEWITH_3;
	goto _TEWITH_4;

ExitFrom_TEWITH:
	if ( Ret_TEWITH == 1 ) goto TBWITH;
	if ( Ret_TEWITH == 2 ) goto EVOR1;
	if ( Ret_TEWITH == 3 ) goto EVDIFF;
	goto EVOR4;



ReturnFrom_GETDEL:
	if ( Ret_GETDEL == 1 ) goto _GETDEL_1;
	if ( Ret_GETDEL == 2 ) goto _GETDEL_2;
	if ( Ret_GETDEL == 3 ) goto _GETDEL_3;
	goto _GETDEL_4;



ReturnFrom_JOINCH:
	if ( Ret_JOINCH == 1 ) goto _JOINCH_1;
	goto _JOINCH_2;



ReturnFrom_TESPAC:
	if ( Ret_TESPAC == 1 ) goto _TESPAC_1;
	goto _TESPAC_2;



ReturnFrom_ERTEST:
	if ( Ret_ERTEST == 1 ) goto _ERTEST_1;
	goto _ERTEST_2;



ReturnFrom_GSRATM:
	if ( Ret_GSRATM == 1 ) goto _GSRATM_1;
	if ( Ret_GSRATM == 2 ) goto _GSRATM_2;
	if ( Ret_GSRATM == 3 ) goto _GSRATM_3;
	goto _GSRATM_4;

ExitFrom_GSRATM:
	if ( Ret_GSRATM == 1 ) goto EVEXIT;
	if ( Ret_GSRATM == 2 ) goto GTEXIT;
	if ( Ret_GSRATM == 3 ) goto ERLIA;
	goto NDGO;



ReturnFrom_KEYSRC:
	if ( Ret_KEYSRC == 1 ) goto _KEYSRC_1;
	if ( Ret_KEYSRC == 2 ) goto _KEYSRC_2;
	goto _KEYSRC_3;

ExitFrom_KEYSRC:
	if ( Ret_KEYSRC == 1 ) goto GDKEY;
	if ( Ret_KEYSRC == 2 ) goto GDWITH;
	goto NDKEY;



ReturnFrom_SNODCH:
	if ( Ret_SNODCH == 1 ) goto _SNODCH_1;
	if ( Ret_SNODCH == 2 ) goto _SNODCH_2;
	goto _SNODCH_3;



ReturnFrom_PLNODE:
	if ( Ret_PLNODE == 1 ) goto _PLNODE_1;
	goto _PLNODE_2;

ExitFrom_PLNODE:
	if ( Ret_PLNODE == 1 ) goto GNOD1;
	goto NUNODE;



ReturnFrom_PRERR:
	switch (Ret_PRERR) {
	  case 1: goto _PRERR_1;
	  case 2: goto _PRERR_2;
	  case 3: goto _PRERR_3;
	  case 4: goto _PRERR_4;
	  case 5: goto _PRERR_5;
	  case 6: goto _PRERR_6;
	  case 7: goto _PRERR_7;
	  case 8: goto _PRERR_8;
	  default: goto _PRERR_9;
	}



ReturnFrom_PRNUM:
	switch (Ret_PRNUM) {
	  case 1: goto _PRNUM_1;
	  case 2: goto _PRNUM_2;
	  case 3: goto _PRNUM_3;
	  case 4: goto _PRNUM_4;
	  case 5: goto _PRNUM_5;
	  case 6: goto _PRNUM_6;
	  case 7: goto _PRNUM_7;
	  case 8: goto _PRNUM_8;
	  default: goto _PRNUM_9;
	}



ReturnFrom_PRCTXT:
	switch (Ret_PRCTXT) {
	  case 1: goto _PRCTXT_1;
	  case 2: goto _PRCTXT_2;
	  case 3: goto _PRCTXT_3;
	  case 4: goto _PRCTXT_4;
	  case 5: goto _PRCTXT_5;
	  default: goto _PRCTXT_6;
	}



ReturnFrom_ERSIC:
	badswitch();



ReturnFrom_PRVIZ:
	if ( Ret_PRVIZ == 1 ) goto _PRVIZ_1;
	goto _PRVIZ_2;



ReturnFrom_PRMISS:
	if ( Ret_PRMISS == 1 ) goto _PRMISS_1;
	goto _PRMISS_2;



ReturnFrom_PRLINO:
	if ( Ret_PRLINO == 1 ) goto _PRLINO_1;
	goto _PRLINO_2;



ReturnFrom_PRID:
	if ( Ret_PRID == 1 ) goto _PRID_1;
	if ( Ret_PRID == 2 ) goto _PRID_2;
	goto _PRID_3;



ReturnFrom_PRLID:
	if ( Ret_PRLID == 1 ) goto _PRLID_1;
	if ( Ret_PRLID == 2 ) goto _PRLID_2;
	goto _PRLID_3;



ReturnFrom_PRNFND:
	if ( Ret_PRNFND == 1 ) goto _PRNFND_1;
	goto _PRNFND_2;



ReturnFrom_SETYPE:
	if ( Ret_SETYPE == 1 ) goto _SETYPE_1;
	goto _SETYPE_2;



ReturnFrom_PRTYPE:
	if ( Ret_PRTYPE == 1 ) goto _PRTYPE_1;
	goto _PRTYPE_2;



ReturnFrom_PRENV:
	goto _PRENV_1;



#endif

/* end of milogic() */
}

const char VERSION[] = "AIE";

