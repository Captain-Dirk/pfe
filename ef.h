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
/*****************************************************************************
 *
 * EF ---	A FORTH-system based on ANSI-C
 *
 * ef.h		declarations, prototypes
 *
 * (DUZ 08Feb93)
 *
 ****************************************************************************/

#ifndef __EF_H
#define __EF_H

#ifndef FILE
#include <stdio.h>
#endif

#ifndef __EFCONST_H
#include "efconst.h"
#endif

#ifndef __EFTYPES_H
#include "eftypes.h"
#endif

#ifndef __EFMACROS_H
#include "efmacros.h"
#endif

#ifndef __EFPRELOAD_H
#include "efpreload.h"
#endif


/* variables declared globally */

extern struct memory
	membot,			/* start of each area */
	memtop;			/* end of each area */

extern struct memsiz
	memsiz;			/* size of each area in cells */

extern Cell *	sp;		/* the stack pointer */
extern double *	fp;		/* the floating point stack pointer */
extern Cell *	lp;		/* pointer to local variables */
extern CFA **	rp;		/* the return stack pointer */
extern CFA *	ip;		/* the instruction pointer */
extern CFA	w;		/* used inside the inner interpreter */
				/* points to data area of any EXECUTEd word */

extern struct sysvar sys;	/* all other FORTH variables */

extern struct options
{
	int	verbose:1,
		quiet:1,
		noterm:1,
		lower:1,
		debug:1;
	uCell	total_size;
	uCell	stack_size;
	uCell	flt_stack_size;
	uCell	ret_stack_size;
	uCell	max_files;
	uCell	order_len;
	uCell	ld_threads;
	char *	editor;
	char *	blkfile;
	char *	incfile;
}
option;

#endif
