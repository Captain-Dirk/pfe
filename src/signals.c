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
 * This file is version 0.9.4 of 30-Apr-94
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * signals.c --- Handle signals.
 * (duz 25Apr94)
 */

#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include "config.h"
#include "term.h"
#include "forth.h"
#include "support.h"
#include "compiler.h"


enum { Fatal, Abort, Default };	/* classification of signals */

typedef struct			/* all we need to know about a signal */
{
  short sig;			/* the signal */
  short	cLass;			/* a classification */
  Xt hdl;			/* a forth word to handle the signal */
  char *name;			/* the name of the signal */
#ifndef HAVE_SYS_SIGLIST
  char *msg;			/* a textual signal description */
#endif
}
Siginfo;

#ifdef OLDCPP

#ifdef HAVE_SYS_SIGLIST
# define SIG(NM,CL,MSG)		{ NM, CL, NULL, "NM" }
#else
# define SIG(NM,CL,MSG)		{ NM, CL, NULL, "NM", MSG }
#endif

#else

#ifdef HAVE_SYS_SIGLIST
# define SIG(NM,CL,MSG)		{ NM, CL, NULL, #NM }
#else
# define SIG(NM,CL,MSG)		{ NM, CL, NULL, #NM, MSG }
#endif

#endif

static Siginfo siginfo [] =
{
#ifdef SIGABRT
  SIG (SIGABRT, Fatal, "abnormal termination (abort)"),
#endif
#ifdef SIGALRM
  SIG (SIGALRM, Abort, "time out (alarm)"),
#endif
#ifdef SIGBUS
  SIG (SIGBUS, THROW_ADDRESS_ALIGNMENT, NULL),
#endif
#ifdef SIGCHLD
  SIG (SIGCHLD, Default, "change in status of child"),
#endif
#ifdef SIGCONT
  SIG (SIGCONT, Default, "continue stopped process"),
#endif
#ifdef SIGEMT
  SIG (SIGEMT, Abort, "hardware fault (EMT)"),
#endif
#ifdef SIGFPE
  SIG (SIGFPE, THROW_FLOATING_POINT, NULL),
#endif
#ifdef SIGHUP
  SIG (SIGHUP, Fatal, "hangup"),
#endif
#ifdef SIGILL
  SIG (SIGILL, Abort, "illegal hardware instruction"),
#endif
#ifdef SIGINFO
  SIG (SIGINFO, Default, "status request from keyboard"),
#endif
#ifdef SIGINT
  SIG (SIGINT, THROW_USER_INTERRUPT, NULL),
#endif
#ifdef SIGIO
  SIG (SIGIO, Default, "asynchronous io"),
#endif
#ifdef SIGIOT
  SIG (SIGIOT, Abort, "hardware fault (IOT)"),
#endif
#ifdef SIGKILL
  SIG (SIGKILL, Default, "kill"),
#endif
#ifdef SIGPIPE
  SIG (SIGPIPE, Fatal, "write to pipe with no readers"),
#endif
#ifdef SIGPOLL
  SIG (SIGPOLL, Abort, "pollable event (poll)"),
#endif
#ifdef SIGPROF
  SIG (SIGPROF, Abort, "profiling time alarm (setitimer)"),
#endif
#ifdef SIGPWR
  SIG (SIGPWR, Default, "power fail/restart"),
#endif
#ifdef SIGQUIT
  SIG (SIGQUIT, Fatal, "terminal quit key"),
#endif
#ifdef SIGSEGV
  SIG (SIGSEGV, THROW_INVALID_MEMORY, NULL),
#endif
#ifdef SIGSTOP
  SIG (SIGSTOP, Default, "stop"),
#endif
#ifdef SIGSYS
  SIG (SIGSYS, Abort, "invalid system call"),
#endif
#ifdef SIGTERM
  SIG (SIGTERM, Fatal, "terminated"),
#endif
#ifdef SIGTRAP
  SIG (SIGTRAP, Abort, "hardware fault (trace trap)"),
#endif
#ifdef SIGTSTP
  SIG (SIGTSTP, Default, "terminal stop character"),
#endif
#ifdef SIGTTIN
  SIG (SIGTTIN, Default, "background read from control tty"),
#endif
#ifdef SIGTTOU
  SIG (SIGTTOU, Default, "background write to control tty"),
#endif
#ifdef SIGURG
  SIG (SIGURG, Default, "urgent condition"),
#endif
#ifdef SIGUSR1
  SIG (SIGUSR1, Abort, "user defined signal 1"),
#endif
#ifdef SIGUSR2
  SIG (SIGUSR2, Abort, "user defined signal 2"),
#endif
#ifdef SIGVTALRM
  SIG (SIGVTALRM, Abort, "virtual time alarm (setitimer)"),
#endif
#ifdef SIGWINCH
  SIG (SIGWINCH, Abort, "terminal window size change"),
#endif
#ifdef SIGXCPU
  SIG (SIGXCPU, Fatal, "CPU limit exceeded"),
#endif
#ifdef SIGXFSZ
  SIG (SIGXFSZ, Abort, "file size limit exceeded"),
#endif
};

static void
sig_handler (int sig)		/* Signal handler for all signals */
{
  Siginfo *s;
  const char *msg;

  for (s = siginfo; s < &siginfo [DIM (siginfo)]; s++)
    if (sig == s->sig)
      break;

  if (s == &siginfo [DIM (siginfo)] ||
      (s->cLass == Default && !s->hdl))
    {
      signal (sig, SIG_DFL);	/* No C handler and no FORTH handler: */
      raise (sig);		/* This signal should not have beed caught, */
      return;			/* so raise it again. */
    }
#ifdef EMX
  signal (sig, SIG_ACK);	/* EMX: acknowledge signal */
#elif !BSD
  signal (sig, sig_handler);	/* other systems: reinstall handler */
#endif
  if (s->hdl)
    run_forth (s->hdl);		/* a forth-handled signal */
  else
    {
#ifdef HAVE_SYS_SIGLIST
      msg = sys_siglist [sig];
#else
      msg = s->msg;
#endif
      switch (s->cLass)
	{
	default:		/* an ANSI-Forth defined condition */
	  tHrow (s->cLass);
	case Abort:		/* another catchable signal */
	  tHrow (-2, msg, strlen (msg));
	case Fatal:		/* a signal that kills us */
	  fatal ("got signal %s, %s", s->name, msg);
	  exit (1);
	}
    }
}


/*
 * Actions to take when job control interferes or on window size change:
 */

#ifdef SIGTSTP
void
sigtstp_hdl (int sig)
{
  on_stop ();
#if BSD
  kill (getpid (), SIGSTOP);
#else
  signal (SIGTSTP, SIG_DFL);
  raise (SIGTSTP);
  signal (SIGTSTP, sigtstp_hdl);
#endif
  on_continue ();
}
#endif

#ifdef SIGWINCH
static void
winchg_hdl (int sig)
{
  signal (sig, winchg_hdl);
  on_winchg ();
}
#endif

void
install_signal_handlers (void)
{
  int i;

  for (i = 0; i < DIM (siginfo); i++)
    signal (siginfo [i].sig, sig_handler);

#ifdef SIGTSTP
  signal (SIGTSTP, sigtstp_hdl);
#endif
#ifdef SIGWINCH
  winchg_hdl (SIGWINCH);
#endif
}


Xt
forth_signal (int sig, Xt xt)
/*
 * xt != NULL: install forth word as signal handler for signal
 * xt == NULL: install pfe default signal handler for signal
 */
{
  Xt old = siginfo [sig].hdl;
  siginfo [sig].hdl = xt;
  return old;
}

void
load_signals (Wordl *wid)
/*
 * Load constants for each signal found into the dictionary.
 */
{
  Siginfo *s;
  char *nfa;
  Head *h;

  for (s = siginfo; s < siginfo + DIM (siginfo); s++)
    {
      h = make_head (s->name, strlen (s->name), &nfa, wid);
      h->cfa = constant_runtime;
      COMMA (s->sig);
    }
}
