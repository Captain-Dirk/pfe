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
 * This file is version 0.9.3a of 11-Mar-94
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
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
 * HOST_SYSTEM		string descibing the host system, e.g. "Linux"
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
 * NSIG			number of signals your system has,
 *			if not defined in <signal.h>, define it here!
 *
 * These constants CAN be given according to your system's capabilities:
 *
 * LACKS_ATEXIT		some older system don't have atexit, try to emulate it
 * LACKS_RENAME		compile in emulation for "safe" rename()
 * LACKS_AH_TRIG	define if you don't have atanh, acosh and asinh
 *			(this is first aid only, if you really need these
 *			you should get them e.g. from GNU lib)
 * LACKS_MEMMOVE	this will compile an implementation of memmove if
 *			you don't have one and you don't trust your memcpy
 * LACKS_STRERROR	define this if you don't have strerror()
 * LACKS_USLEEP		define this if you don't have usleep() in unistd.h
 * USE_SIGACTION	define this if your system knows sigaction()
 * ISO_CHARSET		define if your machine has ISO 8895-1 character
 *			set (most workstations have?)
 *
 * Global register variables when using GCC:
 *
 * Forth uses some global variables very often. A conventional Forth keeps
 * them in processor registers. In ANSI-C a global variable cannot be
 * declared "register". GNU-C however provides a method to do so and we try
 * to use it here conditionally.
 * The critical variables are ip, w, sp, rp, lp, fp, i.e. the instruction
 * pointer and several stack pointers. For each of these variables you
 * can decide individually if a register should be allocated globally.
 * E.g. if you want to use a register for the global variable ip, define
 * the following symbols accordingly:
 *
 * GLOBREG		define this in the Makefile to 1
 * register_ip		define this to "register" or to nothing
 * ext_reg_ip		define this to "register" or to "extern"
 * the_reg_ip		define this to the machine dependent register
 *			name to be used or to nothing.
 */

/* ========================================================================= */
#if defined (LINUX)
/* ========================================================================= */

#define HOST_SYSTEM	"Linux"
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

#define ISO_CHARSET

/* ================ */
/* Dynload macros   */
/* ================ */

#include <unistd.h>	/* get uselib prototype */

typedef struct
{
	unsigned nargs		:	4;	/* # of arguments */
	unsigned restype	:	2;	/* result type */
	unsigned 		:	2;	/* reserved -- complex res */
	unsigned argtype	:	2;	/* double/long arg flags */
	unsigned 		:	22;	/* other argtypes shifted */
						/* from here */
} control_word ;


/* ==================================================================== */
/* Types from control_word struct 					*/
/* ==================================================================== */

#define DYN_INTEGER	0
#define DYN_LONGINT	1
#define DYN_FLOAT	2
#define DYN_LONGFLOAT	3

#define exec(sub,resulthi,resultlo)	\
	__asm__ __volatile__ ("call %2;movl %%edx, %0;movl %%eax, %1":	\
	"=g" (resulthi), "=g" (resultlo):"g" (sub): "eax", "edx");
#define cpush(x)	\
	__asm__ __volatile__ ("pushl %0;"::"g" (x));

/* not sure if this float stuff is right.  Are singles and 
   doubles same length?  Are these stored in a different forth stack?
   How do I copy things back and forth from int/pointer stack to
   float stack? */

#define lowfresult(x)	\
	__asm__ __volatile__ ("fstpl %0;":"=g" (x));
#define highfresult(x)		lowfresult(x);

/* ========================================================================= */
#elif defined (EMX)
/* ========================================================================= */

#define HOST_SYSTEM	"EMX"
#define BIG_ENDIAN	0
#define CELL_TYPE	int
#define HALF_CELL_TYPE	short

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	4
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	0
#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGEMT, SIGFPE, SIGBUS, SIGSEGV, \
			SIGSYS, SIGUSR1, SIGUSR2, SIGALRM, SIGBREAK
#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGABRT, SIGPIPE, SIGTERM

#define LACKS_USLEEP
#define LACKS_AH_TRIG

#include <io.h>

/* ========================================================================= */
#elif defined (AIX3)
/* ========================================================================= */

#define HOST_SYSTEM	"AIX/rs6000"
#define BIG_ENDIAN	1
#define CELL_TYPE	int
#define HALF_CELL_TYPE	short

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	4
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	SIGTRAP, SIGCHLD, SIGTTIN, SIGTTOU, \
			SIGMSG, SIGWINCH, SIGPWR
#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGEMT, SIGFPE, SIGBUS, SIGSEGV, \
			SIGSYS, SIGALRM, SIGXFSZ, SIGUSR1, SIGUSR2, \
			SIGPROF, SIGVTALRM, SIGPRE
#define SIGS_TO_QUIT	SIGHUP, SIGQUIT, SIGABRT, SIGPIPE, SIGTERM, \
			SIGXCPU, SIGDANGER

#define ISO_CHARSET

extern int errno;

/* ========================================================================= */
#elif defined (HPUX)
/* ========================================================================= */

#define HOST_SYSTEM	"HP-UX"
#define BIG_ENDIAN	1
#define CELL_TYPE	int
#define HALF_CELL_TYPE	short

#define CELL_ALIGN	4
#define DFLOAT_ALIGN	8
#define SFLOAT_ALIGN	4

#define SIGS_TO_IGNORE	_SIGTRAP, _SIGCHLD, _SIGTTIN, _SIGTTOU
#define SIGS_TO_ABORT	SIGINT, SIGILL, SIGFPE, _SIGBUS, SIGSEGV, \
			_SIGSYS, _SIGALRM, _SIGUSR1, _SIGUSR2
#define SIGS_TO_QUIT	_SIGHUP, _SIGQUIT, SIGABRT, _SIGPIPE, SIGTERM

#define _INCLUDE_XOPEN_SOURCE
#define _INCLUDE_HPUX_SOURCE

#define LACKS_AH_TRIG
#define LACKS_USLEEP
#define ISO_CHARSET

#if defined (GLOBREG) && defined (__GNUC__)
/* unfortunately, though it has enough registers, for some reason declaring
 * the most important variable sp as register, doesn't work on this machine. */
#define register_ip	register
#define register_w	register
#define register_sp
#define register_rp	register
#define register_lp	register
#define register_fp	register

#define ext_reg_ip	register
#define ext_reg_w	register
#define ext_reg_sp	extern
#define ext_reg_rp	register
#define ext_reg_lp	register
#define ext_reg_fp	register

#define the_reg_ip	asm ("%r18")
#define the_reg_w	asm ("%r17")
#define the_reg_sp   /* asm ("%r16") */
#define the_reg_rp	asm ("%r15")
#define the_reg_lp	asm ("%r14")
#define the_reg_fp	asm ("%r13")
#endif

/* ========================================================================= */
#elif defined (APOLLO)
/* ========================================================================= */

#define HOST_SYSTEM	"Apollo/Domain OS"
#define BIG_ENDIAN	1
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

#define _XOPEN_SOURCE

#define LACKS_MALLOC

/* ========================================================================= */
#elif defined (ULTRIX)
/* ========================================================================= */

#define HOST_SYSTEM	"Ultrix/RISC"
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
#define ISO_CHARSET

/* ========================================================================= */
#elif defined (IRIX)		/* provided by: spc@pineal.math.fau.edu	     */
/* ========================================================================= */

#define HOST_SYSTEM	"IRIX"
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

#define ISO_CHARSET

/* ========================================================================= */
#elif defined (SYSVR2)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#define HOST_SYSTEM	"SYSVR2"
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

#define LACKS_ATEXIT
#define LACKS_RENAME
#define LACKS_AH_TRIG
#define LACKS_MEMMOVE
#define LACKS_STRERROR
#define ISO_CHARSET

#define remove unlink

#include <sys/types.h>
typedef unsigned long fpos_t;

/* ========================================================================= */
#elif defined (ESIX386)		/* provided by: Lennart Benschop	     */
/* ========================================================================= */

#define HOST_SYSTEM	"ESIX386"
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

#define LACKS_USLEEP
#define ISO_CHARSET

#define remove unlink

#include <sys/types.h>

/* ========================================================================= */
#elif defined (XNX386)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#define HOST_SYSTEM	"XNX386"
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
#define LACKS_MEMMOVE
#define ISO_CHARSET

/* ========================================================================= */
#elif defined (ALPHA_OSF1) /*provided by HOOFT@EMBL-Heidelberg.DE, Rob Hooft */
/* ========================================================================= */

#define HOST_SYSTEM	"Alpha/OSF1"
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

#if !defined (GLOBREG) || !defined (__GNUC__)
#define register_ip
#define register_w
#define register_sp
#define register_rp
#define register_lp
#define register_fp

#define ext_reg_ip	extern
#define ext_reg_w	extern
#define ext_reg_sp	extern
#define ext_reg_rp	extern
#define ext_reg_lp	extern
#define ext_reg_fp	extern

#define the_reg_ip
#define the_reg_w
#define the_reg_sp
#define the_reg_rp
#define the_reg_lp
#define the_reg_fp
#endif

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
