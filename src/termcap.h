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
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * This file is version 0.9.1 of 15-Dec-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * replacement termcap.h
 *
 * Several systems lack termcap.h, though they emulate the termcap
 * functions in their curses library.
 * So the necessary declarations are presented here.
 */

extern char *UP;
extern char *BC;
extern char PC;
extern short ospeed;

#ifdef _CPLUSPLUS_
extern "C" {
#endif

int tgetent (char *, char *);
int tgetnum (char *);
int tgetflag (char *);
char *tgetstr (char *, char **);
int tputs (char *, int, int (*)(int));
char *tgoto (char *, int, int);

#ifdef _CPLUSPLUS_
}
#endif
