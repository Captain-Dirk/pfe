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
 * This file is version 0.8.4 of 24-Aug-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.z
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * efmacros.h ---	some handy definitions I'm tired to repeat everytime
 * (duz 09May93)
 */

#ifndef __MACROS_H
#define __MACROS_H

#ifndef __SYSDEP_H
#include "sysdep.h"
#endif

/* determines the dimension of any given vector */
#define DIM(X)		(sizeof (X) / sizeof *(X))
/* wipe any given variable */
#define ZERO(X)		(memset (&(X), 0, sizeof (X)))
/* copy to any given variable */
#define COPY(X,Y)	(memcpy (&(X), &(Y), sizeof (X)))
/* allocate N items of arbitrary type and assign the pointer to them to P */
#define NEW(P,N)	((P) = malloc (sizeof *(P) * (N)))

/* inc/decrement, push/pop of arbitrary types with arbitrary pointers */

#define INC(P,T)	((*(T **)&(P))++)
#define DEC(P,T)	(--(*(T **)&(P)))
#define ADD(P,N)	(*(char **)&(P) += (N))

#define POP(T,P,X)	((X) = *INC (P, T))
#define PUSH(T,X,P)	(*DEC (P, T) = (X))

/* useful shortcuts */

#define BITSOF(X)	((int)(sizeof (X) * CHAR_BIT))
#define CELLBITS	BITSOF (Cell)
#define WORDBITS	BITSOF (Word)
#define HIGHBIT(X)	((X) >> (BITSOF (X) - 1))

#define RP		((Cell *)rp)
#define RPUSH(X)	PUSH (Cell, X, rp)
#define RPOP(X)		POP (Cell, rp, X)
#define	BRANCH		ADD (ip, *(Cell *)ip)
#define ALIGNED(P)	(((size_t)(P) & (CELL_ALIGN - 1)) == 0)
#define DFALIGNED(P)	(((size_t)(P) & (DFLOAT_ALIGN - 1)) == 0)
#define SFALIGNED(P)	(((size_t)(P) & (SFLOAT_ALIGN - 1)) == 0)

#define PAD		((char *)sys.dp + MIN_HOLD)
#define	DEPTH		(memtop.stk - sp)
#define	COMMA(X)	(*(Cell *)sys.dp = (Cell)(X), INC (sys.dp, Cell))
#define FCOMMA(F)	(*(double *)sys.dp = (F), INC (sys.dp, double))

#define	PROVIDE_CFA(X)	code (X); pcode X##_cfa = X##_
#define COMPILE(X)	COMMA (&X##_cfa)

#define EXECUTE(X)	(w = (CFA)(X),(**w++) ())

#define	FLAG(X)		((X) ? TRUE : FALSE)
#define IN		(sys.in)
#define SRC		(IN.srcid)
#define SRCF		((File *)SRC)
#define BLKF		(IN.blkf)

/* Given a Cell or dCell these macros access the 16 bit components: */

#define	W0(X)		(((Cmap *)&(X))->hi)
#define	W1(X)		(((Cmap *)&(X))->lo)

#define	D0(X)		W0((X).hi)
#define	D1(X)		W1((X).hi)
#define	D2(X)		W0((X).lo)
#define	D3(X)		W1((X).lo)

#define CELL(W0,W1)	((W0) << CELLBITS / 2 | (W1))

#endif /* __MACROS_H */
