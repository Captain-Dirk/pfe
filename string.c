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
 * string.c ---		The Optional String Word Set
 * (duz 08Jul93)
 */

#include "sysdep.h"

#include <string.h>
#include <ctype.h>

#include "ef.h"
#include "support.h"

Code (dash_trailing)
{
	char *p = (char *)sp [1];
	uCell n = sp [0];
	while (n > 0 && p [n-1] == ' ')
		n--;
	sp [0] = n;
}

Code (slash_string)
{
	uCell a = *sp++;
	if (a < sp [0])
	{
		sp [0] -= a;
		sp [1] += a;
	}
	else
	{
		sp [1] += sp [0];
		sp [0] = 0;
	}
}

Code (blank)
{
	memset ((char *)sp [1], ' ', (uCell)sp [0]);
	sp += 2;
}

Code (cmove)
{
	char *p = (char *)sp [2];
	char *q = (char *)sp [1];
	uCell n = sp [0];
	sp += 3;
	while (n--)
		*q++ = *p++;
}

Code (cmove_up)
{
	char *p = (char *)sp [2];
	char *q = (char *)sp [1];
	uCell n = sp [0];
	sp += 3;
	p += n;
	q += n;
	while (n--)
		*--q = *--p;
}

Code (compare)
{
	char *p1 = (char *)sp [3];
	uCell u1 = sp [2];
	char *p2 = (char *)sp [1];
	uCell u2 = sp [0];
	int d;

	sp += 3;
	if (u1 < u2)
		*sp = (d = memcmp (p1, p2, u1)) == 0
			? -1
			: d < 0 ? -1 : 1;
	else
		*sp = (d = memcmp (p1, p2, u2)) == 0
			? u1 == u2 ? 0 : 1
			: d < 0 ? -1 : 1;
}

Code (search)
{
	char *p;

	p = search ((char *)sp [3], sp [2], (char *)sp [1], sp [0]);
	++sp;
	if (p == NULL)
		sp [0] = FALSE;
	else
	{
		sp [0] = TRUE;
		sp [1] += p - (char *)sp [2];
		sp [2] = (Cell)p;
	}
}

Code (sliteral)
{
	compile ();
	alloc_string ((char *)sp [1], sp [0]);
	sp += 2;
}
COMPILES (sliteral, s_quote_execution);


LISTWORDS (string) =
{
	CO ("-TRAILING",	dash_trailing),
	CO ("/STRING",		slash_string),
	CO ("BLANK",		blank),
	CO ("CMOVE",		cmove),
	CO ("CMOVE>",		cmove_up),
	CO ("COMPARE",		compare),
	CO ("SEARCH",		search),
	CS ("SLITERAL",		sliteral)
};
COUNTWORDS (string, "String + extensions");
