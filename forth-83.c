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
 * forth-83.c ---	Compatiblity with the FORTH-83 standard.
 *
 * All FORTH-83-Standard words are included here that are not in the
 * dpANS already.
 * Only some of the "uncontrolled reference words" are omitted.
 *
 * (duz 08Aug93)
 */

#include "sysdep.h"

#include <stdlib.h>
#include <errno.h>
#include <string.h>

#include "ef.h"
#include "support.h"


/*****************************************************************************/
/* required word set							     */
/*****************************************************************************/

Code (two_plus)			/* 2+ */
{
	*sp += 2;
}

Code (two_minus)		/* 2- */
{
	*sp -= 2;
}

Code (compile)			/* COMPILE */
{
	compile ();
	bracket_compile_();
}
COMPILES (compile, postpone_execution);

void
vocabulary_runtime (void)
{
	sys.context [0] = (Wordl *)w;
}

Code (vocabulary)		/* VOCABULARY */
{
	header (vocabulary_runtime, 0);
	word_list ();
}


/*****************************************************************************/
/* system extension word set						     */
/*****************************************************************************/

code (backward_mark)		/* <MARK */
{
	question_comp_();
	*--sp = (Cell)sys.dp;
}

code (backward_resolve)		/* <RESOLVE */
{
	question_comp_();
	COMMA ((char *)*sp++ - (char *)sys.dp);
}

code (forward_mark)		/* MARK> */
{
	backward_mark_();
	INC (sys.dp, Cell);
}

code (forward_resolve)		/* RESOLVE> */
{
	question_comp_();
	*(Cell *)*sp = (char *)sys.dp - (char *)*sp;
	sp++;
}


/*****************************************************************************/
/* Controlled reference words						     */
/*****************************************************************************/

Code (next_block)		/* --> */
{
	question_loading_();
	refill ();
}

Code (k)			/* K (3rd loop index) */
{
	*--sp = RP [6] + RP [7];
}

Code (octal)			/* OCTAL */
{
	sys.base = 8;
}

Code (s_p_fetch)		/* SP@ */
{
	void *p = sp;
	*--sp = (Cell)p;
}


/*****************************************************************************/
/* Some uncontrolled reference words					     */
/*****************************************************************************/

Code (store_bits)		/* !BITS */
{
	uCell mask = sp [0];
	uCell *ptr = (uCell *)sp [1];
	uCell bits = sp [2];
	sp += 3;
	*ptr = (*ptr & ~mask) | (bits & mask);
}

Code (power)			/* ** (raise second to top power) */
{
	Cell i = *sp++;
	Cell n = *sp, m;

	for (m = 1; --i >= 0; m *= n);
	*sp = m;
}

Code (byte_swap)		/* >< */
{
	Byte *p = (Byte *)sp
#if BIG_ENDIAN
		+ 2
#endif
		, h;

	h = p [1];
	p [1] = p [0];
	p [0] = h;
}

Code (byte_swap_move)		/* >MOVE< */
{
	Byte *p = (Byte *)sp [2];
	Byte *q = (Byte *)sp [1];
	Cell n = sp [0];

	sp += 3;
	for ( ; n > 0; n -= 2)
	{
		q [1] = p [0];
		q [0] = p [1];
		p += 2;
		q += 2;
	}
}

Code (fetch_bits)		/* @BITS */
{
	sp [1] = *(Cell *)sp [1] & sp [0];
	sp++;
}

/*****************************************************************************/
/* Search order specification and control				     */
/*****************************************************************************/

Code (seal)			/* SEAL */
{
	Wordl **w;

	for (w = sys.context; w <= &sys.only; w++)
		if (*w == sys.only)
			w = NULL;
}


/*****************************************************************************/
/* Definition field address conversion operators			     */
/*****************************************************************************/

Code (to_name)			/* >NAME */
{
	*sp = (Cell)to_name ((CFA)*sp);
}

Code (to_link)			/* >LINK */
{
	*sp = (Cell)to_link ((CFA)*sp);
}

Code (body_from)		/* BODY> */
{
	*sp = (Cell)BODY_FROM (*sp);
}

Code (name_from)		/* NAME> */
{
	*sp = (Cell)name_from ((char *)*sp);
}

Code (link_from)		/* LINK> */
{
	*sp = (Cell)link_from ((char **)*sp);
}

Code (l_to_name)		/* L>NAME */
{
	*sp = (Cell)link_to_name ((char **)*sp);
}

Code (n_to_link)		/* N>LINK */
{
	*sp = (Cell)name_to_link ((char *)*sp);
}


LISTWORDS (forth_83) =
{
/* FORTH-83 required word set */
	CO ("2+",		two_plus),
	CO ("2-",		two_minus),
	CO ("?TERMINAL",	key_question),
	CS ("COMPILE",		compile),
	CO ("NOT",		invert),
	CO ("VOCABULARY",	vocabulary),
/* FORTH-83 system extension word set */
	CO ("<MARK",		backward_mark),
	CO ("<RESOLVE",		backward_resolve),
	CO ("MARK>",		forward_mark),
	CO ("RESOLVE>",		forward_resolve),
	CO ("BRANCH",		if_execution),
	CO ("?BRANCH",		else_execution),
	SV ("CONTEXT",		sys.context),
	SV ("CURRENT",		sys.current),
/* FORTH-83 controlled reference words */
	CI ("-->",		next_block),
	CO ("INTERPRET",	interpret),
	CO ("K",		k),
	CO ("OCTAL",		octal),
	CO ("SP@",		s_p_fetch),
/* FORTH-83 uncontrolled reference words */
	CO ("!BITS",		store_bits),
	CO ("@BITS",		fetch_bits),
	CO ("><",		byte_swap),
	CO (">MOVE<",		byte_swap_move),
	CO ("**",		power),
	SV ("DPL",		sys.dpl),
/* FORTH-83 Search order specification and control */
	CO ("SEAL",		seal),
/* FORTH-83 definition field address conversion operators */
	CO ("BODY>",		body_from),
	CO (">LINK",		to_link),
	CO ("LINK>",		link_from),
	CO (">NAME",		to_name),
	CO ("NAME>",		name_from),
	CO ("L>NAME",		l_to_name),
	CO ("N>LINK",		n_to_link)
};
COUNTWORDS (forth_83, "FORTH-83 compatibility");
