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
 * syserr.c ---	implements signal handling, handles errors from system
 * (DUZ 08Feb93)
 */

#include "sysdep.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <errno.h>

#include "syserr.h"


/* very simple error handling for fatal errors ============================ */

char *progname = NULL;

void
fatal (char *msg, ...)
{
  char buf [128];
  va_list p;

  va_start (p, msg);
  vsprintf (buf, msg, p);
  if (progname)
    fprintf (stderr, "\n%s: %s (fatal)\n", progname, buf);
  else
    fprintf (stderr, "\n%s (fatal)\n", buf);
  exit (2);
}

void
syserr (char *syscall)
{
  fatal ("%s(): %s", syscall, strerror (errno));
}


/* provide some simple signal support ====================================== */

char *
sigmsg (int sig)
{
  static char buf [25];
  static char *msg [] =
    {
      "Hangup",			/* These strings are cited from */
      "Interrupt",		/* Rochkind: Advanced UNIX programming */
      "Quit",
      "Illegal Instruction",
      "Trace Trap",
      "IOT instruction",
      "EMT instruction",
      "Floating point exception",
      "Kill",
      "Bus error",
      "Segmentation Violation",
      "Bad arg to system call",
      "Broken pipe",
      "Alarm clock",
      "Terminate signal",
      "User signal 1",
      "User signal 2",
    };

  if ((unsigned)sig <= 17)
    return msg [sig - 1];
  sprintf (buf, "signal %d received", sig);
  return buf;
}

void
graceful_exit (int sig)
{
  if ((unsigned)sig <= 17)
    fprintf (stderr, "\n\n%s.\n", sigmsg (sig));
  else
    fprintf (stderr, "\n\nSignal %d received, terminated.\n", sig);
  exit (1);
}

#ifdef USE_SIGACTION

#include <signal.h>

/* reliable signal() based on sigaction() ================================== */
/* this function is taken from W.R.Stevens, Advanced Programming in UNIX === */

Sigfunc
Signal (int signo, Sigfunc func)
{
  struct sigaction act, oact;

  act.sa_handler = func;
  sigemptyset (&act.sa_mask);
  act.sa_flags = 0;
  if (signo == SIGALRM)
    {
#ifdef SA_INTERRUPT
      act.sa_flags |= SA_INTERRUPT;	/* SunOS */
#endif
    }
  else
    {
#ifdef SA_RESTART
      act.sa_flags |= SA_RESTART;	/* SVR4, 4.3+BSD */
#endif
    }
  if (sigaction (signo, &act, &oact) < 0)
    return SIG_ERR;
  return oact.sa_handler;
}

#endif
