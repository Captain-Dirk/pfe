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
 * efmacros.h ---	some handy definitions I'm tired to repeat everytime
 * (duz 09May93)
 */

#ifndef __EFMACROS_H
#define __EFMACROS_H

#ifndef __SYSDEP_H
#include "sysdep.h"
#endif

/* determines the dimension of any given vector */
#define DIM(X)		(sizeof (X) / sizeof *(X))
/* wipe any given variable */
#define ZERO(X)		(memset (&(X), 0, sizeof (X)))
/* copy to any given variable */
#define COPY(X,Y)	(memcpy (&(X), &(Y), sizeof (X)))
/* allocate N items of arbitrary type and assign the pointer to them to P */
#define NEW(P,N)	((P) = malloc (sizeof *(P) * (N)))

/* inc/decrement, push/pop of arbitrary types with arbitrary pointers */

#define INC(P,T)	((*(T **)&(P))++)
#define DEC(P,T)	(--(*(T **)&(P)))
#define ADD(P,N)	(*(char **)&(P) += (N))

#define POP(T,P,X)	((X) = *INC (P, T))
#define PUSH(T,X,P)	(*DEC (P, T) = (X))

/* useful shortcuts */

#define BITSOF(X)	(sizeof (X) * CHAR_BIT)
#define CELLBITS	BITSOF (Cell)
#define WORDBITS	BITSOF (Word)
#define HIGHBIT(X)	((X) >> (BITSOF (X) - 1))

#define RP		((Cell *)rp)
#define RPUSH(X)	PUSH (Cell, X, rp)
#define RPOP(X)		POP (Cell, rp, X)
#define	BRANCH		ADD (ip, *(Cell *)ip)
#define ALIGNED(P)	(((size_t)(P) & (sizeof (Cell) - 1)) == 0)

#define PAD		((char *)sys.dp + MIN_HOLD)
#define	DEPTH		(memtop.stk - sp)
#define	COMMA(X)	(*(Cell *)sys.dp = (Cell)(X), INC (sys.dp, Cell))
#define FCOMMA(F)	(*(double *)sys.dp = (F), INC (sys.dp, double))

#define	PROVIDE_CFA(X)	code (X); pcode X##_cfa = X##_
#define COMPILE(X)	COMMA (&X##_cfa)

#define	FLAG(X)		((X) ? TRUE : FALSE)
#define SRC		((File *)sys.srcid)

/* Given a Cell or dCell these macros access the 16 bit components: */

#define	W0(X)		(((Cmap *)&(X))->hi)
#define	W1(X)		(((Cmap *)&(X))->lo)

#define	D0(X)		W0((X).hi)
#define	D1(X)		W1((X).hi)
#define	D2(X)		W0((X).lo)
#define	D3(X)		W1((X).lo)

#define CELL(W0,W1)	((W0) << CELLBITS / 2 | (W1))

#endif /* __EFMACROS_H */
