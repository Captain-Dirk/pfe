/*-
 * virtual.h ---	Declares types and variables of the virtual machine.
 * (duz 09Oct94)
 *
 * $Id: virtual.h,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $
 */

/* *INDENT-OFF* */

#ifndef __VIRTUAL_H
#define __VIRTUAL_H

/* First the register assignments if GNU-C is used. ======================== */

#if !defined __GNUC__ || defined  __STRICT_ANSI__ || defined __cplusplus
# undef USE_REGS
#endif

#ifdef USE_REGS
# if defined AIX1

#   define REGIP "%ebx"

# elif defined Linux || defined FreeBSD || defined EMX || defined NeXTstep

#   define REGIP "%ebx"
#   define REGSP "%ebp"

# elif defined AIX3

#   define REGIP "13"
#   define REGSP "14"
#   define REGRP "15"
#   define REGW  "16"
#   define REGLP "17"
#   define REGFP "18"

# elif defined HPUX68K

#   define REGIP "%a3"
#   define REGSP "%a4"
#   define REGRP "%a5"
#   define REGW  "%d4"
#   define REGLP "%d5"

# elif defined HPUXRISC

#   define REGIP "%r13"
#   define REGSP "%r14"
#   define REGRP "%r15"
#   define REGW  "%r16"
#   define REGLP "%r17"
#   define REGFP "%r18"

# elif defined ULTRIX

#   define REGIP "$18"
#   define REGSP "$19"
#   define REGRP "$20"
#   define REGW  "$21"
#   define REGLP "$22"
#   define REGFP "$23"

# elif defined OSF1

#   define REGIP "$10"
#   define REGSP "$11"
#   define REGRP "$12"
#   define REGW  "$13"
#   define REGLP "$14"
#   define REGFP "$15"

# else

#   undef USE_REGS

# endif
#endif


/* The basic types: ======================================================== */

typedef CELL_TYPE		Cell;	/* a stack item */
typedef unsigned CELL_TYPE	uCell;	/* dito unsigned */
typedef struct
	{ Cell hi; uCell lo; }	dCell;	/* dito, double precision signed */
typedef struct
	{ uCell hi, lo; }	udCell;	/* dito, double precision unsigned */

typedef unsigned HALF_CELL_TYPE	hCell;	/* a smaller unsigned number */

typedef void (*pCode) (void);		/* pointer to executable code */
typedef pCode *Xt;			/* type of the "execution token" */

typedef struct { Cell	quot, rem; } fdiv_t;
typedef struct { uCell	quot, rem; } udiv_t;

typedef struct				/* "map" of a Cell */
{
#if HIGHBYTE_FIRST
  hCell	hi, lo;
#else
  hCell	lo, hi;
#endif
} Cell_map;


/* Virtual machine registers, declared as variables: ======================= */

#ifdef REGIP			/* the instruction pointer */
register Xt *	ip asm (REGIP);
#else
extern Xt *	ip;
#endif

#ifdef REGW			/* used inside the inner interpreter */
register Xt	W asm (REGW);
#else
# ifdef REGIP
#   define W	(ip [-1])
# else
extern Xt	W;
# endif
#endif

#ifdef REGSP			/* the stack pointer */
register Cell *	sp asm (REGSP);
#else
extern Cell *	sp;
#endif

#ifdef REGRP			/* the return stack pointer */
register Xt **	rp asm (REGRP);
#else
extern Xt **	rp;
#endif

#ifdef REGLP			/* pointer to local variables */
register Cell *	lp asm (REGLP);
#else
extern Cell *	lp;
#endif

#ifdef REGFP			/* the floating point stack pointer */
register double *fp asm (REGFP);
#else
extern double *	fp;
#endif


#endif /* ndef __VIRTUAL_H */
