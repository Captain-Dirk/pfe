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
