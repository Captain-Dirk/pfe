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
/*
 * 4ed.c --- simple FORTH-screenfile editor
 * (duz 28May93)
 */

#include "missing.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "support.h"
#include "term.h"
#include "lined.h"
#include "ef.h"


typedef char line [64];
typedef line blck [16];		/* block buffer */

static line
	*buf, *blk;		/* block buffers used for editing */
static int
	row, col;		/* cursor position */
static char
	search_str [32],
	replace_str [32],
	search_mode [8];


/*
 * file-i/o
 */

#define NOBLK 0xFFFFFFFF

static void
writebuf (void)
{
	if (sys.scr != NOBLK && memcmp (blk, buf, sizeof (blck)) != 0)
	{
		memcpy (blk, buf, sizeof (blck));
		update_();
	}
}

static void
readbuf (int n)
{
	writebuf ();
	blk = (line *)block (n);
	memcpy (buf, blk, sizeof (blck));
	sys.scr = n;
}


/*
 * display blocks and lines on screen
 */

#define setcursor(R,C)	gotoxy ((C) + 16, (R))

static void show_line_stack (void);

static void
show_frame (void)
{
	int i;

	setcursor ( 0, -16); cputs ("blk #");
	setcursor ( 1, -16); cprintf ("%-10.10s", sys.file->name);
	setcursor ( 3, -16); cputs ("row  col");
	setcursor ( 5, -16); cputs ("hex");
	setcursor ( 7, -16); cputs ("find:");
	setcursor ( 9, -16); cputs ("replace:");
	setcursor (11, -16); cputs ("options:");
	reverse ();
	for (i = 0; i < 16; i++)
	{
		setcursor (i, -3);
		cprintf ("%2d", i);
	}
	normal ();
	show_line_stack ();
}

static int
coleol (int row)
{
	char *p = buf [row];
	int col;

	col = 63;
	if (p [col] == ' ')
		while (col > 0 && p [col - 1] == ' ')
			col--;
	return col;
}

static char *
ptreol (int row)
{
	char *p, *q = buf [row];

	for (p = q + 64; p > q && p [-1] == ' '; p--);
	return p;
}

static void
show_line (int i, int col)
{
	char *p, l [65];
	int n;

	setcursor (i, col);
	p = buf [i] + col;
	n = ptreol (i) - p;
	if (n > 0)
	{
		memcpy (l, p, n);
		l [n] = '\0';
		cputs (l);
	}
	if (col + n < 64)
		clreol ();
}

static void
show_all_lines (int from)
{
	int i;

	for (i = from; i < 16; i++)
		show_line (i, 0);
}

static void
show_screen (void)
{
	setcursor (0, -11); cprintf ("%4d", sys.scr);
	show_all_lines (0);
}

static void
show_status (void)
{
	setcursor (4, -16); cprintf ("%3d  %3d", row, col);
	setcursor (5, -12); cprintf ("%02X", (unsigned char)buf [row][col]);
}

static void
show_all (void)
{
	normal ();
	clrscr ();
	show_frame ();
	show_screen ();
}

static void
show_ctl (char c)
{
	setcursor (15, -7);
	if (c)
		cprintf ("^%c", c);
	else
		cputs ("  ");
}

static void
show_help (void)
{
	struct helpline
	{
		char row, col;
		char *str;
	}
	help [] =
	{
		{  0,  0, "cursor move:" },
		{  1,  1, "^E  up" },
		{  2,  1, "^X  down" },
		{  3,  1, "^S  left" },
		{  4,  1, "^D  right" },
		{  5,  1, "^A  word left" },
		{  6,  1, "^F  word right" },
		{  7,  1, "^QE top of block" },
		{  8,  1, "^QX bottom" },
		{  9,  1, "^QS begin line" },
		{ 10,  1, "^QD end of line" },

		{ 12,  0, "screen change:" },
		{ 13,  1, "^R  previous" },
		{ 14,  1, "^C  next" },
		{ 15,  1, "^QR first" },
		{ 16,  1, "^QC last" },

		{  0, 20, "delete:" },
		{  1, 21, "^H  char left" },
		{  2, 21, "^G  char right" },
		{  3, 21, "^T  word right" },
		{  4, 21, "^Y  line" },
		{  5, 21, "^QY end of line" },

		{  7, 20, "insert:" },
		{  8, 21, "^W  char" },
		{  9, 21, "^N  line" },
		{ 10, 21, "^QN split line" },

		{  0, 40, "line stack:" },
		{  1, 41, "^KX push line" },
		{  4, 41, "^KY push&delete" },
		{  2, 41, "^KE pop line" },
		{  3, 41, "^KW pop&insert" },
		{  5, 41, "^KN push eol" },
		{  6, 41, "^KT pop eol" },

		{ 24, 30, "press any key ..." }
	};
	int i;

	clrscr ();
	for (i = 0; i < DIM (help); i++)
	{
		gotoxy (help [i].col + 1, help [i].row + 1);
		cputs (help [i].str);
	}
	getch ();
}


/*
 * insert / delete character, word, line
 */

static void
insertc (char c)
{
	char *p = buf [row] + col, *q;

	for (q = ptreol (row); q >= p; q--)
		1 [q] = 0 [q];
	*p = c;
}

static void
deletec (void)
{
	char *p, *q = ptreol (row) - 1;

	for (p = buf [row] + col; p < q; p++)
		0 [p] = 1 [p];
	*p = ' ';
}

static void
insertl (int row)
{
	int i;

	for (i = 15; i > row; i--)
		memcpy (buf + i, buf + i - 1, sizeof buf [i]);
	memset (buf + i, ' ', sizeof buf [15]);
}

static void
deletel (int row)
{
	int i;

	for (i = row; i < 15; i++)
		memcpy (buf + i, buf + i + 1, sizeof buf [i]);
	memset (buf + 15, ' ', sizeof buf [15]);
}

static void
clear_endl (void)
{
	char	*p = buf [row] + col,
		*q = ptreol (row);

	if (q > p)
		memset (p, ' ', q - p);
}

static void
strip_blanks (char **p, int *n)
{
	while (*n && (*p) [*n - 1] == ' ')
		--*n;
	while (*n && **p == ' ')
		--*n, ++*p;
}

static int
append_line (char *ln)
{
	char	*q = ptreol (row);
	int	n = 64, j = q - buf [row];

	strip_blanks (&ln, &n);
	if (j) q++, j++;
	if (64 - j < n)
		return 0;
	memcpy (q, ln, n);
	return 1;
}

static void
split_line (void)
{
	if (row == 15)
		clear_endl ();
	else
	{
		insertl (row);
		memcpy (buf [row], buf [row + 1], col);
		memset (buf [row + 1], ' ', col);
	}
}

static void
join_line (void)
{
	if (row < 15 && append_line (buf [row + 1]))
		deletel (row + 1);
	else
		bell ();
}

static void
deletew (void)
{
	char	*p = buf [row] + col;
	int	n = ptreol (row) - p;

	if (n <= 0)
	{
		join_line ();
		show_all_lines (row);
	}
	else
	{
		while (n && *p != ' ')
			deletec (), n--;
		while (n && *p == ' ')
			deletec (), n--;
	}
}


/*
 * move cursor
 */

static void
fwd_word (void)
{
	char *p = buf [row] + col;
	int n;

	while (p < buf [16] - 1)
		if (*p != ' ')
			p++;
		else
			break;
	while (p < buf [16] - 1)
		if (*p == ' ')
			p++;
		else
			break;
	n = p - buf [0];
	row = n / 64;
	col = n % 64;
}

static void
back_word (void)
{
	char *p = buf [row] + col;
	int n;

	while (buf [0] < p)
		if (p [-1] == ' ')
			p--;
		else
			break;
	while (buf [0] < p)
		if (p [-1] != ' ')
			p--;
		else
			break;
	n = p - buf [0];
	row = n / 64;
	col = n % 64;
}


/*
 * line- and block-stack
 */

static blck *blkstk, *blktop, *blksp;
static line *linestk, *linetop, *linesp;

static void
show_line_stack (void)
{
	char buf [65];

	if (linesp == linetop)
		memset (buf, '-', 64);
	else
		memcpy (buf, *linesp, 64);
	buf [64] = '\0';
	setcursor (16, -16);
	reverse ();
	cprintf ("line stack:  %2d %s", linetop - linesp, buf);
	normal ();
}

static int
push_to_linestk (char *p, int n)
{
	if (linesp == linestk)
	{
		bell ();
		return 0;
	}
	linesp--;
	memcpy (*linesp, p, n);
	memset (*linesp + n, ' ', 64 - n);
	show_line_stack ();
	return 1;
}

static int
pushln (int row)
{
	return push_to_linestk (buf [row], 64);
}

static int
popln (char *to)
{
	if (linesp == linetop)
	{
		bell ();
		return 0;
	}
	memcpy (to, *linesp++, 64);
	show_line_stack ();
	return 1;
}

void
push_del_line (void)
{
	if (pushln (row))
	{
		deletel (row);
		show_all_lines (row);
	}
}

void
push_line (void)
{
	if (pushln (row) && row < 15)
		row++;
}

void
pop_spread_line (void)
{
	if (linesp < linetop)
	{
		insertl (row);
		popln (buf [row]);
		show_all_lines (row);
	}
	else
		bell ();
}

void
pop_line (void)
{
	if (popln (buf [row]))
	{
		show_line (row, 0);
		if (row > 0)
			row--;
	}
}

void
push_line_end (void)
{
	if (push_to_linestk (buf [row] + col, 64 - col))
	{
		clear_endl ();
		show_line (row, col);
	}
}

void
pop_line_end (void)
{
	int c = coleol (row);

	if (c >= 63)
	{
		bell ();
		return;
	}
	col = c ? c + 1 : 0;
	if (linesp < linetop && append_line (*linesp))
	{
		linesp++;
		show_line_stack ();
		show_line (row, col);
	}
	else
		bell ();
}


/*
 * find and replace
 */

static void
search (void)
{
	static struct lined l =
	{
		search_str,		NULL,
		sizeof search_str,	0,
		1
	};

	setcursor (16, -16);
	reverse ();
	cputs ("search string:  ");
	lined (&l);
	normal ();
	show_line_stack ();
}

static void
replace (void)
{
}


/*
 * keyboard input and dispatch
 */

static void
do_ctlQ (void)
{
	show_ctl ('Q');
	switch (getckey ())
	{
	default:
		bell ();
	case ' ':
	case '[':
		break;
	case 'E':
		row = 0;
		break;
	case 'X':
		row = 15;
		break;
	case 'S':
		col = 0;
		break;
	case 'D':
		col = coleol (row);
		break;
	case 'N':
		split_line ();
		show_all_lines (row);
		break;
	case 'Y':
		clear_endl ();
		show_line (row, col);
		break;
	case 'L':
		memcpy (buf, blk, sizeof (blck));
		show_all_lines (0);
		break;
	case 'R':
		readbuf (0);
		show_screen ();
		break;
	case 'C':
		readbuf (sys.file->siz - 1);
		show_screen ();
		break;
	case 'F':
		search ();
		break;
	case 'A':
		replace ();
		break;
	}
	show_ctl (0);
}

static void
do_ctlK (void)
{
	show_ctl ('K');
	switch (getckey ())
	{
	default:
		bell ();
	case ' ':
	case '\033':
		break;
	case 'Y':
	case 'Z':
		push_del_line ();
		break;
	case 'X':
		push_line ();
		break;
	case 'W':
		pop_spread_line ();
		break;
	case 'E':
		pop_line ();
		break;
	case 'N':
		push_line_end ();
		break;
	case 'T':
		pop_line_end ();
		break;
	}
	show_ctl (0);
}

static int
do_key (char c)
/* interpretiert Zeichen erster Stufe */
{
	switch (c)
	{
	case 'Q'-'@':
		do_ctlQ ();
		break;
	case 'K'-'@':
		do_ctlK ();
		break;
	case 'P'-'@':
		c = getkey ();
	default:
		insertc (c);
		show_line (row, col);
	case 'D'-'@':
		if (++col >= 64)
		{
			col -= 64;
	case 'X'-'@':	if (row < 15)
				row++;
		}
		break;
	case 'S'-'@':
		if (--col < 0)
		{
			col += 64;
	case 'E'-'@':	if (row > 0)
				row--;
		}
		break;
	case '\x7F':
	case 'H'-'@':
		if (col == 0)
			break;
		col--;
	case 'G'-'@':
		deletec ();
		show_line (row, col);
		break;
	case 'A'-'@':
		back_word ();
		break;
	case 'F'-'@':
		fwd_word ();
		break;
	case 'J'-'@':
		show_help ();
		show_all ();
		break;
	case 'T'-'@':
		deletew ();
		show_line (row, col);
		break;
	case 'M'-'@':
		col = 0;
		if (row < 15)
			row++;
		break;
	case 'N'-'@':
		insertl (row);
		show_all_lines (row);
		break;
	case 'Y'-'@':
		deletel (row);
		show_all_lines (row);
		break;
	case 'R'-'@':
		if (sys.scr <= 0)
		{
			bell ();
			break;
		}
		readbuf (sys.scr - 1);
		show_screen ();
		break;
	case 'C'-'@':
		if (sys.scr == sys.file->siz)
		{
			bell ();
			break;
		}
		readbuf (sys.scr + 1);
		show_screen ();
		break;
	case 'U'-'@':
		writebuf ();
		setcursor (17, -16);
		return 1;
	}
	return 0;
}

static void
alloc_bufs (int ls, int bs)
{
	buf = malloc (sizeof (blck));
	linestk = malloc (sizeof *linestk * ls);
	linesp = linetop = linestk + ls;
	blkstk = malloc (sizeof *blkstk * bs);
	blksp = blktop = blkstk + bs;
}

static void
free_bufs (void)
{
	free (buf);
	free (linestk);
	free (blkstk);
}

void
edit (int n, int r, int c)
{
	alloc_bufs (32, 10);
	sys.scr = NOBLK;
	readbuf (n);
	row = r;
	col = c;
	show_all ();
	for (;;)
	{
		show_status ();
		setcursor (row, col);
		if (do_key (getkey ()))
			break;
	}
	free_bufs ();
}
