/*****************************************************************************/
/*  This is a preliminary version. It's provided for evaluation and comment  */
/*  only. It's updated weekly!						     */
/*****************************************************************************/
/*									     */
/*  This file belongs to the portable Forth-Environment written in C.	     */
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
/*  This file is version 0.7.6 of 09-Aug-93.				     */
/*  Check for the latest version of this package via anonymous ftp at	     */
/*									     */
/*		roxi.rz.fht-mannheim.de					     */
/*		/pub/unix/languages/ef-VERSION.tar.z			     */
/*									     */
/*  Thank You.								     */
/*									     */
/*****************************************************************************/
/*
 * efconst.h ---	constants determining size of system
 * (duz 09Jul93)
 */

#ifndef __EFCONST_H
#define __EFCONST_H

/* Configuration defaults, change to taste */

#define	TOTAL_SIZE	0x80000	/* size of system altogether */
#define STACK_SIZE	0	/* 0 -> TOTAL_SIZE / 8 */
#define FLT_STACK_SIZE	0	/* 0 -> TOTAL_SIZE / 16 */
#define RET_STACK_SIZE	0	/* 0 -> TOTAL_SIZE / 16 */
#define MAX_FILES	0x10	/* maximum number of open files */
#define MIN_HOLD	0x100	/* minimum space for <# # #S HOLD #> etc. */
#define MIN_PAD		0x400	/* minimum free space in PAD */
#define POCKET_SIZE	0x400	/* string buffer for interpretation of S" */
#define HISTORY_SIZE	0x1000	/* size of command line history buffer */
#define	ORDER_LEN	16	/* maximum word lists in search order */
#define LD_LOCALS	5	/* 2^n is number of local variables allowed */
#define LD_THREADS	5	/* 2^n is number of threads in words list */
#define	INTR_KEY	''	/* which key should send a SIG_INT */
#define	QUIT_KEY	''	/* which key should send a SIG_QUIT */
#define	SUSP_KEY	''	/* which key should send a SIGTSTP */
#define EDITOR_IS	"emacs"	/* preferred editor for text files */
#define LOWER_CASE	1	/* allow "dup" to find "DUP" */

#define LOGNAME		"you"	/* if your machine has no env-variable */
				/* LOGNAME, put your name here */
#define ED_TABW		4	/* width of tab steps in block editor */

/* other constants, do not change! */

#define VERSION		"0.7.6"
#define DATE		"09-Aug-93"

#ifdef TRUE
#undef TRUE
#endif

#ifdef FALSE
#undef FALSE
#endif

#define	TRUE		((Cell)-1)
#define	FALSE		((Cell)0)

#define	SMUDGED		0x20	/* these bits are flags in */
#define	IMMEDIATE	0x40	/* the count byte of a definition */

#define	TIB_SIZE	0x100	/* size of terminal input buffer */
#define	BPBUF		0x400	/* bytes per block */

#define MAX_LOCALS	(1<<LD_LOCALS)
#define THREADS		(1<<LD_THREADS)

#define	HXSTR		"%08X"	/* used by .S and DUMP */
#define	DCSTR		"%10d"

#if BIG_ENDIAN	/* some magic numbers to assure proper arguments on stack */

#define EXCEPTION_MAGIC	0x58435054 /* 'XCPT' exception */
#define INPUT_MAGIC	0x5356494E /* 'SVIN' saved input */

#define DEST_MAGIC	0x44455354 /* was wohl? */
#define ORIG_MAGIC	0x4F524947
#define LOOP_MAGIC	0x4C4F4F50
#define CASE_MAGIC	0x43415345
#define OF_MAGIC	0X4F464F46

#else

#define EXCEPTION_MAGIC	0x54504358
#define INPUT_MAGIC	0x4E495653

#define DEST_MAGIC	0x54534544
#define ORIG_MAGIC	0x4749524F
#define LOOP_MAGIC	0x504F4F4C
#define CASE_MAGIC	0x45415343
#define OF_MAGIC	0X464F464F

#endif

/* some THROW codes */

#define	THROW_ABORT		-1
#define	THROW_ABORT_QUOTE	-2
#define	THROW_STACK_OVER	-3
#define	THROW_STACK_UNDER	-4
#define	THROW_RSTACK_OVER	-5
#define	THROW_RSTACK_UNDER	-6
#define	THROW_ARG_TYPE		-12
#define	THROW_UNDEFINED		-13
#define	THROW_COMPILE_ONLY	-14
#define THROW_INVALID_FORGET	-15
#define	THROW_ZERO_NAME		-16
#define	THROW_PICNUM_OVER	-17
#define	THROW_PARSE_OVER	-18
#define	THROW_NAME_TOO_LONG	-19
#define	THROW_UNSUPPORTED	-21
#define	THROW_CONTROL_MISMATCH	-22
#define	THROW_COMPILER_NESTING	-29
#define	THROW_INVALID_NAME	-32
#define	THROW_BLOCK_READ	-33
#define	THROW_BLOCK_WRITE	-34
#define	THROW_INVALID_BLOCK	-35
#define THROW_FILE_ERROR	-37
#define THROW_FILE_NEX		-38
#define THROW_UNEXPECTED_EOF	-39
#define	THROW_FSTACK_OVER	-44
#define	THROW_FSTACK_UNDER	-45
#define	THROW_CURRENT_DELETED	-47
#define	THROW_SEARCH_OVER	-49
#define	THROW_SEARCH_UNDER	-50
#define THROW_IF_ELSE		-58

#endif
