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
