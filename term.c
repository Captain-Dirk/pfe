/* This file is version 0.7.0 of 26-Jul-93 */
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

#include "missing.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>

#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <termcap.h>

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

#define	C_IFLAGS	(~(INLCR | ICRNL | IUCLC | ISTRIP | IXON /*| BRKINT*/))
#define C_OFLAGS	(~(0))
#define C_LFLAGS	(~(ICANON /*| ISIG*/ | ECHO))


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

static int save_fcntl [3];

static void
kbd_close (void)
/* resets all changed attributes to prior state */
{
	int fd;

	for (fd = 0; fd < 3; fd++)
		fcntl (fd, F_SETFL, save_fcntl [fd]);
}

static int
kbd_init (void)
{
	int fd;

	for (fd = 0; fd < 3; fd++)
		save_fcntl [fd] = fcntl (fd, F_GETFL, 0);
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

static int
get_ospeed (void)
{
	struct termio t;

	if (!isatty (0))
		return 0;
	ioctl (0, TCGETA, &t);
	switch (t.c_cflag & CBAUD)
	{
	default:
	case B0: return 0;		case B50: return 50;
	case B75: return 75;		case B110: return 110;
	case B134: return 134;		case B150: return 150;
	case B200: return 200;		case B300: return 300;
	case B600: return 600;		case B1200: return 1200;
	case B1800: return 1800;	case B2400: return 2400;
	case B4800: return 4800;	case B9600: return 9600;
	case B19200: return 19200;	case B38400: return 38400;
	}
}

enum				/* these constants serve as indices */
{				/* to the vectors below. Same order! */
	kl, kr, ku, kd,
	kh, kH, kN, kP,
	kb, kD, kM, kI,
	kA, kE, kL, kC,
	k0, k1, k2, k3, k4, k5, k6, k7, k8, k9,
	MAX_KEY = k9,		/* mark the last key sequence */
	cm, ho,
	le, nd, up, dO,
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
	"kl", "kr", "ku", "kd",
	"kh", "kH", "kN", "kP",
	"kb", "kD", "kM", "kI",
	"kA", "kE", "kL", "kC",
	"k0", "k1", "k2", "k3", "k4", "k5", "k6", "k7", "k8", "k9",
	"cm", "ho",
	"le", "nd", "up", "do",
	"cl", "cd", "ce", "bl",
	"dc", "dl",
	"sf", "sr",
	"so", "se",
	"md", "mr", "mb", "me",
	"us", "ue",
	"vb"
},
*tcstring [DIM (tccode)],
*tcreplace [MAX_KEY + 1] =	/* replacement strings for those key codes */
{
	"",	"",	"",	"",
	"S",	"D",	"",	"",
	"\x08",	"",	"",	"",
	"",	"Y",	"",	"Z",

	"",	"\012",	NULL,	"X",	"Z",
	"E",	"W",	NULL,	NULL,	NULL
};

static int
init_termctrl (void)
{
	char	*ttype = getenv ("TERM"),
		*tcent,		/* for tgetent() */
		*tcbuf,		/* for tgetstr() */
		*tctop;
	char	*pc;
	int	i, success;

	if (ttype == NULL)
		return 0;
	tcent = malloc (4096);
	success = tgetent (tcent, ttype);
	if (success <= 0)
	{
		free (tcent);
		return 0;
	}
	tctop = tcbuf = malloc (strlen (tcent));

	pc = tgetstr ("pc", &tctop);
	if (pc != NULL)
	{
		PC = *pc;
		tctop = tcbuf;
		ospeed = get_ospeed ();
	}
	else
		PC = 0;

	xmax = tgetnum ("co");
	ymax = tgetnum ("li");

	/* these are defined inside the termcap-library for use by tgoto() */
	BC = tgetstr ("le", &tctop); /* move cursor left */
	UP = tgetstr ("up", &tctop); /* move cursor up */

	/* read the other termcap strings we need: */
	for (i = 0; i < DIM (tccode); i++)
		tcstring [i] = tgetstr (tccode [i], &tctop);

	/* This memory is no longer needed: */
	free (tcent);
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
 * map function and cursor keys to wordstar key sequences:
 */

static char
	keybuf [8],
	*keyptr = NULL;

char
getkey (void)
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
					return *keyptr++;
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

char
getckey (void)
{
	char c = getkey ();
	return	c < ' '
		? c + '@'
		: toupper (c);
}

/*===========================================================================*/
/* Output to screen, control with termcap:				     */
/*===========================================================================*/

static int
ct_putc (int c)			/* put control character to screen */
{				/* not updating cursor position */
	return putc (c, stdout);
}

static void
ct_puts (int code, int n)
{
	if (tcstring [code] == NULL) /* no harm if feature not available */
		return;
	tputs (tcstring [code], n, ct_putc);
	fflush (stdout);
}

void
_cputc (int c)
{
	putc (c, stdout);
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

void
cputc (char c)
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
	char buf [0x100];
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
void bell (void)		{ ct_puts (bl, 1); }

void standout_on (void)		{ ct_puts (so, 1); }
void standout_off (void)	{ ct_puts (se, 1); }
void bright (void)		{ ct_puts (md, 1); }
void reverse (void)		{ ct_puts (mr, 1); }
void blinking (void)		{ ct_puts (mb, 1); }
void normal (void)		{ ct_puts (me, 1); }
void underline_on (void)	{ ct_puts (us, 1); }
void underline_off (void)	{ ct_puts (ue, 1); }
