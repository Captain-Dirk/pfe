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
 * This file is version 0.8.10 of 14-Oct-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.z
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * sysdep.h ---	missing declarations in your system
 *		This file is included from every source module
 *		in the very first place.
 *
 *		Organization of this file greatly improved by Marko Teiste.
 *
 * (duz 26Jul93)
 */

#ifndef __SYSDEP_H
#define __SYSDEP_H

#define _POSIX_C_SOURCE	1
#define _INCLUDE_POSIX_SOURCE

#include <limits.h>

/*
 * Explanations of some constants that MUST be given here for any system:
 *
 * BIG_ENDIAN		0 -> low byte first (i86), 1 -> like M68k
 * CELL_TYPE		integer type assignment compatible to a pointer
 * HALF_CELL_TYPE	integer type using half as much bits as CELL_TYPE
 *
 * CELL_ALIGN		neccessary alignment for a Cell
 * DFLOAT_ALIGN		neccessary alignment for a C double
 * SFLOAT_ALIGN		neccessary alignment for a C float
 *
 * SIGS_TO_IGNORE	a comma-separated list of signals you wish
 *			to be ignored
 *
 * SIGS_TO_ABORT	a comma-separated list of signals that should lead
 *			to an ABORT" signal-description"
 *
 * SIGS_TO_QUIT		a comma-separated list of the other signals you can
 *			catch on your system, e.g. SIGHUB (while no system
 *			allows you to catch SIGKILL). The program tries to
 *			do a graceful_exit() on arrival.
 *
 * These constants CAN be given according to your system's capabilities:
 *
 * LACKS_TERMIOS	define if your system has no `tcsetattr()'
 * LACKS_TERMCAP	define if your system has no <termcap.h>
 * LACKS_ATEXIT		some older system don't have atexit, try to emulate it
 * LACKS_RENAME		compile in emulation for "safe" rename()
 * LACKS_AH_TRIG	define if you don't have atanh, acosh and asinh
 *			(this is first aid only, if you really need these
 *			you should get them e.g. from GNU lib)
 * LACKS_MEMMOVE	this will compile implementation of memmove if
 *			you don't have one and you don't trust your memcpy
 * LACKS_STRERROR	define this if you don't have strerror()
 * LACKS_USLEEP		define this if you don't have usleep() in unistd.h
 * USE_SIGACTION	define this if your system knows sigaction()
 */

/* ========================================================================= */
#if defined (LINUX)
/* ========================================================================= */

#define BIG_ENDIAN	0
#define CELL_TYPE	int
#define HALF_CELL_TYPE	short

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
#define CELL_TYPE	int
#define HALF_CELL_TYPE	short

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
#define CELL_TYPE	int
#define HALF_CELL_TYPE	short

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	8
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	_SIGTRAP, _SIGTSTP, _SIGCHLD, _SIGTTIN, _SIGTTOU
#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, _SIGBUS, SIGSEGV, \
			_SIGSYS, _SIGALRM, _SIGUSR1, _SIGUSR2
#define SIGS_TO_QUIT	_SIGHUP, _SIGQUIT, SIGABRT, _SIGPIPE, SIGTERM

#define _INCLUDE_XOPEN_SOURCE
#define _INCLUDE_HPUX_SOURCE

#define LACKS_TERMCAP
#define LACKS_AH_TRIG
#define LACKS_USLEEP

/* ========================================================================= */
#elif defined (ULTRIX)
/* ========================================================================= */

#define BIG_ENDIAN	0
#define CELL_TYPE	int
#define HALF_CELL_TYPE	short

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	4
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	0
#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, SIGUSR1, SIGSEGV, SIGUSR2, \
			SIGALRM, SIGCHLD, SIGEMT, SIGBUS, SIGSYS
#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGABRT, SIGPIPE, \
			SIGTERM 

#define unix
#define LACKS_USLEEP

/* ========================================================================= */
#elif defined (IRIX)		/* provided by: spc@pineal.math.fau.edu	     */
/* ========================================================================= */

#define BIG_ENDIAN	1
#define CELL_TYPE	int
#define HALF_CELL_TYPE	short

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	4
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	SIGSYS, SIGTRAP, SIGEMT, SIGCLD, SIGUSR1, SIGUSR2
#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, SIGBUS, SIGSEGV, SIGALRM, \
			SIGSYS
#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGIOT, SIGABRT, SIGPIPE, SIGTERM, \
			SIGPWR

#define LACKS_TERMCAP

/* ========================================================================= */
#elif defined (SYSVR2)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#define BIG_ENDIAN	0
#define CELL_TYPE	int
#define HALF_CELL_TYPE	short

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	4
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	SIGSYS, SIGTRAP, SIGEMT, SIGCLD, SIGUSR1, SIGUSR2
#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, SIGBUS, SIGSEGV, SIGALRM, \
			SIGSYS
#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGIOT, SIGABRT, SIGPIPE, SIGTERM, \
			SIGPWR

#define LACKS_TERMIOS
#define LACKS_TERMCAP
#define LACKS_ATEXIT
#define LACKS_RENAME
#define LACKS_AH_TRIG
#define LACKS_MEMMOVE
#define LACKS_STRERROR

#define remove unlink

#include <sys/types.h>
typedef unsigned long fpos_t;

/* ========================================================================= */
#elif defined (XNX386)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#define BIG_ENDIAN	0
#define CELL_TYPE	int
#define HALF_CELL_TYPE	short

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	4
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	SIGSYS, SIGTRAP, SIGEMT, SIGCLD, SIGUSR1, SIGUSR2
#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, SIGBUS, SIGSEGV, SIGALRM, \
			SIGSYS
#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGIOT, SIGABRT, SIGPIPE, SIGTERM, \
			SIGPWR

/*
 *  Note that some versions have faulty /usr/include/string.h
 *  If you get message "parse error before ';'" on line that has strerror
 *  check /usr/include/string.h (or /usr/local/lib/gcc-lib/include/string.h)
 *  (#define strerror(code) probably has a semicolon at the end of line,
 *  remove it).
 *
 *  Also remove definition of va_list from stdio.h 
 */
#include <sys/types.h>

#define remove unlink

#define LACKS_RENAME
#define LACKS_ATEXIT
#define LACKS_AH_TRIG
#define LACKS_TERMIOS
#define LACKS_TERMCAP
#define LACKS_MEMMOVE

/* ========================================================================= */
#elif defined (AIX12)		/* duz, cloned from Marko's SYSVR2 port	     */
/* ========================================================================= */

#define BIG_ENDIAN	0
#define CELL_TYPE	int
#define HALF_CELL_TYPE	short

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	4
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	SIGSYS, SIGTRAP, SIGEMT, SIGCLD, SIGUSR1, SIGUSR2
#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, SIGBUS, SIGSEGV, SIGALRM, \
			SIGSYS
#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGIOT, SIGABRT, SIGPIPE, SIGTERM, \
			SIGPWR

#define LACKS_TERMCAP
#define LACKS_ATEXIT
#define LACKS_RENAME
#define LACKS_AH_TRIG
#define LACKS_MEMMOVE
#define LACKS_STRERROR

#define remove unlink

#include <sys/types.h>
typedef unsigned long fpos_t;

/* ========================================================================= */
#elif defined (ALPHA_OSF1) /*provided by HOOFT@EMBL-Heidelberg.DE, Rob Hooft */
/* ========================================================================= */

#define BIG_ENDIAN	0
#define CELL_TYPE	long
#define HALF_CELL_TYPE	int

#define CELL_ALIGN	8
#define DFLOAT_ALIGN	8
#define SFLOAT_ALIGN	8

#define SIGS_TO_IGNORE	0
#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, SIGUSR1, SIGSEGV, SIGUSR2, \
			SIGALRM, SIGCHLD, SIGEMT, SIGBUS, SIGSYS
#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGABRT, SIGPIPE, \
			SIGTERM 

#define LACKS_TERMCAP
#define _POSIX_JOB_CONTROL

/* ========================================================================= */
#else
/* ========================================================================= */

#define LINUX
#undef __SYSDEP_H
#include "sysdep.h"

/* ========================================================================= */
#endif
/* ========================================================================= */

#ifdef LACKS_MEMMOVE
void memmove (char *, const char *, const unsigned);
#endif

#ifdef LACKS_AH_TRIG
double acosh (double n);
double asinh (double n);
double atanh (double n);
#endif

#ifdef LACKS_ATEXIT
typedef (*atexit_fp) (void);
void atexit (atexit_fp ex_func);
void trick_exit (int);
#define exit trick_exit
#endif

#ifdef LACKS_RENAME
int rename (const char *, const char *);
#endif

#ifdef LACKS_STRERROR
extern char *sys_errlist[];
#define strerror(x) sys_errlist[x]
#endif

#endif /* __SYSDEP_H */
