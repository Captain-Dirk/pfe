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
 * This file is version 0.8.1 of 13-Aug-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/ef-VERSION.tar.z
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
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
 * CELL_ALIGN		neccessary alignment for a Cell
 * DFLOAT_ALIGN		neccessary alignment for a C double
 * SFLOAT_ALIGN		neccessary alignment for a C float
 *
 * SIGS_TO_IGNORE	a comma-separated list of signals you wish to ignore.
 *			if undefined, you have no such signals
 *
 * SIGS_TO_ABORT	a comma-separated list of signals that should lead
 *			to an ABORT" signal-description"
 *
 * SIGS_TO_QUIT		a comma-separated list of the other signals you can
 *			catch on your system, e.g. SIG_HUB (while no system
 *			allows you to catch SIG_KILL). The program tries to
 *			do a graceful_exit() on arrival.
 *
 * USE_IOCTL		define if your system has no `tcsetattr()'
 * LACKS_TERMCAP	define if your system has no <termcap.h>
 */

#ifndef __SYSDEP_H
#define __SYSDEP_H

#define _POSIX_C_SOURCE	1

/* ========================================================================= */
#if defined (LINUX)
/* ========================================================================= */

#define BIG_ENDIAN	0

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	4
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	0

#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, SIGUSR1, SIGSEGV, SIGUSR2, \
			SIGALRM, SIGCHLD

#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGABRT, SIGUNUSED, SIGPIPE, \
			SIGTERM, SIGSTKFLT

/* ========================================================================= */
#elif defined (AIX3)
/* ========================================================================= */

#define BIG_ENDIAN	1

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	4
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	SIGTRAP, SIGTSTP, SIGCHLD, SIGTTIN, SIGTTOU, \
			SIGMSG, SIGWINCH, SIGPWR

#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGEMT, SIGFPE, SIGBUS, SIGSEGV, \
			SIGSYS, SIGALRM, SIGXFSZ, SIGUSR1, SIGUSR2, \
			SIGPROF, SIGVTALRM, SIGPRE

#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGABRT, SIGPIPE, SIGTERM, \
			SIGXCPU, SIGDANGER

#define LACKS_TERMCAP
extern int errno;

/* ========================================================================= */
#elif defined (HPUX)
/* ========================================================================= */

#define BIG_ENDIAN	1

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	8
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	SIGTRAP, SIGTSTP, SIGCHLD, SIGTTIN, SIGTTOU

#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, SIGBUS, SIGSEGV, \
			SIGSYS, SIGALRM, SIGUSR1, SIGUSR2

#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGABRT, SIGPIPE, SIGTERM

#define _HPUX_SOURCE
#define LACKS_TERMCAP

double acosh (double n);
double asinh (double n);
double atanh (double n);

/* ========================================================================= */
#elif defined (SYSVR2)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#define BIG_ENDIAN	0

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	4
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	SIGSYS, SIGEMT, SIGCLD

#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, SIGBUS, SIGSEGV, SIGALRM

#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGIOT, SIGPIPE, SIGTERM

#define USE_IOCTL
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
