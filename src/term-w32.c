/*-
 * term-w32.c ---	Terminal driver for Win32,
 *			uses MS C 2.03 compatible console I/O routines.
 *
 * (duz 13Apr97)
 *
 * $Id: term-w32.c,v 1.1 1997/04/13 18:50:36 duz Exp $
 */

#include "forth.h"
#include "term.h"

#include <conio.h>

#include "missing.h"


char *
rawkey_string [NO_OF_KEYS] =	/* what function keys send */
{
  "\377;", "\377<", "\377=", "\377>", "\377?",
  "\377@", "\377A", "\377B", "\377C", "\377D",
  "\377K", "\377M", "\377H", "\377P",
  "\377G", "\377O", "\377Q", "\377I",
  NULL,	   "\377S", NULL,    "\377R",
  NULL,    NULL,    NULL,    NULL,    /*"\r"*/
};

int tty_interrupt_key (char ch)		{ return 0; }
void interactive_terminal (void)	{}
void system_terminal (void)		{}
void query_winsize (void)		{}

int
prepare_terminal (void)
{
  return 1;
}

int
c_keypressed (void)
{
  return kbhit ();
}

int				/* return '\377' instead of DOS' '\0' */
c_getkey (void)			/* for function keys. */
{
  int c;
  c = getch ();
  return (c &0xFF) == 0 ? '\377' : c;
}


/* This funny conio API from Microsoft C provides no way to get the
   current cursor position. So we are in no better position than on Unix,
   we have to track it. */

static int row, col;		/* position of curser as tracked */

void				/* output character and */
c_putc_noflush (char c)		/* trace the cursor position */
{
  putch (c);
  switch (c)
    {
    case '\a':			/* bell, no change of cursor position */
      break;
    case '\b':			/* backspace, move cursor left */
      if (col > 0)
	col--;
      break;
    case '\r':			/* carriage return, ->column 0 */
      col = 0;
      break;
    default:			/* ordinary character: */
      if (col < cols - 1)	/* at right edge of screen? */
	{
	  col++;		/* no: increment column */
	  break;
	}			/* yes: like line feed */
    case '\n':			/* line feed */
      col = 0;
      if (row < rows - 1)	/* if not at bottom of screen: */
	row++;			/* increment row */
    }				/* otherwise terminal is supposed to scroll */
}

void
c_flush (void)
{
}

void
c_putc (char c)
{
  c_putc_noflush (c);
}

void
c_puts (const char *s)
{
  while (*s)
    c_putc_noflush (*s++);
}

void
c_gotoxy (int x, int y)
{
  col = x;
  row = y;
  cprintf ("\033[%d;%dH", y + 1, x + 1);
  OUT = x;
}

void
c_wherexy (int *x, int *y)
{
  *x = col;
  *y = row;
}

static void			/* move cursor in x and y */
addxy (int dx, int dy)
{
  col += dx;
  row += dy;
  c_gotoxy (col, row);
  OUT = col;
}

void c_goleft (void)		{ addxy (-1,  0); }
void c_goright (void)		{ addxy ( 1,  0); }
void c_goup (void)		{ addxy ( 0, -1); }
void c_godown (void)		{ addxy ( 0,  1); }

void c_home (void)		{ c_gotoxy (0, 0); }
void c_clrscr (void)		{ c_puts ("\033[2J"); c_home (); }
void c_bell (void)		{ cputs ("\a"); }

void
c_clreol (void)
{
  cputs ("\033[K");
}

void
c_clrdown (void)
{
  int x, y, i;

  c_clreol ();
  c_wherexy (&x, &y);
  for (i = y + 1; i < rows; i++)
    {
      c_gotoxy (i, 0);
      c_clreol ();
    }
  c_gotoxy (x, y);
}

enum {
  none, bold, faint, italic, blink = 5,
  rapid_blink, reverse_video, concealed
};

static int attrib;

static void
setattr (int attr)
{
  if (attr == none)
    {
      attrib = 0;
      cputs ("\033[0m");
    }
  else
    {
      attrib |= 1 << attr;
      cprintf ("\033[%dm", attr);
    }
}

static void
clrattr (int attr)
{
  int i;

  attrib &= ~(1 << attr);
  cputs ("\033[0");
  for (i = bold; i <= concealed; i++)
    if (attrib >> i & 1)
      cprintf (";%d", i);
  cputs ("m");
}

void c_standout_on (void)	{ setattr (bold); }
void c_standout_off (void)	{ clrattr (bold); }
void c_reverse (void)		{ setattr (reverse_video); }
void c_bright (void)		{ setattr (bold); }
void c_blinking (void)		{ setattr (blink); }
void c_normal (void)		{ setattr (none); }
void c_underline_on (void)	{ setattr (italic); }
void c_underline_off (void)	{ clrattr (italic); }
