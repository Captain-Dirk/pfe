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
 * toolkit.c ---	The Optional Programming-Tools Word Set
 * (duz 09Jul93)
 */

#include "sysdep.h"

#include <string.h>
#include <ctype.h>
#include "syserr.h"
#include "term.h"
#include "support.h"


Code (dot_s)
{
	Cell *p;

	if (sp < memtop.stack)
		for (p = sp; p < memtop.stack; p++)
			outf ("\n"DCSTR" ["HXSTR"] ", *p, *p);
	else
		outf ("<stack empty> ");
}

Code (question)
{
	fetch_();
	dot_();
}

Code (dump)
{
	uCell i, j, n = (uCell)*sp++;
	Byte *p;

	POP (Byte *, sp, p);
	cr_();
	start_question_cr_();
	outf ("%*s ", sizeof (Cell) * 2, "");
	for (j = 0; j < 16; j++)
		outf ("%02X ", (uCell)(p + j) & 0x0F);
	for (j = 0; j < 16; j++)
		outf ("%X", (uCell)(p + j) & 0x0F);
	for (i = 0; i < n; i += 16, p += 16)
	{
		if (question_cr ())
			break;
		outf (HXSTR" ", (uCell)p);
		for (j = 0; j < 16; j++)
			outf ("%02X ", p [j]);
		for (j = 0; j < 16; j++)
			outf ("%c", isprint (p [j]) ? p [j] : '.');
	}
	space_();
}

Code (see)			/* a quick hack that doesn't work well */
{
	char *nfa;
	CFA xt, *ip;

	nfa = tick (&xt);
	if (*xt != colon_runtime)
		throw (THROW_ARG_TYPE);
	start_question_cr_();
	for (ip = (CFA *)TO_BODY (xt); !question_cr (); ip++)
	{
		xt = *ip;
		if (*xt == literal_execution_)
		{
			ip++;
			outf ("%d ", *(Cell *)ip);
			continue;
		}
		else
		{
			nfa = to_name (xt);
			dot_name (nfa);
		}
	}
}

Code (words)
{
	Wordl w;
	char **t, **s;
	char l, id;
	pcode p;

	cr_();
	start_question_cr_();
	w = sys.context [0] ? *sys.context [0] : *sys.only;
	for (t = thrwlw (&w); *t; t = thrwlw (&w))
	{
		l = **t & 0x1F;
		if (sys.out + 20 - sys.out % 20 + 2 + l > xmax)
		{
			if (question_cr ())
				break;
		}
		else
			if (sys.out)
				tab (20);
		s = name_to_link (*t);
		p = *link_from (s);
		if (p == colon_runtime)
			id = ':';
		else if (p == create_runtime)
			id = 'v';
		else if (p == constant_runtime)
			id = 'c';
		else if (p == sysvar_runtime)
			id = 's';
		else if (p == sysconst_runtime)
			id = 'c';
		else if (p == vocabulary_runtime)
			id = 'v';
		else if (p == does_defined_runtime)
			id = 'd';
		else if (p == marker_runtime)
			id = 'm';
		else /* must be primitive */
			id = 'p';
		outf ("%c ", id);
		dot_name (*t);
		*t = *s;
	}
	space_();
}

/* Programming-Tools Extension words */

code (ahead)
{
	forward_mark_();
	*--sp = ORIG_MAGIC;
}

Code (bye)
{
	save_buffers_();
	close_all_files_();
	if (option.quiet)
		outc ('\n');
	else
		outs ("\nGoodbye!\n");
	exit (0);
}

Code (cs_pick)
{
	Cell n = (*sp-- + 1) << 1;
	sp [0] = sp [n];
	sp [1] = sp [n + 1];
}

Code (cs_roll)
{
	Cell n = *sp++;
	dCell h = ((dCell *)sp) [n];
	for (; n > 0; n--)
		((dCell *)sp) [n] = ((dCell *)sp) [n - 1];
	((dCell *)sp) [0] = h;
}

Code (forget)
{
	CFA xt;
	forget (tick (&xt));
}

Code (bracket_else)
{
	char *p;
	int len, level = 1;

	do
	{
		for (;;)
		{
			p = word (' ');
			if ((len = *(Byte *)p++) == 0)
				break;
			if (len == 4 && strncmp (p, "[IF]", 4) == 0)
				++level;
		else	if (len == 6 && strncmp (p, "[ELSE]", 6) == 0)
				if (--level == 0) return; else ++level;
		else	if (len == 6 && strncmp (p, "[THEN]", 6) == 0)
				if (--level == 0) return;
		}
	}
	while (refill ());
	throw (THROW_UNEXPECTED_EOF);
}

Code (bracket_if)
{
	if (*sp++ == 0)
		bracket_else_();
}

Code (bracket_then) {}

LISTWORDS (toolkit) =
{
	CO (".S",		dot_s),
	CO ("?",		question),
	CO ("DUMP",		dump),
	CO ("SEE",		see),
	CO ("WORDS",		words),
	CO ("AHEAD",		ahead),
	CO ("BYE",		bye),
	CO ("CS-PICK",		cs_pick),
	CO ("CS-ROLL",		cs_roll),
	CO ("FORGET",		forget),
	CI ("[ELSE]",		bracket_else),
	CI ("[IF]",		bracket_if),
	CI ("[THEN]",		bracket_then),
};
COUNTWORDS (toolkit, "Programming-Tools + parts of extensions");
