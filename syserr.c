/* This file is version 0.7.2 of 29-Jul-93 */
/*****************************************************************************/
/* This is a preliminary version. It's provided for evaluation and comment   */
/* only. It's updated weekly!						     */
/*****************************************************************************/
/*									     */
/*  This file belongs to portable Forth-Environment, written in C.	     */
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
/*  Check for the latest version of this package via anonymous ftp at	     */
/*									     */
/*		roxi.rz.fht-mannheim.de					     */
/*		/pub/unix/languages/ef-VERSION.tar.z			     */
/*									     */
/*  Thank You.								     */
/*									     */
/*****************************************************************************/
/*****************************************************************************
 *
 * EF ---	A FORTH-system based on ANSI-C
 *
 * syserr.c	implements signal handling, handles errors from system
 *
 * (DUZ 08Feb93)
 *
 ****************************************************************************/


#include "missing.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <signal.h>

#include "efconst.h"
#include "syserr.h"


/* something like atexit() ================================================ */

static atfinish_fp
	atfinish_list [10],
	*atfinish_next = atfinish_list;

void
atfinish (atfinish_fp f)
{
	*atfinish_next++ = f;
}

void
finish (int code)
{
	atfinish_fp *f;
	for (f = atfinish_list; f < atfinish_next; f++)
		(*f) ();
	exit (code);
}

/* very simple error handling for fatal errors ============================ */

char *argv0 = NULL;

void
fatal (char *msg, ...)
{
	char buf [256];
	void *p;

	va_start (p, msg);
	vsprintf (buf, msg, p);
	if (argv0)
		fprintf (stderr, "\n%s: %s (fatal)\n", argv0, buf);
	else
		fprintf (stderr, "\n%s (fatal)\n", buf);
	finish (2);
}

void
syserr (char *syscall)
{
	extern int errno;
	fatal ("%s() %s", syscall, strerror (errno));
}


/* catch all signals, dispatch to user-installed handlers ================= */

static sighdl_fp *sig_hdl;

static void
setsig (int sig, void (*fcn) (int))
{
	switch ((size_t)signal (sig, SIG_IGN))
	{
	case SIG_ERR:
		#ifdef LINUX
		syserr ("signal");
		#endif
	case SIG_IGN:
		return;
	case SIG_DFL:
		break;
	default:
		fatal ("signal already caught");
	}
	if (signal (sig, fcn) == SIG_ERR)
		#ifdef LINUX
		syserr ("signal")
		#endif
		;
}

static void
dispatch_signal (int sig)
{
	setsig (sig, dispatch_signal);
	(*sig_hdl [sig - SIGHUP]) (sig);
}

char *
sigmsg (int sig)
{
	static char buf [25];
	static char *msg [] =
	{
		"Hangup",
		"Interrupt",
		"Quit",
		"Illegal Instruction",
		"Trace Trap",
		"SIGIOT",
		"SIGEMT",
		"Floating point exception",
		"Kill",
		"Bus error",
		"Segmentation Violation",
		"SIGSYS",
		"SIGPIPE",
		"SIGALRM",
		"Terminated",
		"SIGUSR1",
		"SIGUSR2",
	};

	if ((unsigned)sig <= 17)
		return msg [sig - 1];
	sprintf (buf, "signal %d received", sig);
	return buf;
}

static void
graceful_exit (int sig)
{
	if ((unsigned)sig <= 17)
		fprintf (stderr, "\n\n%s.\n", sigmsg (sig));
	else
		fprintf (stderr, "\n\nSignal %d received, terminated.\n", sig);
	finish (1);
}

void
install_signal_handlers (sighdl_fp *hdl)
{
	int i;

	sig_hdl = hdl;
	for (i = SIGHUP; i < SIGHUP + MAX_SIGNAL; i++)
		if (i != SIGKILL)
			setsig (i, hdl [i - SIGHUP]
				? dispatch_signal
				: graceful_exit);
}
