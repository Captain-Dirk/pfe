/*-
 * missing.h ---	Declarations sometimes missing.
 *			This file is included after all system includes.
 * (duz 03Nov94)
 *
 * $Id: missing.h,v 1.1.1.1 1997/01/19 20:28:45 duz Exp $
 */


#ifndef STDIN_FILENO
# define STDIN_FILENO 0
#endif
#ifndef STDOUT_FILENO
# define STDOUT_FILENO 1
#endif
#ifndef STDERR_FILENO
# define STDERR_FILENO 2
#endif


#ifndef SEEK_SET
# define SEEK_SET 0		/* Set file pointer to "offset" */
#endif
#ifndef SEEK_CUR
# define SEEK_CUR 1		/* Set file pointer to current plus "offset" */
#endif
#ifndef SEEK_END
# define SEEK_END 2		/* Set file pointer to EOF plus "offset" */
#endif


#ifndef F_OK
# define F_OK 0
#endif
#ifndef X_OK
# define X_OK 1
#endif
#ifndef W_OK
# define W_OK 2
#endif
#ifndef R_OK
# define R_OK 4
#endif

#ifndef S_IREAD
# define S_IREAD S_IRUSR
#endif
#ifndef S_IWRITE
# define S_IWRITE S_IWUSR
#endif
#ifndef S_IEXEC
# define S_IEXEC S_IXUSR
#endif


#ifndef isascii
# define isascii(X) ((unsigned char)(X) < 0x80)
#endif


#ifndef EPERM
# define EPERM -1
#endif


#if defined WC_OS2V2 && !defined SIG_ACK
# define SIG_ACK ((void (*)(int))4)
#endif
