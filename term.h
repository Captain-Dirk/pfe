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
 * This file is version 0.8.4 of 24-Aug-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.z
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * term.h ---	declarations for terminal control library
 * (duz 09May93)
 */

#ifndef __SYSDEP_H
#include "sysdep.h"
#endif

extern int xmax, ymax;

enum ekey_codes
{
	EKEY_k1 = 0x101,
		 EKEY_k2, EKEY_k3, EKEY_k4, EKEY_k5,
	EKEY_k6, EKEY_k7, EKEY_k8, EKEY_k9, EKEY_k0,

	EKEY_kl, EKEY_kr, EKEY_ku, EKEY_kd,
	EKEY_kh, EKEY_kH, EKEY_kN, EKEY_kP,
	EKEY_kb, EKEY_kD, EKEY_kM, EKEY_kI,
	EKEY_kA, EKEY_kE, EKEY_kL, EKEY_kC
};

int set_interrupt_key (char ch);

void interactive_terminal (void);
void system_terminal (void);
int prepare_terminal (void);

int keypressed (void);
int getch (void);
int getwskey (void);
int getekey (void);
int caps_key (int key);

void _cputc (int c);
void cputc (char c);
void cputc_printable (char c);
void cputs (char *s);
void cprintf (char *fmt, ...);
void gotoxy (int x, int y);
void wherexy (int *x, int *y);

void goleft (void);
void goright (void);
void goup (void);
void godown (void);

void home (void);
void clrscr (void);
void clreol (void);
void clrdown (void);
void bell (void);

void standout_on (void);
void standout_off (void);
void bright (void);
void reverse (void);
void blinking (void);
void normal (void);
void underline_on (void);
void underline_off (void);
