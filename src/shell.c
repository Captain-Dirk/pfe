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
 * This file is version 0.9.4a of 07-May-94
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * shell.c ---	 os commands for pfe
 * (duz 07May94)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "forth.h"
#include "support.h"


Code (getpid)	{ *--sp = getpid (); }
Code (getuid)	{ *--sp = getuid (); }
Code (getgid)	{ *--sp = getgid (); }

#define strpush(X) (*--sp = (Cell)(X), *--sp = strlen (p))

Code (home)	{ char *p = getenv ("HOME"); strpush (p); }
Code (user)	{ char *p = getenv ("USER"); strpush (p); }

Code (cwd)	{ char *p = getcwd (PAD, PATH_MAX); strpush (p); }
Code (pwd)	{ outs (getcwd (PAD, PATH_MAX)); space_(); }

LISTWORDS (shell) =
{
  CO ("$$",		getpid),
  CO ("$UID",		getuid),
  CO ("$GID",		getgid),
  CO ("$HOME",		home),
  CO ("$USER",		user),
  CO ("$CWD",		cwd),
  CO ("PWD",		pwd),
};
COUNTWORDS (shell, "Shell words");
