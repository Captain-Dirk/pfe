/*
 * This file is part of the portable Forth environment written in ANSI C.
 * Copyright (C) 1993  Dirk Uwe Zoller
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * This file is version 0.8.4 of 24-Aug-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.z
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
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
#include "compiler.h"


Code (dot_s)
{
	int i, dd, fd;

	dd = memtop.stack - sp;
	fd = memtop.fstack - fp;
	if (dd == 0)
		if (fd == 0)
		{
			/* both stacks empty */
			outf ("<stacks empty> ");
		}
		else
		{
			/* only floating point stack not empty */
			outf ("\n<stack empty>%23.7G ", fp [0]);
			for (i = 1; i < fd; i++)
				outf ("\n%36.7G ", fp [i]);
		}
	else
		if (fd == 0)
		{
			/* only data stack not empty */
			for (i = 0; i < dd; i++)
				outf ("\n%10d [%08X] ", sp [i], sp [i]);
		}
		else
		{
			int bd = dd < fd ? dd : fd;
			for (i = 0; i < bd; i++)
				outf ("\n%10d [%08X]%15.7G ",
					sp [i], sp [i], fp [i]);
			for (; i < dd; i++)
				outf ("\n%10d [%08X] ", sp [i], sp [i]);
			for (; i < fd; i++)
				outf ("\n%36.7G ", fp [i]);
		}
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
		outf ("%08X ", (uCell)p);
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
	for (ip = (CFA *)TO_BODY (xt); !question_cr (); )
	{
		outf ("%08lX: ", (long)ip);
		xt = *ip;
		if (*xt == literal_execution_)
		{
			outf ("%d ", *(Cell *)++ip);
			ip++;
			continue;
		}
		if (*xt == f_literal_execution_)
		{
			while (!DFALIGNED (++ip));
			outf ("%g ", *(double *)ip);
			ip = (CFA *)((char *)ip + sizeof (double));
			continue;
		}
		nfa = to_name (xt);
		dot_name (nfa);
		if (	*xt == if_execution_
		    ||	*xt == else_execution_
		    ||	*xt == do_execution_
		    ||	*xt == question_do_execution_
		    ||	*xt == of_execution_)
		{
			ip++;
			outf ("%08X ", (char *)ip + *(Cell *)ip);
			ip++;
			continue;
		}
		if (	*xt == s_quote_execution_
		    ||	*xt == c_quote_execution_
		    ||	*xt == dot_quote_execution_
		    ||	*xt == abort_quote_execution_
		    ||	*xt == system_quote_execution_)
		{
			Byte *s = (Byte *)++ip;
			ADD (ip, aligned (*s + 1));
			outf ("%*.*s\"", *s, *s, s + 1);
			continue;
		}
		ip++;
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
	unsmudge_();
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
			if (sys.lower_case)
				to_upper (p, len);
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
	CI ("[THEN]",		noop),
};
COUNTWORDS (toolkit, "Programming-Tools + parts of extensions");
