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
 * main.c ---	Process command line, get memory and start up.
 * (duz 15Jul93)
 */

#include "sysdep.h"

#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <signal.h>

#include "term.h"
#include "lined.h"
#include "forth.h"
#include "support.h"


/*****************************************************************************/
/* physical instances of global system variables:			     */
/*****************************************************************************/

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

int _argc;			/* exported command line options */
char **_argv;

/*****************************************************************************/
/* Analyze command line options:					     */
/*****************************************************************************/

struct options option =		/* initialized with defaults */
{
  CAPS_ON,			/* caps_on */
  LOWER_CASE_ON,		/* lower_case_on */
  1,				/* lowcfn */
  0,				/* license */
  0,				/* warranty */
  0,				/* quiet */
  0,				/* verbose */
  0,				/* stdio */
  0,				/* debug */

  TEXT_COLS,			/* cols */
  TEXT_ROWS,			/* rows */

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
  MAX_FILES,			/* max_files */
  NULL,				/* save_dict */
  NULL,				/* load_dict */
  PFERC_FILE,			/* pferc_file */
  DEFAULT_BLKFILE,		/* block_file */
  NULL,				/* include_file */
  INC_PATHS,			/* incpath */
  INC_EXTENSIONS,		/* incext */
  BLK_PATHS,			/* blkpath */
  BLK_EXTENSIONS,		/* blkext */
  EDITOR_IS			/* preferred text file editor */
};

static void
howto (void)
{
  fprintf (stderr, "%s\n%s\n"
	   "Usage: %s [-bcdefhklrsv] [file]\n"
	   "  -b FILE"	"\tuse FILE as block device\n"
	   "  -c\t"	"\tturn on CAPS lock [%s]\n"
	   "  -D FILE"	"\tbuild dictionary image and exit\n"
	   "  -d FILE"	"\treload dictionary image from FILE\n"
	   "  -e NAME"	"\tNAME of preferred ASCII text editor [%s]\n"
	   "  -fN\t"	"\tmaximum N simultaneously open files [%lu]\n"
	   "  -h\t"	"\tdisplay this message and exit\n"
	   "  -k SIZE"	"\tSIZE of system in KBytes [%luK]\n"
	   "  -l\t"	"\tallow input of lower case words [%s]\n"
	   "  -L\t"	"\tdisplay license\n"
	   "  -p SIZE"	"\tSIZE of floating point stack in items [%lu]\n"
	   "  -q\t"	"\tsuppress signon message\n"
	   "  -r SIZE"	"\tSIZE of return stack in cells [%lu]\n"
	   "  -s SIZE"	"\tSIZE of stack in cells [%lu]\n"
	   "  -t CxR"	"\ttext screen has C [%d] columns and R [%d] rows\n"
	   "  -v\t"	"\tverbose\n"
	   "  -W\t"	"\tdisplay warranty. Of course: Absolutely none.\n"
	   "Turn option off by appending \"-\" to the letter.\n"
	   "The given file is loaded initially.\n\n",
	   version_string, copyright_string,
	   _argv [0],
	   option.caps_on ? "ON" : "OFF",
	   option.editor,
	   (unsigned long)option.max_files,
	   (unsigned long)option.total_size >> 10,
	   option.lower_case_on ? "ON" : "OFF",
	   (unsigned long)option.flt_stack_size,
	   (unsigned long)option.ret_stack_size,
	   (unsigned long)option.stack_size,
	   option.cols, option.rows);
  exit (1);
}

static void
get_options (int argc, char *argv [])
{
  char env_opt [0x400];		/* options from environment variable */
  int i, optc, flag;		/* count of all options */
  char *optv [100];		/* values of all options */
  char opt, *t, *val;

  /*
   * merge options from environment variable with those from command line:
   */
  optc = 0;
  if ((t = getenv ("PFEOPTIONS")) != NULL)
    {
      strcpy (env_opt, t);
      t = strtok (env_opt, " ");
      do
	{
	  optv [optc++] = t;
	  t = strtok (NULL, " ");
	}
      while (t);
    }
  for (i = 1; i < argc; i++)
    optv [optc++] = argv [i];

  /* get special options from other environment variables: */
  if ((t = getenv ("PFEINCLUDE")) != NULL)
    strcpy (option.incpaths, t),
    strcpy (option.blkpaths, t);

  /*
   * process options:
   */
  for (i = 0; i < optc; i++)
    {
      t = optv [i];
      if (*t != '-')
	break;
      opt = *++t;
      /*
       * Simple flag options can be -x or -x- to turn them off:
       */
      flag = t [1] != '-';
      switch (opt)
	{
	case 'c': option.caps_on = flag;	continue;
	case 'l': option.lower_case_on = flag;	continue;
	case 'L': option.license = flag;	continue;
	case 'W': option.warranty = flag;	continue;
	case 'q': option.quiet = flag;		continue;
	case 'v': option.verbose = flag;	continue;
	case 'B': option.debug = flag;		continue;
	}
      /*
       * Other options have values either following immediately after
       * the option letter or as next command line argument:
       */
      if (*++t)
	val = t;
      else
	if (i == optc - 1)
	  val = NULL;
	else
	  val = optv [++i];
      switch (opt)
	{
	default:
	case 'h': howto ();				continue;
	case 'b': option.block_file = val;		continue;
	case 'D': option.save_dict = val;		continue;
	case 'd': option.load_dict = val;		continue;
	case 'e': option.editor = val;			continue;
	case 'k': option.total_size = atoi (val) << 10;	continue;
	case 'p': option.flt_stack_size = atoi (val);	continue;
	case 'r': option.ret_stack_size = atoi (val);	continue;
	case 's': option.stack_size = atoi (val);	continue;
	case 'f':
	  option.max_files = atoi (val);
	  if (option.max_files < 4)
	    option.max_files = 4;
	  continue;
	case 't':
	  if (sscanf (val, "%dx%d", &option.cols, &option.rows) != 2)
	    option.cols = TEXT_COLS,
	    option.rows = TEXT_ROWS;
	  continue;
	case 'I':
	  t = option.incpaths + strlen (option.incpaths);
	  *t++ = PATH_DELIMITER;
	  strcpy (t, val);
	  t = option.blkpaths + strlen (option.incpaths);
	  *t++ = PATH_DELIMITER;
	  strcpy (t, val);
	  continue;
	}
    }
  if (i < optc)
    option.include_file = optv [i];
}


/*****************************************************************************/
/* Initialize memory map:						     */
/*****************************************************************************/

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
  accept_lined.caps = option.caps_on != 0;
}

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
  membot.dict = (Byte *)p;
  memtop.dict = (Byte *)q;
  memsiz.dict = (char *)q - (char *)p;
  init_accept_lined ();
}


/*****************************************************************************/
/* Handle signals and fatal errors:					     */
/*****************************************************************************/

/* simple error handling for fatal errors */

void
fatal (char *msg, ...)
{
  char buf [128];
  va_list p;

  va_start (p, msg);
  vsprintf (buf, msg, p);
  fprintf (stderr, "\n%s: %s (fatal)\n", (char *)_argv [0], buf);
  exit (2);
}


/* signal support */

void (*dflt_sig_hdl [NSIG]) (int sig);
CFA forth_sig_hdl [NSIG] = { NULL };

static char *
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

static void
graceful_exit (int sig)
{
  if ((unsigned)sig <= 17)
    fprintf (stderr, "\n\n%s.\n", sigmsg (sig));
  else
    fprintf (stderr, "\n\nSignal %d received, terminated.\n", sig);
  exit (1);
}

static void			/* Signal handler that leads to */
throw_on_sig (int sig)		/* a throw. Gets installed for all signals */
{				/* you can recover from in your system. */
  char *s;

#ifdef EMX
  signal (sig, SIG_ACK);	/* EMX: acknowledge signal */
#else
  signal (sig, throw_on_sig);	/* other systems: reinstall handler */
#endif
  switch (sig)
    {
    default:
      s = sigmsg (sig);
      throw (-2, s, strlen (s));
#ifdef SIGSEGV
    case SIGSEGV: throw (THROW_INVALID_MEMORY);
#endif
#ifdef SIGBUS
    case SIGBUS: throw (THROW_ADDRESS_ALIGNMENT);
#endif
#ifdef SIGBREAK
    case SIGBREAK:
#endif
#ifdef SIGINT
    case SIGINT: throw (THROW_USER_INTERRUPT);
#endif
#ifdef SIGFPE
    case SIGFPE: throw (THROW_FLOATING_POINT);
#endif
    }
}

static void
forth_on_sig (int sig)
{
  signal (sig, dflt_sig_hdl [sig]);
  run_forth (forth_sig_hdl [sig]);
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
  static Byte sigs_to_ignore [] = { SIGS_TO_IGNORE };
  static Byte sigs_to_abort [] = { SIGS_TO_ABORT };
  static Byte sigs_to_quit [] = { SIGS_TO_QUIT };
  int i;

  for (i = 0; i < NSIG; i++)
    dflt_sig_hdl [i] = SIG_DFL;

  for (i = 0; i < DIM (sigs_to_ignore); i++)
    if (sigs_to_ignore [i])
      dflt_sig_hdl [sigs_to_ignore [i]] = SIG_IGN;

  for (i = 0; i < DIM (sigs_to_abort); i++)
    dflt_sig_hdl [sigs_to_abort [i]] = throw_on_sig;

  for (i = 0; i < DIM (sigs_to_quit); i++)
    dflt_sig_hdl [sigs_to_quit [i]] = graceful_exit;

#ifdef _POSIX_JOB_CONTROL
  dflt_sig_hdl [SIGCONT] = sigcont_hdl;
  dflt_sig_hdl [SIGTSTP] = sigtstp_hdl;
#endif

  for (i = 0; i < NSIG; i++)
    if (dflt_sig_hdl [i] != SIG_DFL)
      signal (i, dflt_sig_hdl [i]);
}

CFA
forth_signal (int sig, CFA xt)
/*
 * xt != NULL: install forth word as signal handler for signal
 * xt == NULL: install pfe default signal handler for signal
 */
{
  CFA old = forth_sig_hdl [sig];
  if (xt)
    {
      forth_sig_hdl [sig] = xt;
      signal (sig, forth_on_sig);
    }
  else
    {
      forth_sig_hdl [sig] = NULL;
      signal (sig, dflt_sig_hdl [sig]);
    }
  return old;
}


/*****************************************************************************/
/* Here's main()							     */
/*****************************************************************************/

int
main (int argc, char *argv [])
{
  _argc = argc;			/* pass arguments to Forth words */
  _argv = argv;			/* ARGC and ARGV in misc.c */

  if (setjmp (abort_dest) ||
      setjmp (quit_dest))
    fatal ("Error setting up");

  get_options (argc, argv);
  additional_initializations ();
  install_signal_handlers ();
  if (!isatty (0))
    option.stdio = 1;
  else
    {
      option.stdio = 0;
      if (!prepare_terminal () && !option.quiet)
	fputs ("[unknown terminal, assuming vt100]\n", stderr);
      interactive_terminal ();
      atexit (system_terminal);
    }
  if (!option.quiet)
    {
      outs (version_string);
      outs (copyright_string);
      if (!option.license || !option.warranty)
	outs (" Please enter LICENSE and WARRANTY.");
      if (option.license)  outs (license_string);
      if (option.warranty) outs (warranty_string);
      outs ("\n\nTo quit say BYE.\n\nHi there, enjoy Forth!\n");
    }
  if (rows == 0) rows = option.rows;
  if (cols == 0) cols = option.cols;
  allocate ((char *)getmem ((size_t)option.total_size),
	    option.total_size);

  initialize_system ();

  /* If a dictionary image was built and saved, quit now: */
  if (option.save_dict)
    return 0;

  /* If running in a pipe, process commands from stdin: */
  if (option.stdio)
    {
      include_file (sys.stdIn);
      return 0;
    }
  /* If it's a turnkey-application, start it: */
  if (APPLICATION)
    {
      run_forth (APPLICATION);
      return 0;
    }
  if (option.verbose)
    dot_memory_();
  do_abort ();
  return 0;
}
