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
 * This file is version 0.8.8 of 21-Sep-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.z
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
#ifdef LACKS_TERMIOS
#include <sys/termio.h>
#else
#include <termios.h>
#endif

#ifdef LACKS_TERMCAP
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

#define	VMIN	4
#define	VTIME	5
#define	VINTR	0
#define	VQUIT	1
#define	VSUSP	3 /* there is no suspend in old systems, but 3 does no harm */

#else

typedef struct termios tmode;
#define set_tmode(F,M) tcsetattr (F, TCSAFLUSH, M)
#define get_tmode(F,M) tcgetattr (F, M)

#endif

/*****************************************************************************/
/* initialization for usage of screen package				     */
/*****************************************************************************/

int xmax, ymax;
static int xpos, ypos;		/* of curser, is tracked */

/* 1. prepare for termcap usage */

enum				/* these constants serve as indices */
{				/* to the vectors below. Same order! */
	k1, k2, k3, k4, k5, k6, k7, k8, k9, k0,
	kl, kr, ku, kd,
	kh, kH, kN, kP,		/* keys must be in the same order */
	kb, kD, kM, kI,		/* as the enum ekey_code in term.h */
	kA, kE, kL, kC,
	MAX_KEY = kC,		/* mark the last key sequence */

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
	"kl", "kr", "ku", "kd",	"kh", "kH", "kN", "kP",
	"kb", "kD", "kM", "kI",	"kA", "kE", "kL", "kC",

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
	NULL,	"\013D","\013X","\013Z","\013E",
	"\013W",NULL,	NULL,	NULL,	"",

	"\023",	"\004",	"\005",	"\030",
	"\021S","\021D","\003",	"\022",
	"\008",	"\007",	"\026",	"\026",
	"\016",	"\021Y","\031",	"\021Z"
},
*tc2ekey [MAX_KEY + 1] =	/* version for EKEY */
{
	"\000",	"\001",	"\002",	"\003",	"\004",
	"\005",	"\006",	"\007",	"\010",	"\011",

	"\020",	"\021",	"\022",	"\023",	"\024",	"\025",	"\026",	"\027",
	"\030",	"\031",	"\032",	"\033",	"\034",	"\035",	"\036",	"\037",
};

static int
query_termcap (void)
{
	char	*ttype = getenv ("TERM"),
		tcent [4096],	/* for tcgetent() */
		*tcbuf,		/* for tgetstr() */
		*tctop;
	int	i;

	if (ttype == NULL || tgetent (tcent, ttype) <= 0)
		return 0;
	tctop = tcbuf = (char *)malloc (strlen (tcent));

#ifndef LACKS_TERMCAP
{
	/* Let's assume this little neurotic stuff is needed only with true */
	/* termcap! Inquire the "padding character": */
	tmode t;
	char *pc = tgetstr ("pc", &tctop);

	if (pc != NULL)
		PC = *pc, tctop = tcbuf;
	else
		PC = 0;
	get_tmode (0, &t);
	ospeed = t.c_cflag & CBAUD;
}
#endif

	xmax = tgetnum ("co");
	ymax = tgetnum ("li");
	/* read all termcap strings we need: */
	for (i = 0; i < DIM (tccode); i++)
		tcstring [i] = tgetstr (tccode [i], &tctop);
	/* these are defined inside the termcap-library for use by tgoto(): */
	BC = tcstring [bc];
	UP = tcstring [up];
	/* don't remap the backspace key if it sends backspace: */
	if (strcmp (tcstring [kb], "\b") == 0)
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


/* 2. input mode setting, line control and non blocking io */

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

#define	C_IFLAGS	(~(INLCR | ICRNL | IUCLC | ISTRIP | IXON))
#define C_OFLAGS	(~(0))
#define C_LFLAGS	(~(ICANON | ECHO))

static tmode saved_tmode;	/* state prior to initialization */
static tmode intra_tmode;	/* changed state used inside this system */
static int saved_fcntl [3];

static void
init_tmode (void)
{
	tmode t;

	get_tmode (0, &t);
	saved_tmode = t;
	t.c_iflag &= C_IFLAGS;
	t.c_oflag &= C_OFLAGS;
	t.c_lflag &= C_LFLAGS;
	t.c_cc [VMIN] = 1;
	t.c_cc [VTIME] = 0;
	t.c_cc [VINTR] = INTR_KEY;
	t.c_cc [VQUIT] = QUIT_KEY;
	t.c_cc [VSUSP] = SUSP_KEY;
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

#ifdef TIOCGWINSZ		/* handle change of win size if appropriate */

static void
winchg_hdl (int sig)
{
	struct winsize size;

	Signal (sig, winchg_hdl);
	if (ioctl (0, TIOCGWINSZ, (char *)&size) >= 0)
	{
		xmax = size.ws_col;
		ymax = size.ws_row;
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

	if (!isatty (0))	/* no terminal? */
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
	unsigned char c;	/* place to read the character */

	if (nxch != NOCH)
		return 1;	/* char from previos keypressed() */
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
getwskey (void)
{
	return get_remap_key ((unsigned char **)tc2ws) & ~0x100;
}

int
getekey (void)
{
	return get_remap_key ((unsigned char **)tc2ekey);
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
	return putchar (c);	/* putchar() is a macro, we need a */
}				/* function for tputs() */

static void
ct_puts (int code, int n)	/* issue termcap string to terminal */
{
	if (!tcstring [code])	/* no harm if feature not available */
		return;
	tputs (tcstring [code], n, ct_putc);
	fflush (stdout);
}

void				/* output character and do the */
_cputc (int c)			/* cursor position tracking */
{
	putchar (c);
	switch (c)
	{
	case '\a':
		break;
	case '\b':
		if (xpos > 0)
			xpos--;
		break;
	case '\r':
		xpos = 0;
		break;
	default:
		if (xpos < xmax - 1)
		{
			xpos++;
			break;
		}
	case '\n':
		xpos = 0;
		if (ypos < ymax - 1)
			ypos++;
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
	return	isprint (c) ||
		c == 'Ä' || c == 'Ö' || c == 'Ü' ||
		c == 'ä' || c == 'ö' || c == 'ü' || c == 'ß' ||
		c == 'á' || c == 'é' || c == 'í' || c == 'ó' || c == 'ú' ||
		c == 'à' || c == 'è' || c == 'ì' || c == 'ò' || c == 'ù' ||
		c == 'É';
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
	xpos = x;
	ypos = y;
	tputs (tgoto (tcstring [cm], x, y), 1, ct_putc);
	fflush (stdout);
}

void
wherexy (int *x, int *y)
{
	*x = xpos;
	*y = ypos;
}

void goleft (void)		{ ct_puts (le, 1); --xpos; }
void goright (void)		{ ct_puts (nd, 1); ++xpos; }
void goup (void)		{ ct_puts (up, 1); --ypos; }
void godown (void)		{ ct_puts (dO, 1); ++ypos; }

void home (void)		{ ct_puts (ho, 1); xpos = ypos = 0; }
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
