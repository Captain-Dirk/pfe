/*
 * sysdep.h ---	system dependent declarations
 *		This file is included from every source module
 *		in the very first place.
 *
 * (duz 25Apr94)
 */

#ifndef __SYSDEP_H
#define __SYSDEP_H

/*
 * Explanations of some constants that MUST be given here for any system:
 * (Many of them are determined automagically now so I stripped the
 *  description a little)
 *
 * BSD_LIKE		define if your system is a BSD variant
 *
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
#if defined (Linux)
/* ========================================================================= */

#include "sysauto.h"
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
#elif defined (BSD386)
/* ========================================================================= */

#include "sysauto.h"
#define BSD_LIKE 1
#define ISO_CHARSET

/* ========================================================================= */
#elif defined (EMX)
/* ========================================================================= */

#include "sysauto.emx"
#include <io.h>

/* ========================================================================= */
#elif defined (AIX3)
/* ========================================================================= */

#include "sysauto.h"
#define ISO_CHARSET
extern int errno;

/* ========================================================================= */
#elif defined (HPUX)
/* ========================================================================= */

#include "sysauto.h"

/*
#define _INCLUDE_XOPEN_SOURCE
#define _INCLUDE_HPUX_SOURCE
#define _INCLUDE_AES_SOURCE
*/
#define _INCLUDE_POSIX_SOURCE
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

#include "sysauto.h"
#define _XOPEN_SOURCE

/* ========================================================================= */
#elif defined (ULTRIX)
/* ========================================================================= */

#include "sysauto.h"
#define BSD_LIKE 1
#define ISO_CHARSET
#define unix

/* ========================================================================= */
#elif defined (IRIX)		/* provided by: spc@pineal.math.fau.edu	     */
/* ========================================================================= */

#include "sysauto.h"
#define ISO_CHARSET

/* ========================================================================= */
#elif defined (SYSVR2)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#include "sysauto.h"
#include <sys/types.h>
typedef unsigned long fpos_t;
#define ISO_CHARSET

/* ========================================================================= */
#elif defined (ESIX386)		/* provided by: Lennart Benschop	     */
/* ========================================================================= */

#include "sysauto.h"
#include <sys/types.h>
#define ISO_CHARSET

/* ========================================================================= */
#elif defined (XNX386)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#include "sysauto.h"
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
#define ISO_CHARSET

/* ========================================================================= */
#else
/* ========================================================================= */

#include "sysauto.h"

/* ========================================================================= */
#endif
/* ========================================================================= */

#ifdef __GNUC__			/* try to get the best of the library */
#define _GNU_SOURCE		/* and include files */
#endif

/* different libraries need different of these definitions to reveal their */
/* full capabilities: */

#define _SVID_SOURCE
#define _POSIX_C_SOURCE 2
#define _XOPEN_SOURCE
#define _INCLUDE_POSIX_SOURCE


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

#if !HAVE_AH_TRIG
double acosh (double n);
double asinh (double n);
double atanh (double n);
#endif

#ifndef HAVE_ATEXIT
typedef (*atexit_fp) (void);
void atexit (atexit_fp ex_func);
void trick_exit (int);
#define exit trick_exit
#endif

#endif /* __SYSDEP_H */
