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
 * eftypes.h ---	data types and structures for ef
 * (duz 09Jul93)
 */

#ifndef __EFTYPES_H
#define __EFTYPES_H

#ifndef __SYSDEP_H
#include "sysdep.h"
#endif

#ifndef	_SETJMP_H
#include <setjmp.h>
#endif

#ifndef FILE
#include <stdio.h>
#endif

/* some additional simple types ============================================ */

typedef int		Cell;	/* a single precision number (32 bit) */
typedef unsigned int	uCell;	/* an unsigned single number (32 bit) */
typedef struct			/* an unsigned double number (64 bit) */
 { uCell hi, lo; }	udCell;	/* storing high-part at low address */
typedef struct
 { Cell hi; uCell lo; }	dCell;	/* a signed double precision number (64 bit) */

typedef Cell		Flag;	/* a flag on stack */
typedef unsigned short	Word;	/* a 16-bit unsigned number */
typedef unsigned char	Byte;	/* an 8-bit unsigned number */

typedef struct { Cell	quot, rem; } fdiv_t;
typedef struct { uCell	quot, rem; } udiv_t;

typedef struct			/* "map" of a Cell */
{
#if BIG_ENDIAN
	Word	hi, lo;
#else
	Word	lo, hi;
#endif
}	Cmap;

/* data structures ======================================================== */

#define code(X)	void X##_(void) /* a primitive is such a C-function */
#define Code(X)	static code (X)	/* a primitive not needed globally */

typedef void (*pcode) (void);	/* pointer to executable code */
typedef pcode *CFA;		/* as compiled into :-definitions */

typedef struct Head	Head;	/* pointer set comprising a definition */
typedef struct Wordl	Wordl;	/* body of a word list */
typedef struct File	File;	/* neccessary information about open files */
typedef struct Input	Input;	/* an input source specification */
typedef struct Except	Except;	/* an exception frame */

struct Head			/* set of pointers comprising a header */
{				/* when preceeded by a name */
	char *	link;		/* link back to previous word in vocabulary */
	pcode	exec;		/* execution semantics or pointer for DOES> */
	pcode	comp;		/* compilation/interpretation semantics */
};

struct Wordl			/* body of a word list */
{				/* a word list identifier is a (Wordl *) */
	char *	thread [THREADS];
	Wordl *	prev;		/* word lists are chained */
};

struct File			/* describes a file */
{
	FILE	*f;		/* associated ANSI-C file structure */
	char	mdstr [4];	/* mode string for fopen() */
	Cell	mode;		/* mode code for open_file() */
	uCell	size,		/* if block file: size of file in blocks */
		len,		/* if stream: length of input line */
		n,		/* block in buffer or source line */
		updated;	/* if block file: block updated? */
	char	name [128],	/* file name */
		buffer [1024];	/* buffer for block or input line */
};

struct Input			/* an input source specification */
{
	Cell	magic;
	Cell	srcid;
	File *	file;
	uCell	blk;
	char *	tib;
	uCell	ntib;
	uCell	in;
	Input *	prev;
};

struct Except
{
	Cell	magic;
	CFA *	ip;
	Cell *	sp;
	Input *	input;
	jmp_buf	jmp;
	Except *prev;
};

struct memory			/* contains memory-map, one of lo/hi */
{				/* each start/end of: */
	Byte	*pfa;		/*  dictionary */
	char	*pocket;	/*  POCKET for interactive S" */
	char	*tib;		/*  TIB */
	char	*history;	/*  command line history buffer */
	Cell	*stack;		/*  data stack */
	double	*fstack;	/*  floating point stack */
	CFA *	*rstack;	/*  return stack */
	File	*files;		/*  files */
};

struct memsiz			/* size of allocated memory areas */
{				/* in items of type stored there */
	uCell	pfa,	pocket,
		tib,	history,
		stack,	fstack,
		rstack,	files;
};

struct sysvar			/* all FORTH system variables */
{
	Cell *	s0;		/* base of stack pointer */
	double *f0;		/* base of floating point stack pointer */
	CFA **	r0;		/* base of return stack pointer */
	Cell	srcid;		/* SOURCE-ID */
	File *	file;		/* which file is active? */
	uCell	blk;		/* currently loaded block */
	char	*tib;		/* points to TIB or to EVALUATED string */
	uCell	ntib;		/* length of string in TIB */
	uCell	in;		/* input parsing position */
	Flag	lower_case;	/* do toupper() before dictionary search */
	Input *	saved_input;	/* links to chain of saved inputs */
	Except *catch;		/* links to chain of CATCHed words */
	uCell	span;		/* char count of last EXPECT */
	uCell	scr;		/* latest LISTed block number */
	Cell	out;		/* current output column on screen */
	Cell	state;		/* interpreting (0) or compiling (-1) */
	Cell	*locals;	/* number of locals in current def. */
	char	(*local) [32];	/* names of locals in current def. */
	Cell *	csp;		/* compiler security, saves sp here */
	uCell	base;		/* of number i/o conversion */
	Cell	dpl;		/* position of input decimal point */
	char *	hld;		/* auxiliary pointer for number output */
	Cell	fprec;		/* floating point output precision */
	Byte *	dp;		/* actual top of the dictionary */
	Byte *	fence;		/* can't forget below that PFA */
	Wordl *	voclk;		/* link to chained word lists */
	Wordl *	context [ORDER_LEN]; /* dictionary search order */
	Wordl *	only;		/* ONLY is always searched */
	Wordl *	current;	/* points to vocabulary in extension */
	Wordl *	forth;		/* points to body of FORTH vocabulary */

	Flag	debug;

	uCell	more;		/* for a more-like effect */
	uCell	lines;
};

#endif
