/* This file is version 0.7.5 of 06-Aug-93 */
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
/* This file is version 0.7.5 of 06-Aug-93 */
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
/*
 * sysdep.h ---	missing declarations in your system
 *
 *		This file is included from every source module
 *		in the first first place.
 *		Insert any missing declarations HERE!
 *
 * (duz 26Jul93)
 */


/*
 * Explanations of some constants that MUST be given here for any system:
 *
 * BIG_ENDIAN		0 -> low byte first (i86), 1 -> like M68k
 *
 * SIGS_TO_IGNORE	a comma-separated list of signals you wish to ignore.
 *			if undefined, you have no such signals
 *
 * SIGS_TO_ABORT	a comma-separated list of signals that should lead
 *			to an ABORT"signal-description"
 *
 * SIGS_TO_QUIT		a comma-separated list of the other signals you can
 *			catch on your system, e.g. SIG_HUB (while no system
 *			allows you to catch SIG_KILL). The program tries to
 *			do a graceful_exit() on arrival.
 */

#ifndef __SYSDEP_H
#define __SYSDEP_H

/* ========================================================================= */
#if defined (LINUX)
/* ========================================================================= */

#define BIG_ENDIAN	0

#define SIGS_TO_IGNORE	SIGCONT, SIGSTOP, SIGTSTP, SIGTTIN, SIGTTOU

#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, SIGUSR1, SIGSEGV, SIGUSR2, \
			SIGPIPE, SIGALRM, SIGCHLD

#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGABRT, SIGUNUSED, SIGTERM, \
			SIGSTKFLT

/* ========================================================================= */
#elif defined (AIX3)
/* ========================================================================= */

#include <termio.h>

#define BIG_ENDIAN	1

#define SIGS_TO_IGNORE	SIGTRAP, SIGTSTP, SIGCHLD, SIGTTIN, SIGTTOU, \
			SIGMSG, SIGWINCH, SIGPWR

#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGEMT, SIGFPE, SIGBUS, SIGSEGV, \
			SIGSYS, SIGPIPE, SIGALRM, SIGXFSZ, SIGUSR1, SIGUSR2, \
			SIGPROF, SIGVTALRM, SIGPRE

#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGABRT, SIGTERM, SIGXCPU, \
			SIGDANGER

#define LACKS_TERMCAP
extern int errno;

/* ========================================================================= */
#elif defined (SYSVR2)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#define BIG_ENDIAN	0

#define SIGS_TO_IGNORE	SIGSYS, SIGEMT, SIGCLD

#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, SIGBUS, SIGSEGV, \
			SIGPIPE, SIGALRM

#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGIOT, SIGTERM

#define LACKS_TERMCAP

extern char *sys_errlist[];
#define strerror(x) sys_errlist[x]
extern int rename (const char *, const char *);
#define remove unlink
double acosh (double n);
double asinh (double n);
double atanh (double n);


/* ========================================================================= */
#endif
/* ========================================================================= */

#endif /* __SYSDEP_H */
