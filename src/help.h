/*
 * This file is part of the portable Forth environment written in ANSI C.
 * Copyright (C) 1994  Dirk Uwe Zoller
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
 * This file is version 0.9.8 of 11-Oct-94
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de:/pub/languages/forth/pfe-VERSION.tar.gz
 * or	sunsite.unc.edu:/pub/languages/forth/pfe-VERSION.tar.gz
 * or	ftp.cygnus.com:/pub/forth/pfe-VERSION.tar.gz
 *
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * help.h --- declarations for FORTH online help utilities.
 * (duz 13Sep94)
 */

#ifndef __HELP_H
#define __HELP_H

#include <limits.h>

#ifndef PATH_LENGTH		/* suggested by Andrew Houghton */

# ifdef _POSIX_PATH_MAX
#   define PATH_LENGTH _POSIX_PATH_MAX
# else
#   ifdef MAXPATHLEN
#     define PATH_LENGTH MAXPATHLEN
#   else
#     ifdef PATH_MAX
#	define PATH_LENGTH PATH_MAX
#     else
#	define PATH_LENGTH 256
#     endif
#   endif
# endif

#endif


typedef struct hheader HHeader;	/* index file header */
typedef struct hrecord HRecord;	/* record in index file */

struct hheader
{
  char magic [4];		/* magic number */
  int nfiles;			/* how many help files are gathered */
  int nitems;			/* total items in this index */
};

struct hrecord
{
  char name [32];		/* name of the definition */
  int fidx;			/* index of file, see head */
  fpos_t pos;			/* position in file */
};

extern int optopt;		/* declaration missing in stdlib.h */
				/* on at least FreeBSD and AIX. Why? */
extern char *progname;

void fatal (const char *msg, ...);
void sys_error (void);
void file_error (const char *fn);
void read_help_index (const char *fn);
void print_help (const char *name);
void *xalloc (int n, size_t len);

#ifndef NEW
#define NEW(P,N) (P) = xalloc (N, sizeof *(P))
#endif

#endif
