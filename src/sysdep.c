/*-
 * sysdep.c ---		Put here any definitions missing in your system.
 *			Most of this file contributed by Marko Teiste.
 * (duz 05Aug93)
 *
 * $Id: sysdep.c,v 1.2 1997/04/13 18:41:24 duz Exp $
 */

#ifdef WIN32
#include <windows.h>
#include <mapiwin.h>
#endif

#include "forth.h"

#include <stdlib.h>
#include <stdio.h>
#include <limits.h>

#if defined WATCOM
#include <i86.h>
#endif

#include "nonansi.h"
#include "missing.h"


/* ========================================================================= */
#ifndef HAVE_AH_TRIG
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
#ifndef HAVE_STRDUP
/* ========================================================================= */

#include <stdlib.h>
#include <string.h>

char *
strdup (const char *s)
{
  static char failed [] = "malloc failed";
  char *p = (char *)malloc (strlen (s) + 1);
  return p ? strcpy (p, s) : failed;
}

/* ========================================================================= */
#endif
#ifndef HAVE_MEMMOVE
/* ========================================================================= */

void
memmove (char *d, const char *s, unsigned n)
{
  if (n)
    if (s > d)
      do
	*d++ = *s++;
      while (--n > 0);
    else
      do
	{
	  --n;
	  d [n] = s [n];
	}
      while (n > 0);
}

/* ========================================================================= */
#endif
#ifndef HAVE_RENAME
/* ========================================================================= */

int
rename (const char *source, const char *target)
/*
 * Rename file,
 * This is not a foolproof routine, one of those
 * "I'll do it better when I have more time" things. -mte
 */
{
  char save_name [PATH_LENGTH+1]; /* Name of saved file */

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
#ifndef eXit
/* ========================================================================= */

static atexit_fp atexitfun [10];
static int atexitfuns = 0;

int
atexit (atexit_fp fun)
{
  atexitfun [atexitfuns++] = fun;
  return 0;
}

void
eXit (int n)
{
  int i;

  for (i = atexitfuns; --i >= 0; )
    (*atexitfun [i]) ();
  exit (n);
}

/* ========================================================================= */
#endif
/* ========================================================================= */


void
millisec (int ms)
/*
 * Somehow wait ms milli-seconds.
 * Versions using poll and select according to Stevens'
 * "Advanced Programming in the UNIX Environment" p.705
 */
{
#if defined HAVE_DELAY
  delay (ms);
#elif defined EMX
  _sleep2 (ms);
#elif defined WIN32
  Sleep (ms);
#elif defined HAVE_USLEEP
  usleep (ms * 1000);
#elif defined HAVE_POLL
  static struct pollfd dummy = { 0, POLLHUP, POLLHUP };
  poll (&dummy, 1, ms);
#elif defined HAVE_SELECT || defined HAVE_SYS_SELECT_H
  struct timeval tval;
  tval.tv_sec = ms / 1000;
  tval.tv_usec = ms % 1000 * 1000;
  select (0, NULL, NULL, NULL, &tval);
#else
  sleep ((ms + 999) / 1000);
#endif
}
