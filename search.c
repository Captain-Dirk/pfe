/* This file is version 0.7.4a of 04-Aug-93 */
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
 * search.c ---		The Optional Search Order Word Set
 * (duz 09Jul93)
 */

#include "missing.h"

#include <string.h>
#include "ef.h"
#include "support.h"


code (definitions)
{
	sys.current = sys.context [0];
}

Code (forth_wordlist)
{
	*--sp = (Cell)&((Wordl *)membot.pfa) [1];
}

Code (get_current)
{
	*--sp = (Cell)sys.current;
}

Code (get_order)
{
	Wordl **p, **q;
	Cell n = 0;

	for (p = sys.context; p <= &sys.only; p++)
	{
		if (!*p) continue;
		for (q = sys.context; *q != *p; q++);
		if (q == p)
			*--sp = (Cell)*p, n++;
	}
	*--sp = n;
}

Code (search_wordlist)
{
	char *nfa;

	nfa = search_wordlist ((char *)sp [2], sp [1], (Wordl *)sp [0]);
	if (nfa == NULL)
	{
		sp += 2;
		sp [0] = 0;
	}
	else
	{
		sp += 1;
		sp [0] = *nfa & IMMEDIATE ? 1 : -1;
		sp [1] = (Cell)nfa;
	}
}

Code (set_current)
{
	sys.current = (Wordl *)*sp++;
}

Code (set_order)
{
	Cell i, n = *sp++;

	if (n > ORDER_LEN)
		throw (THROW_SEARCH_OVER);
	for (i = 0; i < n; i++)
		sys.context [i] = (Wordl *)*sp++;
	for ( ; i < ORDER_LEN; i++)
		sys.context [i] = NULL;
}

Code (wordlist)
{
	*--sp = (Cell)word_list ();
}

/* Search order extension words ============================================ */

code (also)
{
	int i;

	if (sys.context [ORDER_LEN - 1])
		throw (THROW_SEARCH_OVER);
	for (i = ORDER_LEN; --i > 0; )
		sys.context [i] = sys.context [i - 1];
}

code (forth)
{
	sys.context [0] = (Wordl *)membot.pfa + 1;
}

code (only)
{
	ZERO (sys.context);
	sys.context [0] = sys.current = sys.only = (Wordl *)membot.pfa;
}

Code (order)
{
	int i;

	get_order_();
	for (i = *sp++; --i >= 0; )
	{
		Wordl *w = (Wordl *)*sp++;
		if (w == (Wordl *)membot.pfa)
			outs ("ONLY ");		else
		if (w == (Wordl *)membot.pfa + 1)
			outs ("FORTH ");	else
		dot_name (to_name (BODY_FROM (w)));
	}
}

Code (previous)
{
	int i;

	for (i = 0; i < ORDER_LEN - 1; i++)
		sys.context [i] = sys.context [i + 1];
	sys.context [i] = NULL;
	for (i = 0; i < ORDER_LEN; i++)
		if (sys.context [i])
			return;
	throw (THROW_SEARCH_UNDER);
}

LISTWORDS (search) =
{
	CO ("DEFINITIONS",	definitions),
	CO ("FORTH-WORDLIST",	forth_wordlist),
	CO ("GET-CURRENT",	get_current),
	CO ("GET-ORDER",	get_order),
	CO ("SEARCH-WORDLIST",	search_wordlist),
	CO ("SET-CURRENT",	set_current),
	CO ("SET-ORDER",	set_order),
	CO ("WORDLIST",		wordlist),
	CO ("ALSO",		also),
	CO ("FORTH",		forth),
	CO ("ONLY",		only),
	CO ("ORDER",		order),
	CO ("PREVIOUS",		previous)
};
COUNTWORDS (search, "Search-order + extensions");
