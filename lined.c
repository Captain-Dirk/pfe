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
/*
 * lined.c --- small general purpose line editor
 * (duz 08Jun93)
 */

#ifndef __MISSING_H
#include "missing.h"
#endif

#include <ctype.h>

#include "term.h"
#include "lined.h"


static void left (int dist)	{ while (dist-- > 0) goleft (); }
static void right (int dist)	{ while (dist-- > 0) goright (); }

/* some shortcuts. All functions in this file work on a "struct lined *l" */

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
		cputc (P [i] = *s++);
	C = i;
	if (i < L)
	{
		for (; i < L; i++)
			cputc (' ');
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
	int i;

	for (i = 0; i < n; i++)
	{
		if (HR == HW || (*p++ = H [HR]) == '\0')
			break;
		NEXT (HR);
	}
	return i;
}

static void
back_history (struct lined *l)
{
	char buf [0x100];
	int n = HR;

	if (HL == 0)
		return;
	PREV (n);
	do PREV (n);
	while (n != HR && H [n] != '\0');
	NEXT (n);
	HR = n;
	get_history_string (l, buf, sizeof buf);
	replace_string (l, buf);
}

static void
fwd_history (struct lined *l)
{
	char buf [0x100];

	if (HL == 0)
		return;
	get_history_string (l, buf, sizeof buf);
	replace_string (l, buf);
}

int
lined (struct lined *l)
{
	char *b, buf [0x100];	/* scratchpad to work on */
	int c, i;

	b = P, P = buf;		/* switch to scratchpad */
	C = 0;
	for (L = 0; L < MAX; )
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
			if (l->overtype)
			{
				if (C == L)
					L++;
			}
			else
				for (i = L++; i > C; i--)
					P [i] = P [i - 1];
			cputc (P [C++] = c);
			if (l->overtype)
				break;
			for (i = C; i < L; i++)
				cputc (P [i]);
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
				continue;
			}
			goright ();
			C++;
			break;
		case 'S'-'@':
		case EKEY_kl:
			if (C == 0)
			{
				bell ();
				continue;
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
				continue;
			}
			C--;
			goleft ();
			if (l->overtype)
			{
				cputc (P [C] = ' ');
				goleft ();
				break;
			}
		case EKEY_kD:
		case 'G'-'@':
			if (C == L)
			{
				bell ();
				continue;
			}
			for (i = C; ++i < L; )
				cputc (P [i - 1] = P [i]);
			cputc (' ');
			left (i - C);
			L--;
			break;
		case EKEY_kI:
		case 'V'-'@':
			l->overtype ^= 1;
			break;
		case 'C'-'@':
			l->caps ^= 1;
			break;
		case EKEY_ku:
		case 'E'-'@':
			if (H)
				back_history (l);
			else
				bell ();
			break;
		case EKEY_kd:
		case 'X'-'@':
			if (H)
				fwd_history (l);
			else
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
			L = 0;
			return 0;
		case 'M'-'@':
			goto end;
		}
	}
 end:	P [L] = '\0';
	if (H && L > 0)
		put_history_string (l, P);
	memcpy (b, P, L + 1);	/* copy scratchpad to output string */
	P = b;			/* restore pointer to original area */
	return 1;
}
