/*****************************************************************************/
/*  This is a preliminary version. It's provided for evaluation and comment  */
/*  only. It's updated weekly!						     */
/*****************************************************************************/
/*									     */
/*  This file belongs to the portable Forth-Environment written in C.	     */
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
/*  This file is version 0.7.6 of 09-Aug-93.				     */
/*  Check for the latest version of this package via anonymous ftp at	     */
/*									     */
/*		roxi.rz.fht-mannheim.de					     */
/*		/pub/unix/languages/ef-VERSION.tar.z			     */
/*									     */
/*  Thank You.								     */
/*									     */
/*****************************************************************************/
/*
 * lined.c --- small general purpose line editor
 * (duz 08Jun93)
 */

#ifndef __SYSDEP_H
#include "sysdep.h"
#endif

#include <ctype.h>

#include "term.h"
#include "lined.h"


static void left (int dist)	{ while (--dist >= 0) goleft (); }
static void right (int dist)	{ while (--dist >= 0) goright (); }

/* Some shortcuts. All functions in this file work on a "struct lined *l" */

#define P	(l->string)
#define MAX	(l->max_length)
#define H	(l->history)
#define HMAX	(l->history_max)
#define L	(l->length)
#define C	(l->cursor)
#define HL	(l->history_length)
#define HR	(l->history_read)
#define HW	(l->history_write)

static void
replace_string (struct lined *l, char *s)
{
	int i;

	left (C);
	for (i = 0; *s && i < MAX; i++)
		cputc_printable (P [i] = *s++);
	C = i;
	if (i < L)
	{
		for (; i < L; i++)
			cputc_printable (' ');
		left (i - C);
	}
	L = C;
}

static void
put_history_string (struct lined *l, char *p)
{
	char c;

	do
	{
		if (HL < HMAX) HL++;
		H [HW++] = c = *p++;
		HW %= HMAX;
	}
	while (c != '\0');
	HR = HW;
}

#define NEXT(X)	(X = (X + 1) % HL)
#define PREV(X)	(X = (X + HL - 1) % HL)

static int
get_history_string (struct lined *l, char *p, int n)
{
	int i, r = HR;

	for (i = 0; i < n; i++)
	{
		if (r == HW || (*p++ = H [r]) == '\0')
			break;
		NEXT (r);
	}
	return i;
}

static int
back_history (struct lined *l)
{
	char buf [0x100];
	int n = HR;

	if (HL == 0)
		return 0;
	PREV (n);
	do
	{
		PREV (n);
		if (n == HW)
			return 0;
	}
	while (H [n] != '\0');
	NEXT (n);
	HR = n;
	get_history_string (l, buf, sizeof buf);
	replace_string (l, buf);
	return 1;
}

static int
fwd_history (struct lined *l)
{
	char buf [0x100];
	int r = HR;

	if (HL == 0)
		return 0;
	for (r = HR; H [r] != '\0'; NEXT (r));
	NEXT (r);
	if (HR == HW)
		return 0;
	HR = r;
	get_history_string (l, buf, sizeof buf);
	replace_string (l, buf);
	return 1;
}

int
lined (struct lined *l, char *dflt)
{
	char *b, buf [0x100];	/* scratchpad to work on */
	int c, i;

	b = P, P = buf;		/* switch to scratchpad */
	C = L = 0;
	if (dflt)
		replace_string (l, dflt);
	while (L < MAX)
	{
		c = getekey ();
		if (l->caps)
			c = caps_key (c);
		switch (c)
		{
		case 'P'-'@':
			c = getch ();
			if (l->caps)
				c = caps_key (c);
		default:
			if (c >= 0x100)	/* unsupported function key */
			{
				bell ();
				break;
			}
			if (dflt)
				replace_string (l, "");
			if (l->overtype)
			{
				if (C == L)
					L++;
			}
			else
				for (i = L++; i > C; i--)
					P [i] = P [i - 1];
			cputc_printable (P [C++] = c);
			if (l->overtype)
				break;
			for (i = C; i < L; i++)
				cputc_printable (P [i]);
			left (L - C);
			break;
		case '\t':
			if (C < L)
				do ++C, goright ();
			while (C < L && C % 8 != 0);
			break;
		case 'D'-'@':
		case EKEY_kr:
			if (C == L)
			{
				bell ();
				break;
			}
			goright ();
			C++;
			break;
		case 'S'-'@':
		case EKEY_kl:
			if (C == 0)
			{
				bell ();
				break;
			}
			goleft ();
			C--;
			break;
		case 'A'-'@':
			while (C && P [C - 1] == ' ') goleft (), C--;
			while (C && P [C - 1] != ' ') goleft (), C--;
			break;
		case 'F'-'@':
			while (C < L && P [C] != ' ') goright (), C++;
			while (C < L && P [C] == ' ') goright (), C++;
			break;
		case EKEY_kb:
		case '\x7F':
		case 'H'-'@':
			if (C == 0)
			{
				bell ();
				break;
			}
			C--;
			goleft ();
			if (l->overtype)
			{
				cputc_printable (P [C] = ' ');
				goleft ();
				break;
			}
		case EKEY_kD:
		case 'G'-'@':
			if (C == L)
			{
				bell ();
				break;
			}
			for (i = C; ++i < L; )
				cputc_printable (P [i - 1] = P [i]);
			cputc_printable (' ');
			left (i - C);
			L--;
			break;
		case EKEY_kI:
		case 'V'-'@':
			l->overtype ^= 1;
			continue;
		case 'C'-'@':
			l->caps ^= 1;
			continue;
		case EKEY_ku:
		case 'E'-'@':
			if (!H || !back_history (l))
				bell ();
			break;
		case EKEY_kd:
		case 'X'-'@':
			if (!H || !fwd_history (l))
				bell ();
			break;
		case EKEY_kh:
			left (C);
			C = 0;
			break;
		case EKEY_kH:
			right (L - C);
			C = L;
			break;
		case 'Q'-'@':
			switch (toupper (getch ()) | '@')
			{
			case 'S':
				left (C);
				C = 0;
				break;
			case 'D':
				right (L - C);
				C = L;
				break;
			default:
				bell ();
			}
			break;
		case 'U'-'@':
			replace_string (l, "");
			return 0;
		case 'M'-'@':
			goto end;
		}
		dflt = 0;
	}
 end:	right (L - C);
	P [L] = '\0';
	if (H && L > 0)
		put_history_string (l, P);
	memcpy (b, P, L + 1);	/* copy scratchpad to output string */
	P = b;			/* restore pointer to original area */
	return 1;
}
