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
 * This file is version 0.8.8 of 21-Sep-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.z
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * syserr.h --- simple fatal error handler and simple signal support
 */

#ifndef SIGKILL
#include <signal.h>
#endif

extern char *argv0;

void fatal (char *msg, ...);
void syserr (char *syscall);

char *sigmsg (int sig);
void graceful_exit (int sig);

#if defined (SA_RESTART) || defined (SA_INTERRUPT)
typedef void (* Sigfunc) (int);
Sigfunc Signal (int signo, Sigfunc func);
#else
#define Signal(N,F) signal (N, F)
#endif
