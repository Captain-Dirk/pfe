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
 * locals.c ---		The Optional Locals Word Set
 * (duz 08Jul93)
 */

#include "sysdep.h"

#include "forth.h"
#include "support.h"


Code (paren_local)
{
	new_local ((char *)sp [1], sp [0]);
	sp += 2;
}

Code (locals_bar)
{
	for (;;)
	{
		char *p = word (' ');
		int l = *(Byte *)p++;

		if (l == 1 && *p == '|')
			break;
		new_local (p, l);
	}
	new_local (NULL, 0);
}

code (local_execution)
{
	*--sp = lp [(int)*ip++];
}

code (local_exit)
{
	lp = (Cell *)rp [1];
	rp = (CFA **)*rp;
	ip = *rp++;
}

code (to_local)
{
	lp [(int)*ip++] = *sp++;
}


LISTWORDS (locals) =
{
	CI ("(LOCAL)",		paren_local),
	CI ("LOCALS|",		locals_bar),
};
COUNTWORDS (locals, "Locals + extensions");
