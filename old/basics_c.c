/******************************************************************************
 *
 * basics_curses.c ---	basic terminal I/O using curses (System V version)
 *
 * (duz 09May93)
 *
 *****************************************************************************/

#include <ncurses.h>

#include <handy.h>
#include <term.h>


int xmax, ymax;			/* Groesse des Bildschirms */

#define NOCH 0xABCD		/* encodes "no character available" */
static int ch;			/* holds character read by keypressed() */
static int newx, newy;		/* cursor-position for next i/o */

int
init_term (void)
{
	newx = newy = -1;
	ch = NOCH;

	initscr ();
	refresh ();

	/* input options */
	raw ();
	noecho ();
	meta (stdscr, TRUE);

	/* output options */
	idlok (stdscr, TRUE);
	scrollok (stdscr, TRUE);
	keypad (stdscr, TRUE);
	nodelay (stdscr, TRUE);
	getmaxyx (stdscr, ymax, xmax);
	return 1;
}

void
close_term (void)
{
	echo ();
	noraw ();
	endwin ();
}


/*===========================================================================*/
/* input from keyboard:							     */
/*===========================================================================*/

int
getkey (void)
/*
 * Read a single character from keyboard.
 */
{
	char c;

	if (ch != NOCH)
	{
		c = ch;
		ch = NOCH;
		return c;
	}
	refresh ();
	nodelay (stdscr, FALSE);
	if (newx != -1)
	{
		c = mvgetch (newy, newx);
		newx = newy = -1;
	}
	else
		c = getch ();
	nodelay (stdscr, TRUE);
	return c;
}

int
keypressed (void)
/*
 * Checks if a character is available.
 * Returns: 1 if char available, 0 if not
 */
{
	int c;

	if (ch != NOCH)
		return 1;
	c = getch ();
	if (c == ERR)
		return 0;
	ch = c;
	return 1;
}


/*===========================================================================*/
/* Output to screen							     */
/*===========================================================================*/

void
cputc (char c)
{
	if (newx != -1)
	{
		mvaddch (newy, newx, c);
		newx = newy = -1;
	}
	else
		addch (c);
	refresh ();
}

void
cputs (char *s)
{
	if (newx != -1)
	{
		mvaddstr (newy, newx, s);
		newx = newy = -1;
	}
	else
		addstr (s);
	refresh ();
}

void
gotoxy (int x, int y)
{
	newx = x;
	newy = y;
}

void
wherexy (int *x, int *y)
{
	if (newx != -1)
		*x = newx, *y = newy;
	else
		getyx (stdscr, *y, *x);
}

void home (void)		{ gotoxy (0, 0); }
void clrscr (void)		{ clear (); home (); }
void clreol (void)		{ clrtoeol (); }

void standout_on (void)		{ attron  (A_STANDOUT);	 }
void standout_off (void)	{ attroff (A_STANDOUT);	 }
void underline_on (void)	{ attron  (A_UNDERLINE); }
void underline_off (void)	{ attroff (A_UNDERLINE); }
void bright (void)		{ attron  (A_BOLD);	 }
void reverse (void)		{ attron  (A_REVERSE);	 }
void blinking (void)		{ attron  (A_BLINK);	 }
void normal (void)		{ attrset (A_NORMAL);	 }
