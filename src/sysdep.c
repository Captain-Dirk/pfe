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
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * This file is version 0.9.1c of 24-Feb-94
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * sysdep.c ---	put here any definitions missing in your system
 *		most of this file contributed by Marko Teiste
 * (duz 05Aug93)
 */

#include "sysdep.h"

/* ========================================================================= */
#if defined (LINUX)
/* ========================================================================= */

void
additional_initializations (void)
{
}

/* ========================================================================= */
#elif defined (EMX)
/* ========================================================================= */

void
additional_initializations (void)
{
}

/* ========================================================================= */
#elif defined (AIX3)
/* ========================================================================= */

#include <locale.h>

void
additional_initializations (void)
{
  setlocale (LC_NUMERIC, "En_US");
}

/* ========================================================================= */
#elif defined (HPUX)
/* ========================================================================= */

void
additional_initializations (void)
{
}

/* ========================================================================= */
#elif defined (APOLLO)
/* ========================================================================= */

void
additional_initializations (void)
{
}

/* ========================================================================= */
#elif defined (ULTRIX)
/* ========================================================================= */

void
additional_initializations (void)
{
}

/* ========================================================================= */
#elif defined (IRIX)		/* provided by: spc@pineal.math.fau.edu	     */
/* ========================================================================= */

void
additional_initializations (void)
{
}

/* ========================================================================= */
#elif defined (SYSVR2)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#include <stdio.h>

void
additional_initializations (void)
{
}

/* ========================================================================= */
#elif defined (ESIX386)		/* provided by: Lennart Benschop	     */
/* ========================================================================= */

#include <stdio.h>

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
#elif defined (ALPHA_OSF1)
/* ========================================================================= */

void
additional_initializations (void)
{
}

/* ========================================================================= */
#endif
#ifdef LACKS_TERMCAP
/* ========================================================================= */

char *UP, *BC;			/* now use -lcurses instead of -ltermcap */

/* ========================================================================= */
#endif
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
#ifdef LACKS_MEMMOVE
/* ========================================================================= */

void
memmove (char *d, const char *s, unsigned n)
{
  if (s > d)
    {
      while (--n >= 0)
	*d++ = *s++;
    }
  else
    {
      while (--n >= 0)
	d [n] = s [n];
    }
}

/* ========================================================================= */
#endif
#ifdef LACKS_ATEXIT
/* ========================================================================= */

static atexit_fp atexitfun [10];
static int atexitfuns = 0;

void
atexit (atexit_fp fun)
{
  atexitfun [atexitfuns++] = fun;
}

void
trick_exit (int n)
{
  int i;

  for (i = atexitfuns; --i >= 0; )
    (*atexitfun [i]) ();
#undef exit /* use the real one now: */
  exit (n);
}

/* ========================================================================= */
#endif
#ifdef LACKS_RENAME
/* ========================================================================= */

int
rename (const char *source, const char *target)
/*
 * Rename file,
 * This is not a foolproof routine, one of those
 * "I'll do it better when I have more time" things
 */
{
  char save_name [PATH_MAX+1];	/* Name of saved file */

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
