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
 * This file is version 0.9.1 of 15-Dec-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * main.c ---	basic initializations, startup
 * (duz 15Jul93)
 */

#include "sysdep.h"
#include "syserr.h"
#include "term.h"
#include "lined.h"
#include "forth.h"
#include "support.h"

#include <malloc.h>
#include <stdlib.h>
#include <string.h>

#include <unistd.h>
#include <signal.h>


struct memory
	membot,			/* start of each area */
	memtop;			/* end of each area */

struct memsiz
	memsiz;			/* size of each area in cells */

register_ip CFA *	ip the_reg_ip;
register_w  CFA		w  the_reg_w;
register_sp Cell *	sp the_reg_sp;
register_rp CFA **	rp the_reg_rp;
register_lp Cell *	lp the_reg_lp;
register_fp double *	fp the_reg_fp;

struct sysvar sys;		/* all other FORTH variables */

struct options option =		/* initialized with defaults */
{
  PREFER_CAPS,			/* capson */
  LOWER_CASE,			/* lower */
  0,				/* debug */
  0,				/* quiet */
  0,				/* verbose */
  0,				/* noterm */
  0,				/* stdio */
  1,				/* lowcfn */
  TOTAL_SIZE,			/* total_size of system in bytes */
  STACK_SIZE			/* stack size in cells */
    ? STACK_SIZE
    : (TOTAL_SIZE >> 3) / sizeof (Cell),
  FLT_STACK_SIZE		/* floating point stack size in items */
    ? FLT_STACK_SIZE
    : (TOTAL_SIZE >> 4) / sizeof (double),
  RET_STACK_SIZE		/* return stack size in items */
    ? RET_STACK_SIZE
    : (TOTAL_SIZE >> 4) / sizeof (Cell),
  MAX_FILES,			/* files */
  NULL,				/* binary file containing dictionary */
  EDITOR_IS,			/* preferred text file editor */
  NULL,				/* blkfile */
  NULL,				/* incfile */
  INC_PATHS,			/* incpath */
  INC_EXTENSIONS,		/* incext */
  BLK_PATHS,			/* blkpath */
  BLK_EXTENSIONS,		/* blkext */
  TEXT_COLS,			/* cols */
  TEXT_ROWS			/* rows */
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
  accept_lined.caps = option.capson != 0;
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
/* Allocates all memory areas in a continuous buffer at p with given size. */
{
  void *q = (char *)p + size;
#define ALLOC(TYPE,ALIGN,AREA,SIZE) \
  ( \
   memtop.AREA = (TYPE *)((size_t)q & ~((size_t)(ALIGN) - 1)), \
   memsiz.AREA = SIZE, \
   ADD (q, -(SIZE)), \
   membot.AREA = (TYPE *)q \
   )

  ALLOC (File, CELL_ALIGN, files,
	 (option.max_files + 3) * sizeof (File));
  ALLOC (char, 1, history, HISTORY_SIZE);
  ALLOC (char, 1, tib, TIB_SIZE);
  ALLOC (char, 1, pocket, POCKET_SIZE);
  ALLOC (CFA *,	CELL_ALIGN, rstack,
	 option.ret_stack_size * sizeof (CFA *));
  ALLOC (double, DFLOAT_ALIGN, fstack,
	 option.flt_stack_size * sizeof (double));
  ALLOC (Cell, CELL_ALIGN,
	 stack, option.stack_size * sizeof (Cell));
#undef ALLOC

  if ((char *)q < (char *)p + MIN_PAD + MIN_HOLD + 0x4000)
    fatal ("impossible memory map");
  membot.pfa = (Byte *)p;
  memtop.pfa = (Byte *)q;
  memsiz.pfa = (char *)q - (char *)p;
  init_accept_lined ();
}

char version_string [] =
	"A portable Forth environment written in C. "
	"Version "VERSION" of "DATE"";

char copyright_string [] =
	"\nCopyright Dirk Uwe Zoller 1993.";

char license_string [] =
	"\n"
	"\nThis program is free software; you can redistribute it and/or"
	"\nmodify it under the terms of the GNU Library General Public"
	"\nLicense as published by the Free Software Foundation; either"
	"\nversion 2 of the License, or (at your option) any later version. ";

char warranty_string [] =
	"\n"
 	"\nThis program is distributed in the hope that it will be useful,"
	"\nbut WITHOUT ANY WARRANTY; without even the implied warranty of"
	"\nMERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU"
	"\nLibrary General Public License for more details."
	"\n"
	"\nYou should have received a copy of the GNU Library General Public"
	"\nLicense along with this program; if not, write to the Free Software"
	"\nFoundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA. ";


static void
howto (void)
{
  fprintf (stderr, "%s\n%s\n"
	   "Usage: %s [-bcdefhklrsv] [file]\n"
	   "  -b FILE"	"\tuse FILE as block device\n"
	   "  -c\t"	"\tturn on CAPS lock [%s]\n"
	   "  -d FILE"	"\treload dictionary from FILE\n"
	   "  -e NAME"	"\tNAME of preferred editor [%s]\n"
	   "  -fN\t"	"\tmaximum N simultaneously open files [%lu]\n"
	   "  -h\t"	"\tdisplay this message and exit\n"
	   "  -kSIZE"	"\tSIZE of system in KBytes [%luK]\n"
	   "  -l\t"	"\tallow input of lower case words [%s]\n"
	   "  -L\t"	"\tdisplay license\n"
	   "  -pSIZE"	"\tSIZE of floating point stack in items [%lu]\n"
	   "  -q\t"	"\tsuppress signon message\n"
	   "  -rSIZE"	"\tSIZE of return stack in cells [%lu]\n"
	   "  -sSIZE"	"\tSIZE of stack in cells [%lu]\n"
	   "  -tCxR\t"	"\ttext screen has C [%d] columns and R [%d] rows\n"
	   "  -v\t"	"\tverbose\n"
	   "  -W\t"	"\tdisplay warranty. Of course: Absolutely none.\n"
	   "Turn option off by appending \"-\" to the letter.\n"
	   "The given file is loaded initially.\n\n",
	   version_string, copyright_string,
	   progname,
	   option.capson ? "ON" : "OFF",
	   option.editor,
	   (unsigned long)option.max_files,
	   (unsigned long)option.total_size >> 10,
	   option.lower ? "ON" : "OFF",
	   (unsigned long)option.flt_stack_size,
	   (unsigned long)option.ret_stack_size,
	   (unsigned long)option.stack_size,
	   option.cols, option.rows);
  exit (1);
}

static void			/* Signal handler that leads to */
abort_on_sig (int sig)		/* a throw. Gets installed for all signals */
{				/* you can recover from in your system. */
  char *s;

  Signal (sig, abort_on_sig);
  switch (sig)
    {
    default:	s = sigmsg (sig);
      throw (-2, s, strlen (s));
#ifdef SIGSEGV
    case SIGSEGV: throw (THROW_INVALID_MEMORY);
#endif
#ifdef SIGBUS
    case SIGBUS: throw (THROW_ADDRESS_ALIGNMENT);
#endif
#ifdef SIGINT
    case SIGINT: throw (THROW_USER_INTERRUPT);
#endif
#ifdef SIGFPE
    case SIGFPE: throw (THROW_FLOATING_POINT);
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
  Signal (SIGCONT, sigcont_hdl);
  Signal (SIGTSTP, sigtstp_hdl);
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
      Signal (sigs_to_ignore [i], SIG_IGN);
  for (i = 0; i < DIM (sigs_to_abort); i++)
    Signal (sigs_to_abort [i], abort_on_sig);
  for (i = 0; i < DIM (sigs_to_quit); i++)
    Signal (sigs_to_quit [i], graceful_exit);
#ifdef _POSIX_JOB_CONTROL
  Signal (SIGCONT, sigcont_hdl);
  Signal (SIGTSTP, sigtstp_hdl);
#endif
}

int
main (int argc, char *argv [])
{
  char *t;
  int lic = 0, war = 0;

  additional_initializations ();
  if ((t = getenv ("PFEINCLUDE")) != NULL)
    strcpy (option.incpaths, t),
    strcpy (option.blkpaths, t);
  progname = *argv++;
  for (argc--; argc > 0 && *(t = *argv) == '-'; argc--, argv++)
    {
      switch (*++t)
	{
	case 'b':
	  option.blkfile = *++t ? t : (argc--, *++argv);
	  break;
	case 'c':
	  option.capson = *++t != '-';
	  break;
	case 'd':
	  option.binfile = *++t ? t : (argc--, *++argv);
	  break;
	case 'D':
	  option.debug = *++t != '-';
	  break;
	case 'e':
	  option.editor = *++t ? t : (argc--, *++argv);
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
	case 'p':
	  option.flt_stack_size = atoi (++t);
	  break;
	case 'q':
	  if (!lic && !war)
	    option.quiet = *++t != '-';
	  break;
	case 'r':
	  option.ret_stack_size = atoi (++t);
	  break;
	case 's':
	  option.stack_size = atoi (++t);
	  break;
	case 't':
	  if (sscanf (t, "t%dx%d", &option.cols, &option.rows) != 2)
	    option.cols = TEXT_COLS,
	    option.rows = TEXT_ROWS;
	  break;
	case 'v':
	  option.verbose = *++t != '-';
	  break;
	case 'I':
	  if (*++t == '\0')
	    t = *++argv, --argc;
	  strcat (option.incpaths, ":");
	  strcat (option.incpaths, t);
	  strcat (option.blkpaths, ":");
	  strcat (option.blkpaths, t);
	  break;
	case 'L':
	  lic = 1;
	  option.quiet = 0;
	  break;
	case 'W':
	  war = 1;
	  option.quiet = 0;
	  break;
	}
    }
  if (argc)
    option.incfile = *argv;
  install_signal_handlers ();
  if (!option.quiet)
    {
      outs (version_string);
      outs (copyright_string);
      if (!lic || !war)
	outs (" Please enter LICENSE and WARRANTY.");
      if (lic) outs (license_string);
      if (war) outs (warranty_string);
      outs ("\n\nTo quit say BYE.\n\nHi there, enjoy Forth!\n");
    }
  if (isatty (0))
    {
      if (prepare_terminal ())
	{
	  interactive_terminal ();
	  atexit (system_terminal);
	  option.noterm = 0;
	  option.stdio = 0;
	}
      else
	{
	  fputs ("[unknown terminal!]\n", stderr);
	  option.noterm = 1;
	  option.stdio = 0;
	}
    }
  else
    {
      option.noterm = 1;
      option.stdio = 1;
    }
  if (rows == 0) rows = option.rows;
  if (cols == 0) cols = option.cols;
  t = (char *)getmem ((size_t)option.total_size);
  allocate (t, option.total_size);
  cold ();
  do_abort ();
  return 0;
}
