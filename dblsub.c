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
 * dblsub.c ---	Subroutines for double number (64 Bit) arithmetics.
 * (duz 16Jul93)
 */

#include <limits.h>
#include "sysdep.h"

#include "efconst.h"
#include "efmacros.h"
#include "dblsub.h"


void
dasl (dCell *a, int n)		/* left shift of *a by n positions */
{
	while (--n >= 0)
	{
		a->hi <<= 1;
		a->hi += HIGHBIT (a->lo);
		a->lo <<= 1;
	}
}

void
dasr (dCell *a, int n)		/* arithm. right shift of *a by n positions */
{
	while (--n >= 0)
	{
		a->lo >>= 1;
		a->lo += a->hi << (CELLBITS - 1);
		a->hi >>= 1;
	}
}

void
madd (dCell *a, Cell b)		/* add b to a */
{
	uCell c = 0;		/* carry */

	D3 (*a) = c += D3 (*a) + W1 (b); c >>= WORDBITS;
	D2 (*a) = c += D2 (*a) + W0 (b); c >>= WORDBITS;
	D1 (*a) = c += D1 (*a);		 c >>= WORDBITS;
	D0 (*a) = c += D0 (*a);
}

void
dadd (dCell *a, dCell *b)	/* add b to a */
{
	uCell c;		/* carry */

	D3 (*a) = c  = D3 (*a) + D3 (*b); c >>= WORDBITS;
	D2 (*a) = c += D2 (*a) + D2 (*b); c >>= WORDBITS;
	D1 (*a) = c += D1 (*a) + D1 (*b); c >>= WORDBITS;
	D0 (*a) = c +  D0 (*a) + D0 (*b);
}

void
dsub (dCell *a, dCell *b)	/* subtract b from a */
{
	Cell c;

	D3 (*a) = c  = D3 (*a) - D3 (*b); c >>= WORDBITS;
	D2 (*a) = c += D2 (*a) - D2 (*b); c >>= WORDBITS;
	D1 (*a) = c += D1 (*a) - D1 (*b); c >>= WORDBITS;
	D0 (*a) = c +  D0 (*a) - D0 (*b);
}

void
dnegate (dCell *a)		/* negate a */
{
	Cell c;

	D3 (*a) = c = -D3 (*a); c >>= WORDBITS;
	D2 (*a) = c -= D2 (*a); c >>= WORDBITS;
	D1 (*a) = c -= D1 (*a); c >>= WORDBITS;
	D0 (*a) = c -  D0 (*a);
}

int
dless (dCell *a, dCell *b)	/* result: a < b */
{
	return	a->hi != b->hi
		? a->hi < b->hi
		: a->lo < b->lo;
}

int
duless (udCell *a, udCell *b)
{
	return	a->hi != b->hi
		? a->hi < b->hi
		: a->lo < b->lo;
}

udCell
ummul (uCell a, uCell b)	/* unsigned multiply, mixed precision */
{
	udCell res;
	uCell c;

	res.lo = W1 (a) * W1 (b);
	if (W0 (a))
	{
		uCell p = W0 (a) * W1 (b);
		if (W0 (b))
		{
			uCell q = W1 (a) * W0 (b);
			res.hi  = W0 (a) * W0 (b);
			D2 (res) = c = D2 (res) + W1 (p) + W1 (q);
			c >>= WORDBITS;
			D1 (res) = c += D1 (res) + W0 (p) + W0 (q);
			D0 (res) += c >> WORDBITS;
		}
		else
		{
			D2 (res) = c = D2 (res) + W1 (p);
			D1 (res) = W0 (p) + (c >> WORDBITS);
			D0 (res) = 0;
		}
	}
	else
		if (W0 (b))
		{
			uCell p = W1 (a) * W0 (b);
			D2 (res) = c = D2 (res) + W1 (p);
			D1 (res) = W0 (p) + (c >> WORDBITS);
			D0 (res) = 0;
		}
		else
			res.hi = 0;
	return res;
}

dCell
mmul (Cell a, Cell b)		/* signed multiply, mixed precision */
{
	dCell res;
	int s = 0;

	if (a < 0) a = -a, s ^= 1;
	if (b < 0) b = -b, s ^= 1;
	*(udCell *)&res = ummul (a, b);
	if (s) dnegate (&res);
	return res;
}

static void
shift_subtract (udCell *u, uCell v)
/* Divide unsigned 64 by 32 bits using shifts and subtracts.
   Return quotient in u->lo, remainder in u->hi. */
{
	int i = 32, c = 0;
	uCell q = 0, h = u->hi, l = u->lo;

	for (;;)
	{
		if (c || h >= v)
		{
			q++;
			h -= v;
		}
		if (--i < 0)
			break;
		c = HIGHBIT (h);
		h <<= 1;
		h += HIGHBIT (l);
		l <<= 1;
		q <<= 1;
	}
	u->hi = h;
	u->lo = q;
}

udiv_t
umdiv (udCell num, uCell denom)	/* unsigned divide procedure, mixed prec */
{
	udiv_t res;

	if (num.hi == 0)
	{
		res.quot = num.lo / denom;
		res.rem  = num.lo % denom;
	}
	else
	{
		shift_subtract (&num, denom);
		res.quot = num.lo;
		res.rem  = num.hi;
	}
	return res;
}

fdiv_t
smdiv (dCell num, Cell denom)	/* symmetric divide procedure, mixed prec */
{
	fdiv_t res;
	int sq = 0, sr = 0;

	if (num.hi < 0)
	{
		if (num.hi == -1 && (Cell)num.lo < 0)
			goto simple;
		dnegate (&num);
		sq ^= 1;
		sr ^= 1;
	}
	else
		if (num.hi == 0 && (Cell)num.lo > 0)
		{
		simple:	res.quot = (Cell)num.lo / denom;
			res.rem  = (Cell)num.lo % denom;
			return res;
		}
	if (denom < 0)
	{
		denom = -denom;
		sq ^= 1;
	}
	shift_subtract ((udCell *)&num, denom);
	res.quot = sq ? -num.lo : num.lo;
	res.rem  = sr ? -num.hi : num.hi;
	return res;
}

fdiv_t
fmdiv (dCell num, Cell denom)	/* floored divide procedure, mixed prec */
{
	fdiv_t res = smdiv (num, denom);
	if (res.rem && (num.hi ^ denom) < 0)
		res.quot--,
		res.rem += denom;
	return res;
}
