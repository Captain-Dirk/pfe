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
 * This file is version 0.8.5a of 01-Sep-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.z
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * debug.c ---	analyze compiled code
 * (duz 26Aug93)
 */

#include <string.h>

#include "term.h"
#include "forth.h"
#include "support.h"
#include "compiler.h"

static int locals;

static CFA *
decompile_word (CFA *ip, char *p, Decomp *d)
{
	static Decomp default_style = { SKIPS_NOTHING, 0, 0, 0, 0 };
	CFA xt = *ip++;
	Semant *s;
	char *nfa, buf [80];

	s = to_semant (xt);
	*d = s ? s->decomp : default_style;
	if (*xt == literal_execution_)
	{
		strcpy (p, str_dot (*(Cell *)ip, buf + sizeof buf, sys.base));
		return ++ip;
	}
	if (*xt == locals_bar_execution_)
	{
		int i;

		locals += *(Cell *)ip;
		p += sprintf (p, "LOCALS| ");
		for (i = locals; --i >= 0; )
			p += sprintf (p, "<%c> ", 'A' - 1 + locals - i);
		p += sprintf (p, "| ");
		return ++ip;
	}
	if (*xt == local_execution_)
	{
		sprintf (p, "<%c> ", 'A' + 1 + locals - *(Cell *)ip);
		return ++ip;
	}
	if (*xt == to_local_execution_)
	{
		sprintf (p, "TO <%c> ", 'A' + 1 + locals - *(Cell *)ip);
		return ++ip;
	}
	if (s == NULL)
	{
		nfa = to_name (xt);
		sprintf (p, "%.*s ", *nfa & 0x1F, nfa + 1);
		return ip;
	}
	else
		nfa = s->name;
	switch (d->skips)
	{
	case SKIPS_CELL:
	case SKIPS_OFFSET:
		INC (ip, Cell);
	default:
		sprintf (p, "%.*s ", *nfa & 0x1F, nfa + 1);
		return ip;
	case SKIPS_DCELL:
		sprintf (p, "%s. ", str_d_dot_r (*(dCell *)ip,
					buf + sizeof buf, 0, sys.base));
		INC (ip, dCell);
		return ip;
	case SKIPS_FLOAT:
#if FLOAT_ALIGN > CELL_ALIGN
		if (!DFALIGNED (ip))
			ip++;
#endif
		sprintf (p, "%g ", *(double *)ip);
		INC (ip, double);
		return ip;
	case SKIPS_STRING:
		sprintf (p, "%.*s %.*s\" ",
			 *nfa & 0x1F, nfa + 1,
			 *(Byte *)ip, (Byte *)ip + 1);
		ADD (ip, aligned (*(Byte *)ip + 1));
		return ip;
	}
}

void
decompile (CFA *ip)
{
	char buf [0x80];
	Seman2 *s;
	Decomp d;
	int indent = 4;

	cr_();
	spaces (indent);
	start_question_cr_();
	locals = 0;
	for (;;)
	{
		s = (Seman2 *)to_semant (*ip);
		ip = decompile_word (ip, buf, &d);
		indent += d.ind_bef;
		if (d.cr_bef || sys.out + strlen (buf) >= xmax)
		{
			if (question_cr ())
				break;
			spaces (indent);
		}
		outs (buf);
		spaces (d.space);
		indent += d.ind_aft;
		if (d.cr_aft)
		{
			if (question_cr ())
				break;
			spaces (indent);
		}
		if (s == &semicolon_semantics)
			break;
	}
}
