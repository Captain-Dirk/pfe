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
 * This file is version 0.8.6 of 08-Sep-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.z
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/* 
 * main.c ---	basic initializations, startup
 * (duz 15Jul93)
 */

#include "sysdep.h"

#include <stdlib.h>
#include <string.h>

#include <unistd.h>
#include <signal.h>

#include "syserr.h"
#include "term.h"
#include "lined.h"
#include "forth.h"
#include "support.h"


struct memory
	membot,			/* start of each area */
	memtop;			/* end of each area */

struct memsiz
	memsiz;			/* size of each area in cells */

Cell *	sp;			/* the stack pointer */
double *fp;			/* the floating point stack pointer */
Cell *	lp;			/* pointer to local variables */
CFA **	rp;			/* the return stack pointer */
CFA *	ip;			/* the instruction pointer */
CFA	w;			/* used inside the inner interpreter */
				/* points to data area of any EXECUTEd word */

struct sysvar sys;		/* all other FORTH variables */

struct options option =		/* initialized with defaults */
{
	0,			/* verbose */
	0,			/* quiet */
	0,			/* debug */
	LOWER_CASE,		/* lower */
	0,			/* noterm */
	TOTAL_SIZE,		/* total_size of system in bytes */
	STACK_SIZE		/* stack size in cells */
		? STACK_SIZE
		: (TOTAL_SIZE >> 3) / sizeof (Cell),
	FLT_STACK_SIZE		/* floating point stack size in items */
		? FLT_STACK_SIZE
		: (TOTAL_SIZE >> 4) / sizeof (double),
	RET_STACK_SIZE		/* return stack size in items */
		? RET_STACK_SIZE
		: (TOTAL_SIZE >> 4) / sizeof (Cell),
	MAX_FILES,		/* files */
	NULL,			/* binary file containing dictionary */
	EDITOR_IS,		/* preferred text file editor */
	NULL,			/* blkfile */
	NULL,			/* incfile */
};

struct lined accept_lined;

static void
init_accept_lined (void)
{
	extern void accept_executes_xt (int);
	static void (*exec [10]) (int) =
	{
		accept_executes_xt, accept_executes_xt, accept_executes_xt,
		accept_executes_xt, accept_executes_xt, accept_executes_xt,
		accept_executes_xt, accept_executes_xt, accept_executes_xt,
		accept_executes_xt,
	};

	memset (&accept_lined, 0, sizeof accept_lined);
	accept_lined.history = membot.history;
	accept_lined.history_max = memsiz.history;
	accept_lined.complete = complete_dictionary;
	accept_lined.executes = exec;
	accept_lined.caps = 1;
}

/* Initialisierungen ====================================================== */

void *
getmem (size_t n)
{
	void *p = malloc (n);
	if (p == NULL)
		fatal ("out of memory");
	return p;
}

static void
allocate (void *p, uCell size)
/* verteilt den gegebenen Speicher an die einzelnen Speicherbereiche */
{
	void *q = (char *)p + size;
#	define ALLOC(AREA,SIZE) ( \
		memtop.AREA = q, memsiz.AREA = SIZE, ADD (q, -(SIZE)), \
		membot.AREA = q)

	ALLOC (files, option.max_files * sizeof (File));
	ALLOC (history, HISTORY_SIZE);
	ALLOC (tib, TIB_SIZE);
	ALLOC (pocket, POCKET_SIZE);
	ALLOC (rstack, option.ret_stack_size * sizeof (Cell));
	ALLOC (fstack, option.flt_stack_size * sizeof (double));
	ALLOC (stack, option.stack_size * sizeof (Cell));
#	undef ALLOC

	if ((char *)q < (char *)p + MIN_PAD + MIN_HOLD + 0x4000)
		fatal ("impossible memory map");
	membot.pfa = p;
	memtop.pfa = q;
	memsiz.pfa = (char *)q - (char *)p;
	init_accept_lined ();
}

static void
howto (void)
{
	fprintf (stderr,
		"Usage: %s [-befhkrsv] [file]\n"
		"  -bFILE"	"\tuse FILE as block device\n"
		"  -dFILE"	"\treload dictionary from FILE\n"
		"  -eNAME"	"\tNAME of preferred editor [%s]\n"
		"  -fN\t"	"\tmaximum N simultaneously open files [%lu]\n"
		"  -h\t"	"\tdisplay this message and exit\n"
		"  -kSIZE"	"\tSIZE of system in KBytes [%luK]\n"
		"  -l\t"	"\tallow input of lower case words [%s]\n"
		"  -rSIZE"	"\tSIZE of return stack in cells [%lu]\n"
		"  -sSIZE"	"\tSIZE of stack in cells [%lu]\n"
		"  -v\t"	"\tverbose\n"
		"the given file is loaded initially\n\n",
		argv0,
		option.editor,
		(unsigned long)option.max_files,
		(unsigned long)option.total_size >> 10,
		option.lower ? "ON" : "OFF",
		(unsigned long)option.ret_stack_size,
		(unsigned long)option.stack_size);
	exit (1);
}

static void			/* Signal handler that leads to */
abort_on_sig (int sig)		/* a throw. Gets installed for all signals */
{				/* you can recover from in your system. */
	char *s;

	signal (sig, abort_on_sig);
	switch (sig)
	{
	default:	s = sigmsg (sig);
			throw (-2, s, strlen (s));
#ifdef SIGSEGV
	case SIGSEGV:	throw (THROW_INVALID_MEMORY);
#endif
#ifdef SIGBUS
	case SIGBUS:	throw (THROW_ADDRESS_ALIGNMENT);
#endif
#ifdef SIGINT
	case SIGINT:	throw (THROW_USER_INTERRUPT);
#endif
#ifdef SIGFPE
	case SIGFPE:	throw (THROW_FLOATING_POINT);
#endif
	}
}

#ifdef _POSIX_JOB_CONTROL
static void
sigtstp_hdl (int sig)
{
	system_terminal ();
	raise (SIGTSTP);
}

static void
sigcont_hdl (int sig)
{
	signal (SIGCONT, sigcont_hdl);
	signal (SIGTSTP, sigtstp_hdl);
	interactive_terminal ();
}
#endif

static void
install_signal_handlers (void)
{
	static short sigs_to_ignore [] = { SIGS_TO_IGNORE };
	static short sigs_to_abort [] = { SIGS_TO_ABORT };
	static short sigs_to_quit [] = { SIGS_TO_QUIT };
	int i;

	for (i = 0; i < DIM (sigs_to_ignore); i++)
		if (sigs_to_ignore [i])
			signal (sigs_to_ignore [i], SIG_IGN);
	for (i = 0; i < DIM (sigs_to_abort); i++)
		signal (sigs_to_abort [i], abort_on_sig);
	for (i = 0; i < DIM (sigs_to_quit); i++)
		signal (sigs_to_quit [i], graceful_exit);
#ifdef _POSIX_JOB_CONTROL
	signal (SIGCONT, sigcont_hdl);
	signal (SIGTSTP, sigtstp_hdl);
#endif
}

void
main (int argc, char *argv [])
{
	char *t;

	additional_initializations ();
	argv0 = *argv++;
	for (argc--; argc && *(t = *argv) == '-'; argc--, argv++)
	{
		switch (*++t)
		{
		case 'b':
			option.blkfile = ++t;
			break;
		case 'd':
			option.binfile = ++t;
			break;
		case 'D':
			option.debug = *++t != '-';
			break;
		case 'e':
			option.editor = ++t;
			break;
		case 'f':
			option.max_files = atoi (++t);
			if (option.max_files < 4)
				option.max_files = 4;
			break;
		default:
		case 'h':
			howto ();
		case 'k':
			option.total_size = atoi (++t) << 10;
			break;
		case 'l':
			option.lower = *++t != '-';
			break;
		case 'q':
			option.quiet = *++t != '-';
			break;
		case 'r':
			option.ret_stack_size = atoi (++t);
			break;
		case 's':
			option.stack_size = atoi (++t);
			break;
		case 'v':
			option.verbose = *++t != '-';
			break;
		}
	}
	if (argc)
		option.incfile = *argv;
	install_signal_handlers ();
	t = getmem ((size_t)option.total_size);
	if (!option.quiet)
	{
		dot_version_();
		outf ("\n\nHi there, enjoy Forth!\n\n");
	}
	if (!prepare_terminal ())
	{
		fputs ("Warning: screen control not operating!\n", stderr);
		option.noterm = 1;
	}
	interactive_terminal ();
	atexit (system_terminal);
	allocate (t, option.total_size);
	cold ();
	do_abort ();
}
