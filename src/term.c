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
 * term.c ---	basic terminal I/O using termcap
 * (duz 09May93)
 */

#include "sysdep.h"

#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <signal.h>

#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#if defined (LACKS_TERMIOS) || defined (EMX)
#include <sys/termio.h>
#else
#include <termios.h>
#endif

#if defined (LACKS_TERMCAP) || defined (ULTRIX) || defined(EMX)
#include "termcap.h"		/* our private replacement version */
#else
#include <termcap.h>
#endif

#include "macros.h"
#include "const.h"
#include "syserr.h"
#include "term.h"


#ifdef LACKS_TERMIOS

typedef struct termio tmode;
#define set_tmode(F,M) ioctl (F, TCSETAW, M)
#define get_tmode(F,M) ioctl (F, TCGETA, M)

#if !defined (EMX)
#define	VMIN	4
#define	VTIME	5
#define	VINTR	0
#define	VQUIT	1
#endif
#define	VSUSP	3		/* I assume in old systems these are */
#define VSTART	3		/* not available. */
#define VSTOP	3		/* Using 3 does no harm (means kill) */

#else

typedef struct termios tmode;
#define set_tmode(F,M) tcsetattr (F, TCSAFLUSH, M)
#define get_tmode(F,M) tcgetattr (F, M)

#endif

/*****************************************************************************/
/* initialization for usage of screen package				     */
/*****************************************************************************/

int rows, cols;			/* size of text screen */
int row, col;			/* position of curser as tracked */

int xmax, ymax;			/* size of graphics window in pixels */

/* 1. prepare for termcap usage */

enum				/* these constants serve as indices */
{				/* to the vectors below. Same order! */
  k1, k2, k3, k4, k5, k6, k7, k8, k9, k0,
  kl, kr, ku, kd,
  kh, kH, kN, kP,		/* keys must be in the same order */
  kb, kD, kM, kI,		/* as the enum ekey_code in term.h */
  kA, kE, kL, kC,
  MAX_KEY = kC,			/* mark the last key sequence */

  cm, ho,
  bc, le, nd, up, dO,
  cl, cd, ce, bl,
  dc, dl,
  sf, sr,
  so, se,
  md, mr, mb, me,
  us, ue,
  vb
};

static char			/* strings for interrogations */
tccode [][3] =			/* to termcap data base */
{				/* same oder as enum above!! */
  "k1", "k2", "k3", "k4", "k5", "k6", "k7", "k8", "k9", "k0",
  "kl", "kr", "ku", "kd", "kh", "kH", "kN", "kP",
  "kb", "kD", "kM", "kI", "kA", "kE", "kL", "kC",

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
*tcstring [DIM (tccode)],	/* interrogated strings */
*tc2ws [MAX_KEY + 1] =		/* replacement strings for those key codes */
{				/* wordstar-like version for block editor */
  "\013L",			/* F1 -> ^KL i.e. interpret this line */
  "\013D",			/* F2 -> ^KD i.e. stamp screen */
  "\013U",			/* F3 -> ^KU i.e. use other block file */
  NULL,
  "\013X",			/* F5 -> ^KX i.e. push line */
  "\013E",			/* F6 -> ^KE i.e. pop line */
  "\013Y",			/* F7 -> ^KY i.e. push and delete line */
  "\013W",			/* F8 -> ^KW i.e. pop and insert line */
  "\013B",			/* F9 -> ^KB i.e. load this block */
  "",				/* F10 -> ^U i.e. quit editor */

  "\023", "\004", "\005", "\030",
  "\021S", "\021D", "\003", "\022",
  "\008", "\007", "\026", "\026",
  "\016", "\021Y","\031", "\021Z"
},
*tc2ekey [MAX_KEY + 1] =	/* version for EKEY */
{
  "\000", "\001", "\002", "\003", "\004",
  "\005", "\006", "\007", "\010", "\011",

  "\020", "\021", "\022", "\023", "\024", "\025", "\026", "\027",
  "\030", "\031", "\032", "\033", "\034", "\035", "\036", "\037",
};

static int
query_termcap (void)
{
  int i;
  char *ttype = getenv ("TERM"),
       *tcbuf,			/* for tgetstr() */
       *tctop;

#ifndef LACKS_TERMCAP
  char tcent [2048], *pc;
  tmode t;

  if (ttype == NULL || tgetent (tcent, ttype) <= 0)
    return 0;
  tctop = tcbuf = (char *)malloc (strlen (tcent));
  pc = tgetstr ("pc", &tctop);
  if (pc != NULL)
    PC = *pc, tctop = tcbuf;
  else
    PC = 0;
  get_tmode (0, &t);
  ospeed = t.c_cflag & CBAUD;
#else
  if (ttype == NULL || tgetent (NULL, ttype) <= 0)
    return 0;
  tctop = tcbuf = (char *)malloc (2048);
#endif

  rows = tgetnum ("li");
  cols = tgetnum ("co");
  /* read all termcap strings we need: */
  for (i = 0; i < DIM (tccode); i++)
    tcstring [i] = tgetstr (tccode [i], &tctop);
  /* these are defined inside the termcap-library for use by tgoto(): */
  BC = tcstring [bc];
  UP = tcstring [up];
  /* don't remap the backspace key if it sends backspace: */
  if (tcstring [kb] && strcmp (tcstring [kb], "\b") == 0)
    tcstring [kb] = NULL;
  return 1;
}

void
show_tc_strings (void)
{
  int i;
  char *p;

  for (i = 0; i < DIM (tccode); i++)
    {
      cprintf ("\n\"%s\"=", tccode [i]);
      if (NULL != (p = tcstring [i]))
	while (*p)
	  cputc_printable (*p++);
      else
	cputs ("undefined");
    }
}


/* 2. input mode setting, line control and non-blocking io */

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

#define	C_IFLAGS_OFF	(ICRNL | IGNBRK | IGNCR | INLCR | \
			 ISTRIP | IXOFF | IXON)
#define C_IFLAGS_ON	(BRKINT)
#define C_OFLAGS_OFF	(0)
#define C_OFLAGS_ON	(0)
#ifdef EMX
#define C_LFLAGS_OFF	(ECHO | ICANON | IDEFAULT)
#else
#define C_LFLAGS_OFF	(ECHO | ICANON)
#endif
#define C_LFLAGS_ON	(ISIG)

static tmode saved_tmode;	/* state prior to initialization */
static tmode intra_tmode;	/* changed state used inside this system */
static int saved_fcntl [3];

static void
init_tmode (void)
{
  tmode t;

  get_tmode (0, &t);
  saved_tmode = t;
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
  intra_tmode = t;
}

int
set_interrupt_key (char ch)
/* if ch != 0 enables SIGINT on key ch, else disables SIGINT */
/* returns old break key */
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

#ifdef TIOCGWINSZ		/* handle change of win size if available */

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

void				/* set the terminal to interactive */
interactive_terminal (void)
{
  if (!isatty (0))
    return;
  set_tmode (0, &intra_tmode);
  no_waitchar (0);
}

void				/* resets terminal state to */
system_terminal (void)		/* as it was before */
{
  int fd;

  if (!isatty (0))
    return;
  set_tmode (0, &saved_tmode);
  for (fd = 0; fd < 3; fd++)
    fcntl (fd, F_SETFL, saved_fcntl [fd]);
}

int				/* prepares usage of all other functions. */
prepare_terminal (void)		/* call only once at startup */
{
  int fd;

  if (!isatty (0))		/* no terminal? */
    return 0;
  for (fd = 0; fd < 3; fd++)
    saved_fcntl [fd] = fcntl (fd, F_GETFL, 0);
  init_tmode ();
  if (!query_termcap ())
    return 0;
  winchg_hdl (SIGWINCH);
  return 1;
}


/*===========================================================================*/
/* input from keyboard:							     */
/*===========================================================================*/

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
 * Checks if a character is available in the standard input. Saves it in ch.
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


/*
 * map function and cursor keys to wordstar key sequences or to EKEY codes:
 */

static unsigned char
	keybuf [8],
	*keyptr = NULL;

static int
get_remap_key (unsigned char *tcreplace [])
{
  int i, n, m;

  if (keyptr)
    if (*keyptr == '\0')
      keyptr = NULL;
    else
      return *keyptr++;
  n = 0;
  for (;;)
    {
      keybuf [n++] = getch ();
      m = -1;
      for (i = m; ++i <= MAX_KEY; )
	{
	  if (!tcstring [i] || !tcreplace [i])
	    continue;
	  if (memcmp (keybuf, tcstring [i], n) == 0)
	    if (tcstring [i][n] == '\0')
	      {
		keyptr = tcreplace [i];
		return *keyptr++ | 0x100;
	      }
	    else
	      m = i;
	}
      if (m < 0)
	{
	  keybuf [n] = '\0';
	  keyptr = keybuf;
	  return *keyptr++;
	}
    }
}

int
getekey (void)
{
  return get_remap_key ((unsigned char **)tc2ekey);
}

int
getwskey (void)
{
  return get_remap_key ((unsigned char **)tc2ws) & ~0x100;
}

int
getckey (void)
{
  char c = getwskey ();
  return c < ' ' ? c + '@'
		 : toupper (c);
}

int
caps_key (int key)
{
  if (key >= 0x100)
    return key;
  if (islower (key))
    return toupper (key);
  if (isupper (key))
    return tolower (key);
  return key;
}


/*===========================================================================*/
/* Output to screen, control with termcap:				     */
/*===========================================================================*/

static int			/* put control character to screen */
ct_putc (int c)			/* not updating cursor position */
{
  return putchar (c);		/* putchar() is a macro, we need a */
}				/* function for tputs() */

static void
ct_puts (int code, int n)	/* issue termcap string to terminal */
{
  if (!tcstring [code])		/* no harm if feature not available */
    return;
  tputs (tcstring [code], n, ct_putc);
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

#ifdef LINUX

static int
printable (int c)
{
  return isprint (c)
    || c == 'Ä' || c == 'Ö' || c == 'Ü'
    || c == 'ä' || c == 'ö' || c == 'ü' || c == 'ß'
    || c == 'á' || c == 'é' || c == 'í' || c == 'ó' || c == 'ú'
    || c == 'à' || c == 'è' || c == 'ì' || c == 'ò' || c == 'ù'
    || c == 'â' || c == 'ê' || c == 'î' || c == 'ô' || c == 'û'
    || c == 'É';
}

#else

#define printable(C)	isprint (c)

#endif

void				/* write character to screen */
cputc_printable (char c)	/* ensure visible result */
{
  if (printable (c))
    cputc (c);
  else
    {
      standout_on ();
      cputc ((unsigned char)c < ' ' ? c + '@' : '?');
      standout_off ();
    }
}

void
cputs (char *s)
{
  while (*s)
    _cputc (*s++);
  fflush (stdout);
}

void
cprintf (char *fmt, ...)
{
  char buf [0x200];
  va_list p;

  va_start (p, fmt);
  vsprintf (buf, fmt, p);
  cputs (buf);
  va_end (p);
}

void
gotoxy (int x, int y)
{
  col = x;
  row = y;
  tputs (tgoto (tcstring [cm], x, y), 1, ct_putc);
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
