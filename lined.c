/* This file is version 0.7.1 of 28-Jul-93 */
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

#include "missing.h"

#include "term.h"
#include "lined.h"


static void left (int dist)	{ while (dist--) goleft (); }
static void right (int dist)	{ while (dist--) goright (); }


static void
back_history (struct lined *l)
{
}

static void
fwd_history (struct lined *l)
{
}

int
lined (struct lined *l)
{
	char b [0x100], c;
	int i, m, n;

	m = 0;
	for (n = 0; n < l->n; )
	{
		switch (c = getkey ())
		{
		case 'P'-'@':
			c = getkey ();
		default:
			if (l->ins)
				for (i = n++; i > m; i--)
					b [i] = b [i - 1];
			else
				if (m == n)
					n++;
			cputc (b [m++] = c);
			if (l->ins)
			{
				for (i = m; i < n; i++)
					cputc (b [i]);
				left (n - m);
			}
			break;
		case 'D'-'@':
			if (m == n)
			{
				bell ();
				continue;
			}
			goright ();
			m++;
			break;
		case 'S'-'@':
			if (m == 0)
			{
				bell ();
				continue;
			}
			goleft ();
			m--;
			break;
		case 'A'-'@':
			for (i = 0; m && b [m - 1] == ' '; i++)
				m--;
			for (     ; m && b [m - 1] != ' '; i++)
				m--;
			left (i);
			break;
		case 'F'-'@':
			for (i = 0; m < n && b [m] != ' '; i++)
				m++;
			for (     ; m < n && b [m] == ' '; i++)
				m++;
			right (i);
			break;
		case '\x7F':
		case 'H'-'@':
			if (m == 0)
			{
				bell ();
				continue;
			}
			m--;
			goleft ();
			if (!l->ins)
			{
				cputc (b [m] = ' ');
				goleft ();
				break;
			}
		case 'G'-'@':
			if (m == n)
			{
				bell ();
				continue;
			}
			i = m + 1;
			for ( ; i < n; i++)
				cputc (b [i - 1] = b [i]);
			cputc (' ');
			left (i - m);
			n--;
			break;
		case 'V'-'@':
			l->ins ^= 1;
			break;
		case 'E'-'@':
			back_history (l);
			break;
		case 'X'-'@':
			fwd_history (l);
			break;
		case 'Q'-'@':
			switch (getckey ())
			{
			case 'S':
				left (m);
				m = 0;
				break;
			case 'D':
				right (n - m);
				m = n;
				break;
			}
			break;
		case 'U'-'@':
			l->l = 0;
			return 0;
		case 'M'-'@':
			goto end;
		}
	}
 end:	memcpy (l->p, b, n);
	l->p [n] = '\0';
	l->l = n;
	return 1;
}
