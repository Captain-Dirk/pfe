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
 * double.c ---		The Optional Double Number Word Set
 * (duz 16Jul93)
 */

#include "sysdep.h"

#include "ef.h"
#include "dblsub.h"
#include "support.h"


#define DP	((dCell *)sp)
#define UDP	((udCell *)sp)

void
two_constant_runtime (void)
{
	*--sp = ((Cell *)w) [1];
	*--sp = ((Cell *)w) [0];
}

Code (two_constant)
{
	header (two_constant_runtime, 0);
	COMMA (*sp++);
	COMMA (*sp++);
}

code (two_literal_execution)
{
	Cell h;
	POP (Cell, ip, h);
	POP (Cell, ip, *--sp);
	*--sp = h;
}

Code (two_literal)
{
	if (sys.state)
	{
		compile ();
		COMMA (DP->hi);
		COMMA (DP->lo);
		sp += 2;
	}
}
COMPILES (two_literal, two_literal_execution);

Code (two_variable)
{
	header (create_runtime, 0);
	COMMA (0);
	COMMA (0);
}

Code (d_plus)
{
	dadd (&DP [1], &DP [0]);
	sp += 2;
}

Code (d_minus)
{
	dsub (&DP [1], &DP [0]);
	sp += 2;
}

code (d_dot)
{
	*--sp = 0;
	d_dot_r_();
	space_();
}

code (d_dot_r)
{
	Cell w = *sp++;
	int sign;

	if (*sp < 0)
		sign = 1, dnegate (&DP [0]);
	else
		sign = 0;
	less_number_sign_();
	number_sign_s_();
	if (sign)
		hold ('-');
	number_sign_greater_();
	spaces (w - *sp);
	type_();
}

Code (d_zero_less)
{
	sp [1] = FLAG (sp [0] < 0);
	sp++;
}

Code (d_zero_equals)
{
	sp [1] = FLAG (sp [0] == 0 && sp [1] == 0);
	sp++;
}

Code (d_two_star)
{
	dasl ((dCell *)&sp [0], 1);
}

Code (d_two_slash)
{
	dasr ((dCell *)&sp [0], 1);
}

Code (d_less_than)
{
	sp [3] = FLAG (dless (&DP [1], &DP [0]));
	sp += 3;
}

Code (d_to_s)
{
	sp++;
}

Code (d_equals)
{
	sp [3] = FLAG (sp [2] == sp [0] && sp [3] == sp [1]);
	sp += 3;
}

Code (d_abs)
{
	if (*sp < 0)
		dnegate (&DP [0]);
}

Code (d_max)
{
	if (dless (&DP [1], &DP [0]))
		DP [1] = DP [0];
	sp += 2;
}

Code (d_min)
{
	if (dless (&DP [0], &DP [1]))
		DP [1] = DP [0];
	sp += 2;
}

Code (d_negate)
{
	dnegate (&DP [0]);
}

Code (m_star_slash)
{
	udCell lo, hi;
	Cell p, q;
	udiv_t r1, r2;
	int sign = 0;

	if ((q = *sp++) < 0)
		q = -q, sign ^= 1;
	if ((p = *sp++) < 0)
		p = -p, sign ^= 1;
	if (*sp < 0)
		dnegate (&DP [0]), sign ^= 1;
	hi = ummul (sp [0], p);
	lo = ummul (sp [1], p);
	madd ((dCell *)&hi, lo.hi);
	r1 = umdiv (hi, q);
	lo.hi = r1.rem;
	r2 = umdiv (lo, q);
	sp [0] = r1.quot;
	sp [1] = r2.quot;
	if (sign)
		dnegate (&DP [0]);
}

Code (m_plus)
{
	madd ((dCell *)&sp [1], sp [0]);
	sp++;
}

Code (two_rot)
{
	Cell h;

	h = sp [4];
	sp [4] = sp [2];
	sp [2] = sp [0];
	sp [0] = h;
	h = sp [5];
	sp [5] = sp [3];
	sp [3] = sp [1];
	sp [1] = h;
}

Code (d_u_less)
{
	sp [3] = FLAG (duless (&UDP [1], &UDP [0]));
	sp += 3;
}

LISTWORDS (double) =
{
	CO ("2CONSTANT",	two_constant),
	CS ("2LITERAL",		two_literal),
	CO ("2VARIABLE",	two_variable),
	CO ("D+",		d_plus),
	CO ("D-",		d_minus),
	CO ("D.",		d_dot),
	CO ("D.R",		d_dot_r),
	CO ("D0<",		d_zero_less),
	CO ("D0=",		d_zero_equals),
	CO ("D2*",		d_two_star),
	CO ("D2/",		d_two_slash),
	CO ("D<",		d_less_than),
	CO ("D=",		d_equals),
	CO ("D>S",		d_to_s),
	CO ("DABS",		d_abs),
	CO ("DMAX",		d_max),
	CO ("DMIN",		d_min),
	CO ("DNEGATE",		d_negate),
	CO ("M*/",		m_star_slash),
	CO ("M+",		m_plus),
	CO ("2ROT",		two_rot),
	CO ("DU<",		d_u_less)
};
COUNTWORDS (double, "Double number + extensions");
