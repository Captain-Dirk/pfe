/* This file is version 0.7.5 of 06-Aug-93 */
/*****************************************************************************/
/* This is a preliminary version. It's provided for evaluation and comment   */
/* only. It's updated weekly!						     */
/*****************************************************************************/
/*									     */
/*  This file belongs to portable Forth-Environment, written in C.	     */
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
/*  Check for the latest version of this package via anonymous ftp at	     */
/*									     */
/*		roxi.rz.fht-mannheim.de					     */
/*		/pub/unix/languages/ef-VERSION.tar.z			     */
/*									     */
/*  Thank You.								     */
/*									     */
/*****************************************************************************/
/*
 * dblsub.c ---	Subroutines for double number (64 Bit) arithmetics.
 *		This file depends on GNU-C version 2.3.3 or higher!!
 *
 * (duz 16Jul93)
 */

#include <limits.h>
#include "sysdep.h"

#include "efconst.h"
#include "dblsub.h"

typedef union
{
#if BIG_ENDIAN
	struct { Cell hi, lo; }	c;
#else
	struct { Cell lo, hi; }	c;
#endif
	long long		n;
	unsigned long long	u;
}
dcast;

void
madd (dCell *a, Cell b)		/* add b to a */
{
	dcast c;

	c.c.lo = a->lo;	c.c.hi = a->hi;
	c.n += b;
	a->lo = c.c.lo;	a->hi = c.c.hi;
}

void
dnegate (dCell *a)		/* negate *a */
{
	dcast b;
	b.c.hi = a->hi; b.c.lo = a->lo;
	b.n = -b.n;
	a->hi = b.c.hi;	a->lo = b.c.lo;
}

void
dasl (dCell *a, int n)		/* left shift of *a by n positions */
{
	dcast b;
	b.c.hi = a->hi; b.c.lo = a->lo;
	b.n <<= n;
	a->hi = b.c.hi;	a->lo = b.c.lo;
}

void
dasr (dCell *a, int n)		/* arithm. right shift of *a by n positions */
{
	dcast b;
	b.c.hi = a->hi; b.c.lo = a->lo;
	b.n >>= n;
	a->hi = b.c.hi;	a->lo = b.c.lo;
}

void
dadd (dCell *a, dCell *b)	/* add b to a */
{
	dcast c, d;

	c.c.hi = a->hi;	c.c.lo = a->lo;
	d.c.hi = b->hi;	d.c.lo = b->lo;
	c.n += d.n;
	a->hi = c.c.hi;	a->lo = c.c.lo;
}

void
dsub (dCell *a, dCell *b)	/* sub b from a */
{
	dcast c, d;

	c.c.hi = a->hi;	c.c.lo = a->lo;
	d.c.hi = b->hi;	d.c.lo = b->lo;
	c.n -= d.n;
	a->hi = c.c.hi;	a->lo = c.c.lo;
}

int
dless (dCell *a, dCell *b)	/* result: a < b */
{
	dcast c, d;

	c.c.hi = a->hi;	c.c.lo = a->lo;
	d.c.hi = b->hi;	d.c.lo = b->lo;
	return c.n < d.n;
}

int
duless (dCell *a, dCell *b)
{
	dcast c, d;

	c.c.hi = a->hi;	c.c.lo = a->lo;
	d.c.hi = b->hi;	d.c.lo = b->lo;
	return c.u < d.u;
}

void
udmul (dCell *a, dCell *b)	/* unsigned multiply, double precision */
{
	dcast c, d;

	c.c.lo = a->lo;	c.c.hi = a->hi;
	d.c.lo = b->lo;	d.c.hi = b->hi;
	c.u *= d.u;
	a->hi = c.c.hi;	a->lo = c.c.lo;
}

dCell
ummul (uCell a, uCell b)	/* unsigned multiply, mixed precision */
{
	dcast prod;
	dCell res;

	prod.u = (unsigned long long)a * b;
	res.hi = prod.c.hi;
	res.lo = prod.c.lo;
	return res;
}

dCell
mmul (Cell a, Cell b)		/* signed multiply, mixed precision */
{
	dcast prod;
	dCell res;

	prod.n = (long long)a * b;
	res.hi = prod.c.hi;
	res.lo = prod.c.lo;
	return res;
}

ddiv_t
uddiv (dCell num, dCell denom)	/* unsigned divide procedure, double prec */
{
	dcast c, d, q, r;
	ddiv_t res;

	c.c.hi = num.hi;
	c.c.lo = num.lo;
	d.c.hi = denom.hi;
	d.c.lo = denom.lo;
	q.n = c.u / d.u;
	r.n = c.u % d.u;
	res.quot.lo = q.c.lo;
	res.quot.hi = q.c.hi;
	res.rem.lo = r.c.lo;
	res.rem.hi = r.c.hi;
	return res;
}

udiv_t
umdiv (dCell num, uCell denom)	/* unsigned divide procedure, mixed prec */
{
	dcast d;
	udiv_t res;

	d.c.hi = num.hi;
	d.c.lo = num.lo;
	res.quot = d.u / denom;
	res.rem = d.u % denom;
	return res;
}

fdiv_t
fmdiv (dCell num, Cell denom)	/* floored divide procedure, mixed prec */
{
	dcast d;
	fdiv_t res;

	d.c.hi = num.hi;
	d.c.lo = num.lo;
	res.quot = d.n / denom;
	res.rem = d.n % denom;
	if (res.rem && (num.hi ^ denom) < 0)
		res.quot--,
		res.rem += denom;
	return res;
}

fdiv_t
smrem (dCell num, Cell denom)	/* floored divide procedure, mixed prec */
{
	dcast d;
	fdiv_t res;

	d.c.hi = num.hi;
	d.c.lo = num.lo;
	res.quot = d.n / denom;
	res.rem = d.n % denom;
	return res;
}
