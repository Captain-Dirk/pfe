/*****************************************************************************/
/*  This is a preliminary version. It's provided for evaluation and comment  */
/*  only. It's updated weekly!						     */
/*****************************************************************************/
/*									     */
/*  This file belongs to the portable Forth-Environment written in C.	     */
/*  It is copyright Dirk Uwe Zoller 1993.				     */
/*									     */
/*  You are welcome to use and modify it and to copy and share it with	     */
/*  others on disks, via e-mail, ftp or bulletin board systems		     */
/*  PROVIDED THAT:							     */
/*									     */
/*	- you leave THIS MESSAGE INTACT on every file			     */
/*	- you copy and share the PACKAGE AS A WHOLE only, not in parts	     */
/*	- you CHARGE NO FEE for copying it				     */
/*	- if you choose to give away a changed version:			     */
/*	  clearly STATE, WHAT THESE CHANGES ARE and which original version   */
/*	  you started from						     */
/*									     */
/*  I want this system to be a working, really usable piece of software.     */
/*  If you find any bugs in it, please let me know. I'll try to fix them.    */
/*  Also tell me if you would like to have more features implemented. Of     */
/*  cause: I can't promise to implement everything.			     */
/*  Please send your comments via internet to				     */
/*									     */
/*		duz@roxi.rz.fht-mannheim.de				     */
/*									     */
/*  This file is version 0.7.6 of 09-Aug-93.				     */
/*  Check for the latest version of this package via anonymous ftp at	     */
/*									     */
/*		roxi.rz.fht-mannheim.de					     */
/*		/pub/unix/languages/ef-VERSION.tar.z			     */
/*									     */
/*  Thank You.								     */
/*									     */
/*****************************************************************************/
/*
 * efpreload.h ---	types, codes and macros for initial symbol table load
 * (duz 09Jul93)
 */

#ifndef __SYSDEP_H
#include "sysdep.h"
#endif

struct comp_exec_pair		/* immediate definitions with separate */
{				/* compilation and execution semantics */
	pcode exec;		/* what to do when executing */
	pcode comp;		/* what to do when compiling */
};

struct word			/* describe a word for registration */
{				/* in the dictionary */
	char *name;		/* name of word */
	void *ptr;		/* code it executes or something */
};

struct words			/* describes the set of words */
{				/* a module registers to the dictionary */
	int n;
	struct word *w;
	char *name;
};

#define COMPILES(C,E)\
	struct comp_exec_pair C##_pair = { E##_, C##_ }
#define LISTWORDS(SET)\
	struct word SET##_word []
#define COUNTWORDS(SET,NAME)\
	struct words SET##_words = { DIM (SET##_word), SET##_word, NAME }

enum				/* codes encoding the kind of definition */
{				/* i.e. which runtime to fill into the cfa: */
	CO_def = 0100,		/*  code definition */
	CI_def,			/*  immediate code definition */
	CS_def,			/*  immediate with execution semantics */
	SV_def,			/*  system variable */
	SC_def,			/*  system constant */
	OC_def,			/*  ordinary constant */
	VO_def			/*  vocabulary */
};

/* macros to build the entries in the wordlists: */
#define	CO(NM,PCODE)		{ "\100"NM, PCODE##_ }
#define	CI(NM,PCODE)		{ "\101"NM, PCODE##_ }
#define CS(NM,PAIR)		{ "\102"NM, &PAIR##_pair }
#define	SV(NM,VAR)		{ "\103"NM, &(VAR) }
#define	SC(NM,VAR)		{ "\104"NM, &(VAR) }
#define	OC(NM,VAL)		{ "\105"NM, (void *)(VAL) }
#define	VO(NM,RUNTM)		{ "\106"NM, RUNTM }
