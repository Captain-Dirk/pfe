/* This file is version 0.7.3 of 30-Jul-93 */
/*****************************************************************************/
/* This is a preliminary version. It's provided for evaluation and comment   */
/* only. It's updated weekly!						     */
/*****************************************************************************/
/*									     */
/*  This file belongs to portable Forth-Environment, written in C.	     */
/*  It is copyright Dirk Uwe Zoller 1993.				     */
/*									     */
/*  You are welcome to use and modify it and to copy and share it with	     */
/*  others on disks, via e-mail, ftp or bulletin board systems		     */
/*  PROVIDED THAT:							     */
/*									     */
/*	- you leave THIS MESSAGE INTACT on every file			     */
/*	- you copy and share the PACKAGE AS A WHOLE only, not in parts	     */
/*	- you CHARGE NO FEE for copying it				     */
/*	- if you choose to give away a changed version:			     */
/*	  clearly STATE, WHAT THESE CHANGES ARE and which original version   */
/*	  you started from						     */
/*									     */
/*  I want this system to be a working, really usable piece of software.     */
/*  If you find any bugs in it, please let me know. I'll try to fix them.    */
/*  Also tell me if you would like to have more features implemented. Of     */
/*  cause: I can't promise to implement everything.			     */
/*  Please send your comments via internet to				     */
/*									     */
/*		duz@roxi.rz.fht-mannheim.de				     */
/*									     */
/*  Check for the latest version of this package via anonymous ftp at	     */
/*									     */
/*		roxi.rz.fht-mannheim.de					     */
/*		/pub/unix/languages/ef-VERSION.tar.z			     */
/*									     */
/*  Thank You.								     */
/*									     */
/*****************************************************************************/
/******************************************************************************
 *
 * basics_termcap.c ---	basic terminal I/O using termcap
 *
 * Use this file on old systems where "basics_curses.c" doesn't work.
 * It implements all necessary functions using
 *	- iocntl() and fcntl() for setting the terminal mode
 *	- the termcap library for screen control
 *
 * (duz 09May93)
 *
 *****************************************************************************/

#ifndef __MISSING_H
#include "missing.h"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>

#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#if !(defined(AIX12)||defined(AIX31))
#include <termcap.h>
#endif

#include "efmacros.h"
#include "syserr.h"
#include "term.h"


/*****************************************************************************/
/* initialization for usage of screen package				     */
/*****************************************************************************/

int xmax, ymax;
static int xpos, ypos;		/* of curser, is tracked */


/* 1. input */

/*=============================================================================
 * initialize standard input FILE
 *===========================================================================*/

static void
waitchar (int fd)
/* set file associated with fd to "wait for character" */
{
	int flags;

	flags = fcntl (fd, F_GETFL, 0);
	fcntl (fd, F_SETFL, flags & ~O_NDELAY);
}

static void
no_waitchar (int fd)
/* set file associated with fd to "don't wait for character" */
{
	int flags;

	flags = fcntl (fd, F_GETFL, 0);
	fcntl (fd, F_SETFL, flags | O_NDELAY);
}

/*===========================================================================*/
/* initialize standard input DEVICE (terminal)				     */
/*===========================================================================*/

/* switch between two flavours of iocntl()-usage: */

#define USE_IOCTL	1	/* as described by Rochkind */
#define USE_TERMIOS	0	/* as available in Linux for example */

#define	INTR_CHAR	'';	/* sends a SIG_INT */

#define	C_IFLAGS	(~(INLCR | ICRNL | IUCLC | ISTRIP | IXON | BRKINT))
#define C_OFLAGS	(~(0))
#define C_LFLAGS	(~(ICANON | ISIG | ECHO))


#if USE_IOCTL

#include <termio.h>
#include <sys/ioctl.h>

static struct termio terminal_save;

static void
reset_term_device (void)
{
	if (!isatty (0))
		return;
	ioctl (0, TCSETAF, &terminal_save);
}

static int
init_term_device (void)
{
	struct termio t;

	if (!isatty (0))
		return 0;
	ioctl (0, TCGETA, &t);
	terminal_save = t;
	t.c_iflag &= C_IFLAGS;
	t.c_oflag &= C_OFLAGS;
	t.c_lflag &= C_LFLAGS;
	t.c_cc [0] = INTR_CHAR;
	t.c_cc [4] = 1;		/* MIN mapped to EOT */
	t.c_cc [5] = 0;		/* TIME mapped to EOL */
	return ioctl (0, TCSETAF, &t) != -1;
}

#elif USE_TERMIOS

#include <termios.h>

static struct termios termios_save;

static void
reset_term_device (void)
{
	if (!isatty (0))
		return;
	tcsetattr (0, TCSAFLUSH, &termios_save);
}

static int
init_term_device (void)
{
	struct termios t;

	if (!isatty (0))
		return;
	tcgetattr (0, &t);
	termios_save = t;
	t.c_iflag &= C_IFLAGS;
	t.c_oflag &= C_OFLAGS;
	t.c_lflag &= C_LFLAGS;
	t.c_cc [VINTR] = INTR_CHAR;
	t.c_cc [VMIN] = 1;
	t.c_cc [VTIME] = 0;
	return tcsetattr (0, TCSAFLUSH, &t) != -1;
}

#else

/* last resort: simply use a system()-call to stty */

static void
reset_term_device (void)
{
	if (!isatty (0))
		return;
	system ("stty cooked");
}

static int
init_term_device (void)
{
	return system ("stty raw") != -1;
}

#endif

/*===========================================================================*/
/* initialize standard input altogether					     */
/*===========================================================================*/

static int saved_fcntl [3];

static void
kbd_close (void)
/* resets all changed attributes to prior state */
{
	int fd;

	for (fd = 0; fd < 3; fd++)
		fcntl (fd, F_SETFL, saved_fcntl [fd]);
}

static int
kbd_init (void)
{
	int fd;

	for (fd = 0; fd < 3; fd++)
		saved_fcntl [fd] = fcntl (fd, F_GETFL, 0);
	no_waitchar (0);
	atfinish (kbd_close);
	if (!init_term_device ())
		return 0;
	atfinish (reset_term_device);
	return 1;
}


/*===========================================================================*/
/* initialization for termcap usage                                          */
/*===========================================================================*/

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

static unsigned char		/* strings for interrogations */
tccode [][3] =			/* to termcap data base */
{				/* same oder as enum above!! */
	"k1", "k2", "k3", "k4", "k5", "k6", "k7", "k8", "k9", "k0",
	"kl", "kr", "ku", "kd",
	"kh", "kH", "kN", "kP",
	"kb", "kD", "kM", "kI",
	"kA", "kE", "kL", "kC",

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
	NULL,	"D",	"X",	"Z",	"E",
	"W",	NULL,	NULL,	NULL,	"",

	"",	"",	"",	"",
	"S",	"D",	"",	"",
	"\x08",	"",	"",	"",
	"",	"Y",	"",	"Z"
},
*tc2ekey [MAX_KEY + 1] =	/* version for EKEY */
{
	"\001",	"\002",	"\003",	"\004",	"\005",
	"\006",	"\007",	"\010",	"\011",	"\012",

	"\013",	"\014",	"\015",	"\016",
	"\017",	"\020",	"\021",	"\022",
	"\023",	"\024",	"\025",	"\026",
	"\027",	"\030",	"\031",	"\032"
};

static int
init_termctrl (void)
{
	struct termio t;
	char	*ttype = getenv ("TERM"),
		tcent [4096],	/* for tcgetent() */
		*tcbuf,		/* for tgetstr() */
		*tctop,
		*pc;		/* to inquire the "PC" character  */
	int	i;

	if (ttype == NULL || tgetent (tcent, ttype) <= 0)
		return 0;
	tctop = tcbuf = malloc (strlen (tcent));

	/* inquire the "padding character" */
	pc = tgetstr ("pc", &tctop);
	if (pc != NULL)
		PC = *pc, tctop = tcbuf;
	else
		PC = 0;
	ioctl (0, TCGETA, &t);
	ospeed = t.c_cflag & CBAUD;

	xmax = tgetnum ("co");
	ymax = tgetnum ("li");
	/* read all termcap strings we need: */
	for (i = 0; i < DIM (tccode); i++)
		tcstring [i] = tgetstr (tccode [i], &tctop);
	/* these are defined inside the termcap-library for use by tgoto(): */
	BC = tcstring [bc];
	UP = tcstring [up];
	return 1;
}


/*****************************************************************************/
/* the terminal I/O-Primitives themselves				     */
/*****************************************************************************/

int
init_term (void)
/*
 * Initializes terminal, reads termcap-data, 
 * prepares usage of all other functions. CALL ONLY ONCE!!
 */
{
	if (!isatty (0))	/* no terminal? */
		return 0;
	if (!kbd_init ())	/* initialize keyboard */
		return 0;
	return init_termctrl ();/* initialize screen */
}


/*===========================================================================*/
/* input from keyboard:							     */
/*===========================================================================*/

#define NOCH ((unsigned short)0xABCD)
				/* encodes 'no character available' */

static unsigned short		/* the next character when read by */
	nxch = NOCH;		/* keypressed () */

int
getch (void)
/*
 * Read a single character from standard input.
 */
{
	unsigned char c;

	if (nxch != NOCH)
	{
		c = (unsigned char)nxch;
		nxch = NOCH;
	}
	else
	{
		waitchar (0);
		read (0, &c, 1);
		no_waitchar (0);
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
		return 1;	/* char from previos _haskey_() */
	if (read (0, &c, 1) != 1)
		return 0;
	nxch = c;
	return 1;
}

/*
 * map function and cursor keys to wordstar key sequences or to EKEY codes:
 */

static char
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
		m = 0;
		for (i = m; i <= MAX_KEY; i++)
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
		if (m == 0)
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
	return get_remap_key (tc2ws)  & ~0x100;
}

int
getekey (void)
{
	return get_remap_key (tc2ekey);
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

void goleft (void)		{ ct_puts (le, 1); }
void goright (void)		{ ct_puts (nd, 1); }
void goup (void)		{ ct_puts (up, 1); }
void godown (void)		{ ct_puts (dO, 1); }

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
