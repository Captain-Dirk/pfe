/*-
 * help.h ---		Declarations for FORTH online help utilities.
 * (duz 13Sep94)
 *
 * $Id: help.h,v 1.1.1.1 1997/01/19 20:28:45 duz Exp $
 */

#ifndef __HELP_H
#define __HELP_H

#include <limits.h>


typedef struct Hheader HHeader;	/* index file header */
typedef struct Hrecord HRecord;	/* record in index file */

struct Hheader
{
  char magic [4];		/* magic number */
  int nfiles;			/* how many help files are gathered */
  int nitems;			/* total items in this index */
};

struct Hrecord
{
  char name [32];		/* name of the definition */
  int fidx;			/* index of file, see head */
  long pos;			/* position in file */
};

extern char *progname;

void fatal (const char *msg, ...);
void sys_error (void);
void file_errorz (const char *fn);
void read_help_index (const char *pn, const char *fn);
void print_help (const char *name);

#if defined STANDALONE
void *xalloc (size_t size);
#endif

#endif
