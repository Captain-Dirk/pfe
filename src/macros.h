/*-
 * macros.h ---		Macro definitions for the portable forth environment.
 * (duz 09May93)
 *
 * $Id: macros.h,v 1.1.1.1 1997/01/19 20:28:45 duz Exp $
 */

#ifndef __MACROS_H
#define __MACROS_H

#ifndef __CONFIG_H
#include "config.h"
#endif

#ifndef __CONST_H
#include "const.h"
#endif

#ifndef CHAR_BIT
#include <limits.h>
#endif

#define NORETURN	__attribute__((noreturn))
#define CONST		__attribute__((const))
#define PRINTF(FMT,RST)	__attribute__((format (printf, FMT, RST)))
#ifdef __i386__
#define _fast		__attribute__((regparm(3), stdcall))
#else
#define _fast
#endif

/* make gnu-c attributes invisible to other compilers than gcc 2.7 or later */
#if __GNUC__ < 2 || __GNUC__ == 2 && __GNUC_MINOR__ < 7
#define __attribute__(X)
#endif

/* determines the dimension of any given vector */
#define DIM(X)		((int)(sizeof (X) / sizeof *(X)))
/* wipe any given vector X */
#define ZERO(X)		(memset ((X), 0, sizeof (X)))
/* copy any given vector Y to X */
#define COPY(X,Y)	(memcpy ((X), (Y), sizeof (X)))
/* return the byte offset of a given component to beginning of structure: */
#define OFFSET_OF(S,C)	((char *)&(((S *)0)->C) - (char *)0)

/* inc/decrement, push/pop of arbitrary types with arbitrary pointers */
#if defined __GNUC__ && !defined __STRICT_ANSI__ && !defined __cplusplus
/* Use non-ANSI extensions avoiding address-of operator, P may be a global */
/* register variable. (Casts as lvalues are gone since gcc 4.0.) */
#define INC(P,T)	({ T *p__ = (T *)(P); (P) = (void *)(p__ + 1); p__; })
#define DEC(P,T)	({ T *p__ = (T *)(P) - 1; (P) = (void *)p__; p__; })
#define ADD(P,N)	((P) = (void *)((char *)(P) + (N)))
#elif defined MSDOS
#define INC(P,T)	(((T *huge)(P))++)
#define DEC(P,T)	(--((T *huge)(P)))
#define ADD(P,N)	((char *huge)(P) += (int)(N))
#else
/* Force (or fool) ANSI-C to do typecast's it normally refuses by */
/* casting pointers, not objects, then reference the casted pointers: */
#define INC(P,T)	((*(T **)&(P))++)
#define DEC(P,T)	(--(*(T **)&(P)))
#define ADD(P,N)	(*(char **)&(P) += (N))
#endif

#define POP(T,P,X)	((X) = *INC (P, T))
#define PUSH(T,X,P)	(*DEC (P, T) = (X))

/* useful shortcuts */

#ifdef OLDCPP
#define STRING(X)	"X"
#define APPEND(X,Y)	X/**/Y
#else
#define STRING(X)	#X
#define APPEND(X,Y)	X##Y
#endif
#define STRING1(X)	STRING(X)

#define code(X)		void APPEND(X,_) (void)	/* declare a primitive */
#define Code(X)		static code (X)		/* declare a local primitive */

#define NFA		(to_name (W))
#define CFA		(W)
#define PFA		((Cell *)&W [1])

#define	FLAG(X)		((X) ? TRUE : FALSE)

#define BITSOF(X)	((int)(sizeof (X) * CHAR_BIT))
#define CELLBITS	BITSOF (Cell)
#define HALFCELL	(BITSOF (Cell) >> 1)
#define HIGHBIT(X)	((X) >> (BITSOF (X) - 1))

#define CELL_MAX	((Cell)((uCell)-1 >> 1))
#define UCELL_MAX	((uCell)-1)

#define RP		((Cell *)rp)
#define RPUSH(X)	PUSH (Cell, X, rp)
#define RPOP(X)		POP (Cell, rp, X)
#if 0
#define	BRANCH		ADD (ip, *(Cell *)ip)
#else
#define	BRANCH		(ip = (Xt*)*ip)
#endif
#define SKIP_STRING	ADD (ip, aligned (*(Byte *)ip + 1))
#define ALIGNED(P)	(((size_t)(P) & (CELL_ALIGN - 1)) == 0)
#define DFALIGNED(P)	(((size_t)(P) & (DFLOAT_ALIGN - 1)) == 0)
#define SFALIGNED(P)	(((size_t)(P) & (SFLOAT_ALIGN - 1)) == 0)

#define PAD		((char *)DP + MIN_HOLD)
#define	DEPTH		(memtop.stk - sp)
#define	COMMA(X)	(*(Cell *)DP = (Cell)(X), INC (DP, Cell))
#define FCOMMA(F)	(*(double *)DP = (F), INC (DP, double))

#define UDDOTR(UD,W,BUF) outs(str_ud_dot_r(UD, &(BUF) [sizeof (BUF)], W, BASE))
#define DDOTR(D,W,BUF)	outs (str_d_dot_r (D,  &(BUF) [sizeof (BUF)], W, BASE))
#define DOT(N,BUF)	outs (str_dot (N, &(BUF) [sizeof (BUF)], BASE))

/* long <-> dCell conversion macros, won't work on 16 bit machines */
#define UL2UDC(UL, UDC)	((UDC).hi = 0, (UDC).lo = (uCell)(UL))
#define UDC2UL(HI, LO)	(LO)

/* Given a Cell or dCell these macros access the half cell components of it: */
/* (yes yes this is non ANSI C but it works) */
#define	W0(X)		(((Cell_map *)&(X))->hi)
#define	W1(X)		(((Cell_map *)&(X))->lo)

#define	D0(X)		W0((X).hi)
#define	D1(X)		W1((X).hi)
#define	D2(X)		W0((X).lo)
#define	D3(X)		W1((X).lo)

#define CELL(HI,LO)	((Cell)(HI) << HALFCELL | (LO))

#endif /* __MACROS_H */
