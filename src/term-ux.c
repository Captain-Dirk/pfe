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
 * This file is version 0.9.2 of 25-Feb-94
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * term-ux.c ---	Terminal driver for UNIX-like systems
 *			using termcap or terminfo/curses.
 *
 * Refer to this file as an example of how to write such a driver, though
 * other drivers for non-portable operating systems should be much simpler.
 * E.g. on an IBM-PC you could do everything here with a few INT-10h calls.
 *
 * (duz 24Feb94)
 */

#include <stdlib.h>		/* getenv() */
#include <sys/errno.h>		/* EINTR */

#include "sysdep.h"		/* constants defining what's available */
#include "const.h"		/* INTR_KEY etc. */
#include "macros.h"		/* DIM */
#include "support.h"		/* outf() */
#include "term.h"		/* what's all is about */

/* exported variables */
Byte *rawkey_string [NO_OF_KEYS]; /* what function keys send */

/*****************************************************************************/
/* Initialization for usage of screen package.				     */
/*****************************************************************************/

/*
 * All this stuff isn't neccessary or very easy on non unix-like machines.
 * It implements the three required functions:
 *
 *	- prepare_terminal()		called once at startup
 *	- interactive_terminal()	called to set up the terminal for pfe
 *	- system_terminal()		called to reset the terminal on exit
 *
 * The first problem is to get information about the connected terminal.
 * UNIX employs a database file called termcap or (in newer versions)
 * terminfo, where informations on the actually used terminal are stored.
 * Before we begin we must get these informations out of that data base.
 * Fortunately the newer terminfo/curses libraries emulate enough of
 * the termcap method that I could mostly ignore the difference.
 */

#if defined (LACKS_TERMCAP) || defined (ULTRIX)
#include "termcap.h"		/* our private replacement version */
#else
#include <termcap.h>
#endif

enum				/* These constants serve as indices */
{				/* to the vectors below. Same order! */
  cm, ho,
  bc, le, nd, up, dO,		/* Terminal features are encoded */
  cl, cd, ce, bl,		/* by such two-letter codes in termcap.	*/
  dc, dl,
  sf, sr,			/* I use the same codes as indices here */
  so, se,			/* to refer to the features. */
  md, mr, mb, me,		/* This is meaningless outside this file. */
  us, ue,
  vb
};

static char			/* Strings to query the termcap data base, */
tcctlcode [][3] =		/* control strings same oder as enum above! */
{
  "cm", "ho",
  "bc", "le", "nd", "up", "do",
  "cl", "cd", "ce", "bl",
  "dc", "dl",
  "sf", "sr",
  "so", "se",
  "md", "mr", "mb", "me",
  "us", "ue",
  "vb"
},
*control_string [DIM (tcctlcode)]; /* results are stored here */

static char
tckeycode [NO_OF_KEYS][3] =	/* Strings to query the termcap data base, */
{
  "k1", "k2", "k3", "k4", "k5",	/* keys in same order as enum keycode */
  "k6", "k7", "k8", "k9", "k0",	/* from term.h */
  "kl", "kr", "ku", "kd",	/* result is just what has to be exported */
  "kh", "kH", "kN", "kP",	/* via variable rawkey_string */
  "kb", "kD", "kM", "kI",
  "kA", "kE", "kL", "kC",
};

static int
query_termcap (void)
/*
 * Get the strings needed out of termcap/terminfo.
 * Store them for later use in control_string[] and rawkey_string[].
 */
{
  int i;
  char	*ttype = getenv ("TERM"),
	*tcbuf,			/* for tgetstr() */
	*tctop;

#ifndef LACKS_TERMCAP		/* real termcap needs a little more */
  char tcent [2048], *pc;	/* preliminary voodoo */

  if (ttype == NULL || tgetent (tcent, ttype) <= 0)
    return 0;
  tctop = tcbuf = (char *)malloc (strlen (tcent));
  pc = tgetstr ("pc", &tctop);
  if (pc != NULL)
    PC = *pc, tctop = tcbuf;
  else
    PC = 0;
#else				/* curses' termcap emulation doesn't truely */
				/* emulate all that voodoo */
  if (ttype == NULL || tgetent (NULL, ttype) <= 0)
    return 0;
  tctop = tcbuf = (char *)malloc (2048);
#endif

  rows = tgetnum ("li");
  cols = tgetnum ("co");
  /* read all termcap strings we need: */
  for (i = 0; i < DIM (tcctlcode); i++)
    control_string [i] = tgetstr (tcctlcode [i], &tctop);
  for (i = 0; i < NO_OF_KEYS; i++)
    rawkey_string [i] = (Byte *)tgetstr (tckeycode [i], &tctop);
  /* these are defined inside the termcap-library for use by tgoto(): */
  BC = control_string [bc];
  UP = control_string [up];

  /* don't remap the backspace key if it sends backspace: */
#define kb (EKEY_kb - EKEY_k1)
  if (rawkey_string [kb] && strcmp ((char *)rawkey_string [kb], "\b") == 0)
    rawkey_string [kb] = NULL;
#undef kb

  return 1;
}

void
show_control_strings (void)
/* for your information why screen manipulation doesn't work :-) */
{
  int i;
  char *p;

  for (i = 0; i < DIM (tcctlcode); i++)
    {
      outf ("\n\"%s\"=", tcctlcode [i]);
      if ((p = control_string [i]))
	while (*p)
	  cputc_printable (*p++);
      else
	cputs ("undefined");
    }
}

void
show_rawkey_strings (void)
/* for your information why function keys don't work :-) */
{
  int i;
  Byte *p;

  for (i = 0; i < NO_OF_KEYS; i++)
    {
      outf ("\n\"%s\"=", tckeycode [i]);
      if ((p = rawkey_string [i]))
	while (*p)
	  cputc_printable (*p++);
      else
	cputs ("undefined");
    }
}


/*
 * The second problem is that console i/o is done via the file system.
 * It takes a little hacking to get an interactive flavour from this
 * arrangement. The kind of hacking changes rapidly while Unix evolves.
 * The hacking is addressed at two instances:
 *    - UNIX file system. fcntl() calls on the standard input are used
 *	to prevent it from waiting for a pressed key when we only want
 *	to detect if a key is pressed.
 *    - terminal device driver. It must be configured to pass keys
 *	immediately instead of assembling it to lines, to pass through
 *	all keys and not interpret some of them or at least interpret
 *	those keys we need in a way we want... The means to do this
 *	vary from ioctl() through tc?etattr using confusingly similar
 *	but different parameters in variing structures... Ah forget it!
 * All what's changed must be carefully restored on exit otherwise
 * the terminal won't work any more.
 */

#include <fcntl.h>		/* fcntl() */
#include <sys/ioctl.h>		/* ioctl() at least for TIOCGWINSZ */

#if defined (LACKS_TERMIOS)

#include <sys/termio.h>

typedef struct termio tmode;
#define set_tmode(F,M) ioctl (F, TCSETAW, M)
#define get_tmode(F,M) ioctl (F, TCGETA, M)

#define	VINTR	0
#define	VQUIT	1
#define	VMIN	4
#define	VTIME	5
#define	VSUSP	3		/* I assume in old systems these are */
#define VSTART	3		/* not available. */
#define VSTOP	3		/* Using 3 does no harm (means kill) */

#else

#include <termios.h>

typedef struct termios tmode;
#define set_tmode(F,M) tcsetattr (F, TCSAFLUSH, M)
#define get_tmode(F,M) tcgetattr (F, M)

#endif

#define	C_IFLAGS_OFF	(ICRNL | IGNBRK | IGNCR | INLCR | \
			 ISTRIP | IXOFF | IXON)
#define C_IFLAGS_ON	(BRKINT)
#define C_OFLAGS_OFF	(0)
#define C_OFLAGS_ON	(0)
#define C_LFLAGS_OFF	(ECHO | ICANON)
#define C_LFLAGS_ON	(ISIG)

static tmode system_tmode;	/* state prior to our changes */
static int saved_fcntl [3];

static void			/* set file associated with fd to */
waitchar (int fd)		/* "wait for character" */
{
  int flags;

  flags = fcntl (fd, F_GETFL, 0);
  fcntl (fd, F_SETFL, flags & ~O_NDELAY);
}

static void			/* set file associated with fd to */
no_waitchar (int fd)		/* "don't wait for character" */
{
  int flags;

  flags = fcntl (fd, F_GETFL, 0);
  fcntl (fd, F_SETFL, flags | O_NDELAY);
}

int
set_interrupt_key (char ch)
/*
 * If ch != 0 enables SIGINT on key ch, else disables SIGINT
 * returns old break key.
 * Porting this function might be hard. It isn't neccessary though.
 * This is needed only by the block editor: What's usually the break key
 * means exit to the block editor. If you have no break key or you have
 * it somewhere else than ^U, just #define this to nothing in term.h.
 */
{
  tmode t;
  char old;

  if (!isatty (0))
    return -1;
  get_tmode (0, &t);
  if (ch)
    t.c_iflag |= BRKINT;
  else
    t.c_iflag &= ~BRKINT;
  old = t.c_cc [VINTR];
  t.c_cc [VINTR] = ch;
  set_tmode (0, &t);
  return old;
}

void				/* set the terminal to interactive */
interactive_terminal (void)
{
  tmode t = system_tmode;

  if (!isatty (0))
    return;
  t.c_iflag &= ~C_IFLAGS_OFF; t.c_iflag |= C_IFLAGS_ON;
  t.c_oflag &= ~C_OFLAGS_OFF; t.c_oflag |= C_OFLAGS_ON;
  t.c_lflag &= ~C_LFLAGS_OFF; t.c_lflag |= C_LFLAGS_ON;
  t.c_cc [VMIN] = 1;
  t.c_cc [VTIME] = 0;
  t.c_cc [VINTR] = INTR_KEY;
  t.c_cc [VQUIT] = QUIT_KEY;
  t.c_cc [VSUSP] = SUSP_KEY;
  t.c_cc [VSTART] = '\xFF';
  t.c_cc [VSTOP] = '\xFF';
  set_tmode (0, &t);
  no_waitchar (0);
}

void				/* resets terminal state to */
system_terminal (void)		/* as it was before */
{
  int fd;

  if (!isatty (0))
    return;
  set_tmode (0, &system_tmode);
  for (fd = 0; fd < 3; fd++)
    fcntl (fd, F_SETFL, saved_fcntl [fd]);
}

#ifdef TIOCGWINSZ		/* handle change of win size if available */

#include <signal.h>		/* SIGWINCH */
#include "syserr.h"		/* Signal() */

static void
winchg_hdl (int sig)
{
  struct winsize size;

  if (ioctl (1, TIOCGWINSZ, (char *)&size) >= 0)
    {
      Signal (sig, winchg_hdl);
      rows = size.ws_row;
      cols = size.ws_col;
      xmax = size.ws_xpixel;
      ymax = size.ws_ypixel;
    }
}

#else

#define winchg_hdl(SIG)

#endif

int				/* prepares usage of all other functions. */
prepare_terminal (void)		/* call only once at startup */
{
  int fd;

  if (!isatty (0))		/* no terminal? */
    return 0;

  /* save state before all changes */
  for (fd = 0; fd < 3; fd++)
    saved_fcntl [fd] = fcntl (fd, F_GETFL, 0);
  get_tmode (0, &system_tmode);

  /* initialize termcap-stuff */
  if (!query_termcap ())
    return 0;
#ifndef LACKS_TERMCAP
  ospeed = system_tmode.c_cflag & CBAUD;
#endif

  /* install signal handler to detect change of window size: */
  winchg_hdl (SIGWINCH);
  return 1;
}


/*****************************************************************************/
/* Input from keyboard.							     */
/*****************************************************************************/

/*
 * Having hacked the terminal driver and the standard input in the appropiate
 * modes all we have to do is read one character from standard input to get
 * a key.
 * The only problem is: we can't detect if a key is available without reading
 * it. So we have to store it in case this happens.
 */

#define NOCH ((unsigned short)0xABCD)
				/* encodes 'no character available' */

static unsigned short		/* the next character when read by */
	nxch = NOCH;		/* keypressed () */

static int
nextch (void)
/*
 * Read a single character from standard input.
 */
{
  unsigned char c = 0;
  int err;

  if (nxch != NOCH)
    {
      c = (unsigned char)nxch;
      nxch = NOCH;
    }
  else
    {
      waitchar (0);
      err = read (0, &c, 1);
      no_waitchar (0);
      if (err == -1)
	return -1;
    }
  return c;
}

int
keypressed (void)
/*
 * Checks if a character is available in the standard input. Saves it in nxch.
 * Returns: 1 if char available, 0 if not
 */
{
  unsigned char c;		/* place to read the character */

  if (nxch != NOCH)
    return 1;			/* char from previos keypressed() */
  if (read (0, &c, 1) != 1)
    return 0;
  nxch = c;
  return 1;
}

int
getch (void)
{
  int c;

  do c = nextch ();
  while (c == -1 && errno == EINTR);
  return c;
}


/*****************************************************************************/
/* Output to screen, control with termcap:				     */
/*****************************************************************************/

static int row, col;		/* position of curser as tracked */

static int			/* put control character to screen */
ct_putc (int c)			/* not updating cursor position */
{
  return putchar (c);		/* putchar() is a macro, we need a */
}				/* function for tputs() */

static void
ct_puts (int code, int n)	/* issue termcap string to terminal */
{
  if (!control_string [code])	/* no harm if feature not available */
    return;
  tputs (control_string [code], n, ct_putc);
  fflush (stdout);
}

void				/* output character and */
_cputc (int c)			/* trace the cursor position */
{
  putchar (c);
  switch (c)
    {
    case '\a':
      break;
    case '\b':
      if (col > 0)
	col--;
      break;
    case '\r':
      col = 0;
      break;
    default:
      if (col < cols - 1)
	{
	  col++;
	  break;
	}
    case '\n':
      col = 0;
      if (row < rows - 1)
	row++;
    }
}

void				/* same as above, but make sure */
cputc (char c)			/* the character is written immediately */
{
  _cputc (c);
  fflush (stdout);
}

void
cputs (char *s)
{
  while (*s)
    _cputc (*s++);
  fflush (stdout);
}

void
gotoxy (int x, int y)
{
  col = x;
  row = y;
  tputs (tgoto (control_string [cm], x, y), 1, ct_putc);
  fflush (stdout);
}

void
wherexy (int *x, int *y)
{
  *x = col;
  *y = row;
}

void goleft (void)		{ ct_puts (le, 1); --col; }
void goright (void)		{ ct_puts (nd, 1); ++col; }
void goup (void)		{ ct_puts (up, 1); --row; }
void godown (void)		{ ct_puts (dO, 1); ++row; }

void home (void)		{ ct_puts (ho, 1); row = col = 0; }
void clrscr (void)		{ ct_puts (cl, ymax); home (); }
void clreol (void)		{ ct_puts (ce, 1); }
void clrdown (void)		{ ct_puts (cd, 1); }
void bell (void)		{ ct_puts (bl, 1); }

void standout_on (void)		{ ct_puts (so, 1); }
void standout_off (void)	{ ct_puts (se, 1); }
void bright (void)		{ ct_puts (md, 1); }
void reverse (void)		{ ct_puts (mr, 1); }
void blinking (void)		{ ct_puts (mb, 1); }
void normal (void)		{ ct_puts (me, 1); }
void underline_on (void)	{ ct_puts (us, 1); }
void underline_off (void)	{ ct_puts (ue, 1); }
