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
 * floating.c ---	The Optional Floating-Point Word Set
 * (duz 25Jul93)
 */

#include "sysdep.h"

#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <limits.h>

#include "ef.h"
#include "support.h"
#include "dblsub.h"


#define CELLBITS	(sizeof (Cell) * CHAR_BIT)
#define pow10(X)	pow (10.0, (X))

Code (to_float)
{
	char *p = (char *)sp [1];
	Cell n = sp [0];

	sp++;
	n = to_float (p, n, --fp);
	if (!n)	fp++;
	*sp = n;
}

Code (d_to_f)
{
	int sign;
	double res;

	if (sp [0] < 0)
		sign = 1, dnegate ((dCell *)&sp [0]);
	else
		sign = 0;
	res = ldexp ((uCell)sp [0], CELLBITS) + (uCell)sp [1];
	sp += 2;
	*--fp = sign ? -res : res;
}

Code (f_store)
{
	*(double *)*sp++ = *fp++;
}

Code (f_star)
{
	fp [1] *= fp [0]; fp++;
}

Code (f_plus)
{
	fp [1] += fp [0]; fp++;
}

Code (f_minus)
{
	fp [1] -= fp [0]; fp++;
}

Code (f_slash)
{
	fp [1] /= fp [0]; fp++;
}

Code (f_zero_less)
{
	*--sp = FLAG (*fp++ < 0);
}

Code (f_zero_equal)
{
	*--sp = FLAG (*fp++ == 0);
}

Code (f_less_than)
{
	*--sp = FLAG (fp [1] < fp [0]); fp += 2;
}

Code (f_to_d)
{
	double a, hi, lo;
	int sign;

	if ((a = *fp++) < 0)
		sign = 1, a = -a;
	else
		sign = 0;
	lo = modf (ldexp (a, -CELLBITS), &hi);
	sp -= 2;
	sp [0] = (uCell)hi;
	sp [1] = (uCell)ldexp (lo, CELLBITS);
	if (sign)
		dnegate ((dCell *)&sp [0]);
}

Code (f_fetch)
{
	*--fp = *(double *)*sp++;
}

void
f_constant_runtime (void)
{
	*--fp = *(double *)w;
}

Code (f_constant)
{
	header (f_constant_runtime, 0);
	FCOMMA (*fp++);
}

Code (f_depth)
{
	*--sp = sys.f0 - fp;
}

Code (f_drop)
{
	fp++;
}

Code (f_dup)
{
	fp--;
	fp [0] = fp [1];
}

code (f_literal_execution)
{
	POP (double, ip, *--fp);
}

Code (f_literal)
{
	if (sys.state)
	{
		compile ();
		FCOMMA (*fp++);
	}
}
COMPILES (f_literal, f_literal_execution);

Code (float_plus)
{
	*sp += sizeof (double);
}

Code (floats)
{
	*sp *= sizeof (double);
}

Code (floor)
{
	*fp = floor (*fp);
}

Code (f_max)
{
	if (fp [0] > fp [1])
		fp [1] = fp [0];
	fp++;
}

Code (f_min)
{
	if (fp [0] < fp [1])
		fp [1] = fp [0];
	fp++;
}

Code (f_negate)
{
	*fp = -*fp;
}

Code (f_over)
{
	fp--;
	fp [0] = fp [2];
}

Code (f_rot)
{
	double h = fp [2];
	fp [2] = fp [1];
	fp [1] = fp [0];
	fp [0] = h;
}

Code (f_round)
{
	*fp = floor (*fp + 0.5);
}

Code (f_swap)
{
	double h = fp [1];
	fp [1] = fp [0];
	fp [0] = h;
}

Code (f_variable)
{
	header (create_runtime, 0);
	FCOMMA (0.);
}

Code (represent)
{
	char buf [80], *p;
	int u, log, sign;
	double f;

	f = *fp++;
	p = (char *)sp [1];
	u = sp [0];
	sp--;

	if (f < 0)
		sign = TRUE, f = -f;
	else
		sign = FALSE;
	log = ceil (log10 (f));
	f *= pow10 (u - log);
	sprintf (buf, "%*f", u, f);
	memcpy (p, buf, u);
	sp [2] = log;
	sp [1] = sign;
	sp [0] = TRUE;
}


/*****************************************************************************/
/* Floating point extension words:					     */
/*****************************************************************************/

Code (f_star_star)
{
	fp [1] = pow (fp [1], fp [0]);
	fp++;
}

Code (f_abs)
{
	if (*fp < 0)
		*fp = -*fp;
}

Code (f_dot)
{
	outf ("%.*f ", sys.fprec, *fp++);
}

Code (f_e_dot)
{
	double f = fabs (*fp);
	double h = 0.5 * pow10 (-sys.fprec);
	int n;

	if (f < 1)
	{
		h = 1 - h;
		for (n = 3; f * pow10 (n) < h; n += 3);
	}
	else
	{
		h = 1000 - h;
		for (n = 0; h <= f * pow10 (n); n -= 3);
	}
	outf ("%+*.*fE%+03d ", sys.fprec + 5, sys.fprec,
	      *fp++ * pow10 (n), -n);
}

Code (f_s_dot)
{
	outf ("%.*E ", sys.fprec, *fp++);
}

Code (f_proximate)
{
	double a, b, c;

	a = fp [2];
	b = fp [1];
	c = fp [0];
	fp += 3;
	sp--;
	if (c > 0)
		*sp = FLAG (fabs (a - b) < c);	else
	if (c < 0)
		*sp = FLAG (fabs (a - b) < -c * (fabs (a) + fabs (b)));
	else 
		*sp = FLAG (memcmp (&a, &b, sizeof (double)) == 0);
}

Code (set_precision)
{
	sys.fprec = *sp++;
}

Code (s_f_store)
{
	*(float *)*sp++ = *fp++;
}

Code (s_f_fetch)
{
	*--fp = *(float *)*sp++;
}

Code (s_float_plus)
{
	*sp += sizeof (float);
}

Code (s_floats)
{
	*sp *= sizeof (float);
}

/* simple mappings to the ANSI-C library: */

Code (f_acos)	{ *fp = acos (*fp); }
Code (f_acosh)	{ *fp = acosh (*fp); }
Code (f_alog)	{ *fp = pow10 (*fp); }
Code (f_asin)	{ *fp = asin (*fp); }
Code (f_asinh)	{ *fp = asinh (*fp); }
Code (f_atan)	{ *fp = atan (*fp); }
Code (f_atan2)	{ fp [1] = atan2 (fp [1], fp [0]); fp++; }
Code (f_atanh)	{ *fp = atanh (*fp); }
Code (f_cos)	{ *fp = cos (*fp); }
Code (f_cosh)	{ *fp = cosh (*fp); }
Code (f_exp)	{ *fp = exp (*fp); }
Code (f_expm1)	{ *fp = exp (*fp) - 1.0; }
Code (f_ln)	{ *fp = log (*fp); }
Code (f_lnp1)	{ *fp = log (*fp) + 1.0; }
Code (f_log)	{ *fp = log10 (*fp); }
Code (f_sin)	{ *fp = sin (*fp); }
Code (f_sincos)	{ --fp; fp [0] = cos (fp [1]); fp [1] = sin (fp [1]); }
Code (f_sinh)	{ *fp = sinh (*fp); }
Code (f_sqrt)	{ *fp = sqrt (*fp); }
Code (f_tan)	{ *fp = tan (*fp); }
Code (f_tanh)	{ *fp = tanh (*fp); }


LISTWORDS (floating) =
{
	CO (">FLOAT",		to_float),
	CO ("D>F",		d_to_f),
	CO ("F!",		f_store),
	CO ("F*",		f_star),
	CO ("F+",		f_plus),
	CO ("F-",		f_minus),
	CO ("F/",		f_slash),
	CO ("F0<",		f_zero_less),
	CO ("F0=",		f_zero_equal),
	CO ("F<",		f_less_than),
	CO ("F>D",		f_to_d),
	CO ("F@",		f_fetch),
	CO ("FALIGN",		align),
	CO ("FALIGNED",		aligned),
	CO ("FCONSTANT",	f_constant),
	CO ("FDEPTH",		f_depth),
	CO ("FDROP",		f_drop),
	CO ("FDUP",		f_dup),
	CS ("FLITERAL",		f_literal),
	CO ("FLOAT+",		float_plus),
	CO ("FLOATS",		floats),
	CO ("FLOOR",		floor),
	CO ("FMAX",		f_max),
	CO ("FMIN",		f_min),
	CO ("FNEGATE",		f_negate),
	CO ("FOVER",		f_over),
	CO ("FROT",		f_rot),
	CO ("FROUND",		f_round),
	CO ("FSWAP",		f_swap),
	CO ("FVARIABLE",	f_variable),
	CO ("REPRESENT",	represent),
/* floating point extension words */
	CO ("DF!",		f_store),
	CO ("DF@",		f_fetch),
	CO ("DFALIGN",		align),
	CO ("DFALIGNED",	aligned),
	CO ("DFLOAT+",		float_plus),
	CO ("DFLOATS",		floats),
	CO ("F**",		f_star_star),
	CO ("F.",		f_dot),
	CO ("FABS",		f_abs),
	CO ("FACOS",		f_acos),
	CO ("FACOSH",		f_acosh),
	CO ("FALOG",		f_alog),
	CO ("FASIN",		f_asin),
	CO ("FASINH",		f_asinh),
	CO ("FATAN",		f_atan),
	CO ("FATAN2",		f_atan2),
	CO ("FATANH",		f_atanh),
	CO ("FCOS",		f_cos),
	CO ("FCOSH",		f_cosh),
	CO ("FE.",		f_e_dot),
	CO ("FEXP",		f_exp),
	CO ("FEXPM1",		f_expm1),
	CO ("FLN",		f_ln),
	CO ("FLNP1",		f_lnp1),
	CO ("FLOG",		f_log),
	CO ("FS.",		f_s_dot),
	CO ("FSIN",		f_sin),
	CO ("FSINCOS",		f_sincos),
	CO ("FSINH",		f_sinh),
	CO ("FSQRT",		f_sqrt),
	CO ("FTAN",		f_tan),
	CO ("FTANH",		f_tanh),
	CO ("F~",		f_proximate),
	SC ("PRECISION",	sys.fprec),
	CO ("SET-PRECISION",	set_precision),
	CO ("SF!",		s_f_store),
	CO ("SF@",		s_f_fetch),
	CO ("SFALIGN",		align),
	CO ("SFALIGNED",	aligned),
	CO ("SFLOAT+",		s_float_plus),
	CO ("SFLOATS",		s_floats),
};
COUNTWORDS (floating, "Floating point + extensions");
