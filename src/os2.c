/*
 * This file is part of the portable Forth environment written in ANSI C.
 * Copyright (C) 1995  Dirk Uwe Zoller
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * This file is version 0.9.11 of 13-Apr-95
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de:/pub/languages/forth/pfe-VERSION.tar.gz
 * or	sunsite.unc.edu:/pub/languages/forth/pfe-VERSION.tar.gz
 * or	ftp.cygnus.com:/pub/forth/pfe-VERSION.tar.gz
 *
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * os2.c ---	Words making sense in OS/2 only.
 *		This file exports a word set system_words. So should do
 *		any alternative files you might create for your OS.
 *
 * (duz 08Mar95)
 */
/* Ok, this is just a dummy yet. */

#include "forth.h"
#include "support.h"
#include <time.h>

Code (clock)			/* CLOCK ( --- ticks )	return clock() */
{
  *--sp = (Cell)clock ();
}

LISTWORDS (system) =
{
  CO ("CLOCK",		clock),
  OC ("CLK_TCK",	CLK_TCK),
};
COUNTWORDS (system, "OS/2 words");
