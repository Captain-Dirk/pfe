/* config.h file for compiling with VC++ 4.2 for Win32 console app. */

#define HOST_SYSTEM "Win32"

/* This is reported by check_c.exe */
#define CELL_TYPE int
#define HALF_CELL_TYPE short
#define HIGHBYTE_FIRST 0
#define CELLSIZE 4
#define SFLOATSIZE 4
#define DFLOATSIZE 8
#define CELL_ALIGN 4
#define SFLOAT_ALIGN 4
#define DFLOAT_ALIGN 8

/* The following include files seem to exist in MSDEV\INCLUDE. */
#define HAVE_SYS_TYPES_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_UTIME_H 1
#define HAVE_FCNTL_H 1
#define HAVE_DIRECT_H 1
#define HAVE_PROCESS_H 1
#define HAVE_IO_H 1
#define HAVE_DOS_H 1
#define HAVE_MEMORY_H 1
#define HAVE_LOCALE_H 1
#define HAVE_CONIO_H 1

/* Obviously. */
#define DOS_FILENAMES 1
#define IBMPC_CHARSET 1

/* Other stuff I figured out by try and error. */
#define eXit(X) exit(X)
double acosh (double);
double asinh (double);
double atanh (double);
#define pow10(X) (pow (10.0, X))
#define HAVE_MEMMOVE 1
#define HAVE_REMOVE 1
#define HAVE_RENAME 1
int access (const char *fn, int how);
#define HAVE_STAT 1
#define HAVE_FSTAT 1
#define HAVE_FILENO 1
