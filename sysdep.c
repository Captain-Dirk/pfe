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
 * This file is version 0.8.2 of 16-Aug-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/ef-VERSION.tar.z
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * sysdep.c ---	put here any definitions, missing in your system
 * (duz 05Aug93)
 */

#include "sysdep.h"

/* ========================================================================= */
#if defined (LINUX)
/* ========================================================================= */

/* Linux must be an ideal system. Nothing's missing! */

void
additional_initializations (void)
{
}

/* ========================================================================= */
#elif defined (AIX3)
/* ========================================================================= */

#include <locale.h>

char PC, *UP, *BC;		/* now use -lcurses instead of -ltermcap */
short ospeed;

void
additional_initializations (void)
{
	setlocale (LC_NUMERIC, "En_US");
}

/* ========================================================================= */
#elif defined (HPUX)
/* ========================================================================= */

char PC, *UP, *BC;		/* now use -lcurses instead of -ltermcap */
short ospeed;

void
additional_initializations (void)
{
}

/* ========================================================================= */
#elif defined (SYSVR2)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#include <stdio.h>
#include <limits.h>
void
additional_initializations (void)
{
}

/* ========================================================================= */
#elif defined (XNX386)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#include <stdio.h>
#include <sys/ndir.h>

#define PATH_MAX MAXNAMLEN

void
additional_initializations (void)
{
}
/* ========================================================================= */
#endif
/* ========================================================================= */
#ifdef LACKS_AH_TRIG
/* ========================================================================= */

/*
 * Simple acosh(), asinh(), atanh() for those unfortunates who don't
 * have them. These are oversimplified routines (no error or boundry
 * checking). !!! DONT TRUST THESE ROUTINES !!!
 */
#include <math.h>
double acosh (double n)
	{ return log (n + sqrt (n * n - 1)); }
double asinh (double n)
	{ return (n < 0 ? -1.0 : 1.0) * log (fabs (n) + sqrt (n * n + 1)); }
double atanh (double n)
	{ return log (1.0 + ((2.0 * n) / (1.0 - n))) * 0.5; }

/* ========================================================================= */
#endif
/* ========================================================================= */
#ifdef LACKS_MEMMOVE
/* ========================================================================= */

/*
 *	Slow but hopefully functional replacement for memmove
 */
void memmove(char *d, char *s, const unsigned n)
{
	if (s > d)
	{
		while (n-- > 0)
			*d++ = *s++;
	}
	else
	{
		s += n - 1;
		d += n - 1;
		while (n-- > 0)
			*d-- = *s--;
	}
}

/* ========================================================================= */
#endif
/* ========================================================================= */
#ifdef LACKS_ATEXIT
/* ========================================================================= */

static void (*exit_function)() = NULL;

void atexit(void (*ex_func)(void))
{
	exit_function = ex_func;
}
#undef exit

void trick_exit(int n)
{
	if (NULL != exit_function)
		(*exit_function)();
	exit(n);
}

/* ========================================================================= */
#endif
/* ========================================================================= */
#ifdef LACKS_RENAME
/* ========================================================================= */

int
rename (const char *source, const char *target)
/*
 *  Rename file,
 *  This is not foolproof routine, one of those "I'll do it better when
 *  I have more time" things
 */
{
	char save_name [PATH_MAX+1]; /* Name of saved file */

	if (access(target, 0) == 0)
	{
		sprintf (save_name, "%s~", target);
		if (access (save_name, 0) == 0 ||
		    unlink (save_name) == -1 ||
		    link (target, save_name) == -1 ||
		    unlink (target) == -1)
			return -1;
	}
	if (link (source, target) == -1)
	{
		if (save_name != NULL)
			if (link (save_name, target) == -1)
				return -1;
			else
				unlink (save_name);
		return -1;
	}
	if (unlink (source) == -1)
		return -1;
	if (save_name != NULL)
		unlink (save_name);
	return 0;
}
/* ========================================================================= */
#endif
/* ========================================================================= */
