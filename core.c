/* This file is version 0.7.4a of 04-Aug-93 */
/*****************************************************************************/
/* This is a preliminary version. It's provided for evaluation and comment   */
/* only. It's updated weekly!						     */
/*****************************************************************************/
/*									     */
/*  This file belongs to portable Forth-Environment, written in C.	     */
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
/*  Check for the latest version of this package via anonymous ftp at	     */
/*									     */
/*		roxi.rz.fht-mannheim.de					     */
/*		/pub/unix/languages/ef-VERSION.tar.z			     */
/*									     */
/*  Thank You.								     */
/*									     */
/*****************************************************************************/
/*
 * core.c ---		Core words and Core extension words
 * (duz 09Jul93)
 */

#include "missing.h"

#include <string.h>
#include <limits.h>
#include <float.h>

#include "term.h"
#include "ef.h"
#include "dblsub.h"
#include "support.h"


/*****************************************************************************/
/* Core Words								     */
/*****************************************************************************/

Code (store)
{
	*(Cell *)sp [0] = sp [1];
	sp += 2;
}

Code (number_sign)
{
	dCell base;
	ddiv_t res;

	base.lo = sys.base;
	base.hi = 0;
	res = uddiv (*(dCell *)sp, base);
	*(dCell *)sp = res.quot;
	hold (num2dig (res.rem.lo));
}

code (number_sign_greater)
{
	sp [1] = (Cell)sys.hld;
	sp [0] = (Cell)(PAD - sys.hld);
}

code (number_sign_s)
{
	do number_sign_();
	while (sp [0] || sp [1]);
}

Code (tick)
{
	tick ((CFA *)--sp);
}

Code (paren)
{
	char *p;
	uCell n;

	switch (sys.srcid)
	{
	case -1:
	case 0:
		parse (')', &p, &n);
		break;
	default:
		while (!parse (')', &p, &n) && refill ());
		break;
	}
}

Code (star)
{
	sp [1] = sp [0] * sp [1];
	sp++;
}

Code (star_slash)
{
	fdiv_t res = fmdiv (mmul (sp [2], sp [1]), sp [0]);
	sp += 2;
	sp [0] = res.quot;
}

Code (star_slash_mod)
{
	*(fdiv_t *)&sp [1] = fmdiv (mmul (sp [2], sp [1]), sp [0]);
	sp++;
}

Code (plus)
{
	sp [1] += sp [0];
	sp++;
}

Code (plus_store)
{
	*(Cell *)sp [0] += sp [1];
	sp += 2;
}

Code (plus_loop)
{
	question_pairs (3);
	COMPILE (plus_loop);
	forward_resolve_();
}

Code (comma)
{
	Cell *p = (Cell *)sys.dp;
	INC (sys.dp, Cell);
	*p = *sp++;
}

Code (minus)
{
	sp [1] -= sp [0];
	sp++;
}

code (dot)
{
	s_to_d_();
	d_dot_();
}

Code (dot_quote)
{
	question_comp_();
	COMPILE (dot_quote);
	alloc_parsed_string ('"');
}

Code (slash)
{
	fdiv_t res = fdiv (sp [1], sp [0]);
	*++sp = res.quot;
}

Code (slash_mod)
{
	*(fdiv_t *)sp = fdiv (sp [1], sp [0]);
}

Code (zero_less)
{
	*sp = FLAG (*sp < 0);
}

Code (zero_equal)
{
	*sp = FLAG (*sp == 0);
}

Code (one_plus)
{
	++*sp;
}

Code (one_minus)
{
	--*sp;
}

Code (two_store)
{
	*(dCell *)*sp = *(dCell *)&sp [1];
	sp += 3;
}

Code (two_star)
{
	*sp <<= 1;
}

Code (two_slash)
{
	*sp >>= 1;
}

Code (two_fetch)
{
	dCell *p = (dCell *)*sp--;
	*(dCell *)sp = *p;
}

Code (two_drop)
{
	sp += 2;
}

Code (two_dup)
{
	sp -= 2;
	sp [0] = sp [2];
	sp [1] = sp [3];
}

Code (two_over)
{
	sp -= 2;
	sp [0] = sp [4];
	sp [1] = sp [5];
}

Code (two_swap)
{
	Cell h;
	h = sp [0];
	sp [0] = sp [2];
	sp [2] = h;
	h = sp [1];
	sp [1] = sp [3];
	sp [3] = h;
}

Code (colon)
{
	question_exec_();
	header (colon_runtime, SMUDGED);
	store_csp_();
	sys.state = TRUE;
	sys.locals = NULL;
}

Code (semicolon)
{
	question_comp_();
	exit_();
	sys.locals = NULL;
	question_csp_();
	sys.state = FALSE;
	unsmudge_();
}

Code (less_than)
{
	sp [1] = FLAG (sp [1] < sp [0]);
	sp++;
}

code (less_number_sign)
{
	sys.hld = PAD;
}

Code (equals)
{
	sp [1] = FLAG (sp [1] == sp [0]);
	sp++;
}

Code (greater_than)
{
	sp [1] = FLAG (sp [1] > sp [0]);
	sp++;
}

Code (to_body)
{
	*sp = (Cell)TO_BODY (*sp);
}

Code (to_number)
{
	sp [1] = (Cell)to_number (
			(char *)sp [1],
			(uCell *)&sp [0],
			(dCell *)&sp [2]);
}

Code (to_r)
{
	RPUSH (*sp++);
}

Code (question_dupe)
{
	if (*sp)
		--sp, sp [0] = sp [1];
}

code (fetch)
{
	*sp = *(Cell *)*sp;
}

Code (abort)
{
	throw (-1);
}

Code (abort_quote)
{
	question_comp_();
	COMPILE (abort_quote);
	alloc_parsed_string ('"');
}

Code (abs)
{
	if (*sp < 0)
		*sp = -*sp;
}

Code (accept)
{
	sp [1] = accept ((char *)sp [1], sp [0]);
	sp += 1;
}

code (align)
{
	while (!ALIGNED (sys.dp))
		*sys.dp++ = 0;
}

code (aligned)
{
	*sp = aligned (*sp);
}

Code (allot)
{
	sys.dp += *sp++;
}

Code (and)
{
	sp [1] &= sp [0];
	sp++;
}

Code (begin)
{
	backward_mark_();
	*--sp = 1;
}

Code (c_store)
{
	*(char *)sp [0] = sp [1];
	sp += 2;
}

Code (c_comma)
{
	*sys.dp++ = (Byte)*sp++;
}

Code (c_fetch)
{
	*sp = *(char *)*sp;
}

Code (cell_plus)
{
	*sp += sizeof (Cell);
}

Code (cells)
{
	*sp *= sizeof (Cell);
}

Code (char)
{
	char *p;
	uCell n;

	parse (' ', &p, &n);
	if (n == 0)
		throw (THROW_INVALID_NAME);
	*--sp = *(Byte *)p;
}

Code (char_plus)
{
	*sp += sizeof (char);
}

Code (chars)
{
	/* *sp *= sizeof (char); */
}

Code (constant)
{
	header (constant_runtime, 0);
	COMMA (*sp++);
}

Code (count)
{
	Byte *p = (Byte *)(*sp)++;
	*--sp = *p;
}

code (cr)
{
	outc ('\n');
	sys.out = 0;
	sys.lines++;
}

Code (create)
{
	header (create_runtime, 0);
}

code (decimal)
{
	sys.base = 10;
}

Code (depth)
{
	size_t n = memtop.stack - sp;
	*--sp = n;
}

Code (do)
{
	question_comp_();
	COMPILE (do);
	forward_mark_();
	*--sp = 3;
}

Code (does)
{
	question_comp_();
	question_csp_();
	COMPILE (does);
	sys.locals = NULL;
}

code (drop)
{
	sp++;
}

Code (dupe)
{
	--sp;
	sp [0] = sp [1];
}

Code (else)
{
	question_pairs (2);
	COMPILE (branch);
	ahead_();
	rot_();
	forward_resolve_();
}

Code (emit)
{
	outc ((char)*sp++);
}

Code (environment_query)
{
	static struct
	{
		char	*str;
		Cell	val;
	}
	env [] =
	{
		{ "/COUNTED-STRING",	UCHAR_MAX },
		{ "/HOLD",		MIN_HOLD },
		{ "/PAD",		MIN_PAD },
		{ "ADDRESS-UNIT-BITS",	CHAR_BIT },
		{ "CORE",		TRUE },
		{ "CORE-EXT",		TRUE },
		{ "FLOORED",		TRUE },
		{ "MAX-CHAR",		UCHAR_MAX },
		{ "MAX-N",		INT_MAX },
		{ "MAX-U",		UINT_MAX },
		{ "MAX-D",		0 },
		{ "MAX-UD",		0 },
		{ "STACK-CELLS",	0 },
		{ "RETURN-STACK-CELLS",	0 },
		{ "BLOCK",		TRUE },
		{ "BLOCK-EXT",		TRUE },
		{ "DOUBLE",		TRUE },
		{ "DOUBLE-EXT",		TRUE },
		{ "EXCEPTION",		TRUE },
		{ "EXCEPTION-EXT",	TRUE },
		{ "FACILITY",		TRUE },
		{ "FACILITY-EXT",	TRUE },
		{ "FILE",		TRUE },
		{ "FILE-EXT",		TRUE },
		{ "FLOATING",		TRUE },
		{ "FLOATING-EXT",	TRUE },
		{ "FLOATING-STACK",	0 },
		{ "MAX-FLOAT",		0 },
		{ "#LOCALS",		MAX_LOCALS },
		{ "LOCALS",		TRUE },
		{ "LOCALS-EXT",		TRUE },
		{ "MEMORY-ALLOC",	TRUE },
		{ "MEMORY-ALLOC-EXT",	TRUE },
		{ "TOOLS",		TRUE },
		{ "TOOLS-EXT",		TRUE },
		{ "SEARCH-ORDER",	TRUE },
		{ "SEARCH-ORDER-EXT",	TRUE },
		{ "STRING",		TRUE },
		{ "STRING-EXT",		TRUE },
	};
	char buf [30];
	int i;

	store_asciiz ((char *)sp [1], sp [0], buf, sizeof buf);
	for (i = 0; i < DIM (env); i++)
		if (strcmp (buf, env [i].str) == 0)
			break;
	++sp;
	switch (i)
	{
	case DIM (env):
		*sp = FALSE;
		break;
	default:
		*sp = env [i].val;
		break;
	case 10:
		*  sp = UINT_MAX;
		*--sp = INT_MAX;
		break;
	case 11:
		*  sp = UINT_MAX;
		*--sp = UINT_MAX;
		break;
	case 12:
		*sp = option.stack_size;
		break;
	case 13:
		*sp = option.ret_stack_size;
		break;
	case 26:
		*sp = option.flt_stack_size;
		break;
	case 27:
		++sp;
		*--fp = DBL_MAX;
	}
	*--sp = TRUE;
}

Code (evaluate)
{
	int n = *sp++;
	char *p = (char *)*sp++;

	save_input ((Input **)&rp);
	sys.srcid = -1;
	sys.blk = 0;
	sys.tib = p;
	sys.ntib = n;
	sys.in = 0;
	interpret_();
	restore_input ((Input **)&rp);
}

Code (execute)
{
	w = (CFA)*sp++;
	(**w++) ();
}

code (exit)
{
	if (sys.state)
		if (sys.locals)
			COMPILE (local_exit);
		else
			COMPILE (exit);
	else
		ip = *rp++;
}

Code (fill)
{
	memset ((void *)sp [2], sp [0], sp [1]);
	sp += 3;
}

Code (find)
{
	char *p = (char *)*sp;

	p = find (p + 1, *p);
	if (p)
	{
		*sp = (Cell)name_from (p);
		*--sp = *p & IMMEDIATE ? 1 : -1;
	}
	else
		*--sp = 0;
}

Code (f_m_slash_mod)
{
	Cell denom = *sp++;
	*(fdiv_t *)sp = fmdiv (*(dCell *)sp, denom);
}

Code (here)
{
	*--sp = (Cell)sys.dp;
}

Code (hold)
{
	hold ((char)*sp++);
}

Code (i)
{
	*--sp = RP [0] + RP [1];
}

Code (if)
{
	question_comp_();
	COMPILE (question_branch);
	ahead_();
}

Code (immediate)
{
	*latest () |= IMMEDIATE;
}

code (invert)
{
	*sp = ~*sp;
}

Code (j)
{
	*--sp = RP [3] + RP [4];
}

Code (key)
{
	int c;
	do c = getekey ();
	while (c >= 0x100);
	*--sp = c;
}

Code (leave)
{
	ip = rp [2] - 1;
	rp += 3;
	BRANCH;
}

Code (literal)
{
	if (sys.state)
	{
		COMPILE (literal);
		COMMA (*sp++);
	}
}

Code (loop)
{
	question_pairs (3);
	COMPILE (loop);
	forward_resolve_();
}

Code (l_shift)
{
	sp [1] <<= sp [0];
	sp++;
}

Code (m_star)
{
	*(dCell *)sp = mmul (sp [0], sp [1]);
}

Code (max)
{
	if (sp [0] > sp [1])
		sp [1] = sp [0];
	sp++;
}

Code (min)
{
	if (sp [0] < sp [1])
		sp [1] = sp [0];
	sp++;
}

Code (mod)
{
	fdiv_t res = fdiv (sp [1], sp [0]);
	*++sp = res.rem;
}

Code (move)
{
	memmove ((void *)sp [1], (void *)sp [2], (size_t)sp [0]);
	sp += 3;
}

Code (negate)
{
	*sp = -*sp;
}

Code (or)
{
	sp [1] |= sp [0];
	sp++;
}

Code (over)
{
	--sp;
	sp [0] = sp [2];
}

Code (postpone)
{
	CFA xt;

	question_comp_();
	if (!(*tick (&xt) & IMMEDIATE))
		COMPILE (compile);
	COMMA (xt);
}

Code (r_from)
{
	RPOP (*--sp);
}

Code (r_fetch)
{
	*--sp = *RP;
}

Code (recurse)
{
	question_comp_();
	COMMA (name_from (latest ()));
}

Code (repeat)
{
	question_pairs (4);
	COMPILE (branch);
	swap_();
	backward_resolve_();
	forward_resolve_();
}

code (rot)
{
	Cell h = sp [2];
	sp [2] = sp [1];
	sp [1] = sp [0];
	sp [0] = h;
}

Code (r_shift)
{
	*(uCell *)&sp [1] >>= sp [0];
	sp++;
}

Code (s_quote)
{
	if (sys.state)
	{
		COMPILE (s_quote);
		alloc_parsed_string ('"');
	}
	else
	{
		char *p;
		uCell n;

		parse ('"', &p, &n);
		if (n > 255)
			n = 255;
		memcpy (membot.pocket + 1, p, n);
		membot.pocket [0] = n;
		pocket_();
	}
}

code (s_to_d)
{
	sp--;
	sp [0] = sp [1] < 0 ? -1 : 0;
}

Code (sign)
{
	if (*sp++ < 0)
		hold ('-');
}

Code (s_m_slash_rem)
{
	Cell denom = *sp++;
	*(fdiv_t *)sp = smrem (*(dCell *)sp, denom);
}

Code (source)
{
	sp -= 2;
	source ((char **)&sp [1], (Cell *)&sp [0]);
}

code (space)
{
	outc (' ');
}

code (spaces)
{
	spaces (*sp++);
}

code (swap)
{
	Cell h = sp [1];
	sp [1] = sp [0];
	sp [0] = h;
}

Code (then)
{
	question_pairs (2);
	forward_resolve_();
}

code (type)
{
	type ((char *)sp [1], sp [0]);
	sp += 2;
}

Code (u_dot)
{
	*--sp = 0;
	d_dot_();
}

Code (u_less_than)
{
	sp [1] = FLAG ((uCell)sp [1] < (uCell)sp [0]);
	sp++;
}

Code (u_m_star)
{
	*(dCell *)sp = ummul ((uCell)sp [0], (uCell)sp [1]);
}

Code (u_m_slash_mod)
{
	uCell denom = (uCell)*sp++;
	*(fdiv_t *)sp = umdiv (*(dCell *)sp, denom);
}

Code (unloop)
{
	rp += 3;
}

code (until)
{
	question_pairs (1);
	COMPILE (question_branch);
	backward_resolve_();
}

Code (variable)
{
	create_();
	COMMA (0);
}

Code (while)
{
	question_pairs (1);
	COMPILE (question_branch);
	forward_mark_();
	*--sp = 4;
}

Code (word)
{
	*sp = (Cell)word ((char)*sp);
}

Code (xor)
{
	sp [1] ^= sp [0];
	sp++;
}

Code (left_bracket)
{
	question_comp_();
	sys.state = FALSE;
}

Code (bracket_tick)
{
	question_comp_();
	tick_();
	literal_();
}

Code (bracket_char)
{
	question_comp_();
	char_();
	literal_();
}

Code (right_bracket)
{
	sys.state = TRUE;
}


/*****************************************************************************/
/* Core Extension Words							     */
/*****************************************************************************/

Code (dot_paren)
{
	char *p;
	uCell n;
	
	switch (sys.srcid)
	{
	case -1:
	case 0:
		parse (')', &p, &n);
		type (p, n);
		break;
	default:
		while (!parse (')', &p, &n))
		{
			type (p, n);
			if (!refill ())
				return;
		}
		type (p, n);
	}
}

Code (dot_r)
{
	to_r_();
	s_to_d_();
	r_from_();
	d_dot_r_();
}

Code (zero_not_equals)
{
	*sp = FLAG (*sp != 0);
}

Code (zero_greater)
{
	*sp = FLAG (*sp > 0);
}

Code (two_to_r)
{
	RPUSH (sp [1]);
	RPUSH (sp [0]);
	sp += 2;
}

Code (two_r_from)
{
	sp -= 2;
	RPOP (sp [0]);
	RPOP (sp [1]);
}

Code (two_r_fetch)
{
	sp -= 2;
	sp [0] = RP [0];
	sp [1] = RP [1];
}

Code (colon_noname)
{
	question_exec_();
	align_();
	*--sp = (Cell)sys.dp;
	COMMA (colon_runtime);
	store_csp_();
	sys.state = TRUE;
}

Code (not_equals)
{
	sp [1] = FLAG (sp [0] != sp [1]);
	sp++;
}

Code (question_do)
{
	question_comp_();
	COMPILE (question_do);
	forward_mark_();
	*--sp = 3;
}

Code (again)
{
	question_pairs (1);
	COMPILE (branch);
	backward_resolve_();
}

Code (c_quote)
{
	question_comp_();
	COMPILE (c_quote);
	alloc_parsed_string ('"');
}

Code (case)
{
	question_comp_();
	*--sp = (Cell)sys.csp;
	sys.csp = sp;
	*--sp = 5;
}

Code (compile_comma)
{
	COMMA (*sp++);
}

Code (convert)
{
	uCell n = UINT_MAX;
	sp [0] = (Cell)to_number ((char *)sp [0] + 1, &n, (dCell *)&sp [2]);
}

Code (endcase)
{
	question_pairs (5);
	COMPILE (endcase);
	while (sp < sys.csp)
		forward_resolve_();
	sys.csp = (void *)*sp++;
}

Code (endof)
{
	question_pairs (6);
	COMPILE (branch);
	forward_mark_();
	swap_();
	forward_resolve_();
	*--sp = 5;
}

Code (erase)
{
	memset ((void *)sp [1], 0, sp [0]);
	sp += 2;
}

Code (expect)
{
	expect ((char *)sp [1], sp [0]);
	sp += 2;
}

Code (hex)
{
	sys.base = 16;
}

Code (marker)
{
	header (marker_runtime, 0);
}

Code (nip)
{
	sp [1] = sp [0];
	sp++;
}

Code (of)
{
	question_pairs (5);
	COMPILE (of);
	forward_mark_();
	*--sp = 6;
}

Code (pad)
{
	*--sp = (Cell)PAD;
}

Code (parse)
{
	--sp;
	parse ((char)sp [1], (char **)&sp [1], (uCell *)&sp [0]);
}

Code (pick)			/* PICK */
{
	*sp = sp [*sp + 1];
}

Code (refill)
{
	*--sp = refill ();
}

Code (restore_input)
{
	if (*sp++ != sizeof (Input) / sizeof (Cell))
		throw (THROW_ARG_TYPE);
	restore_input ((Input **)&sp);
}

Code (roll)
{
	Cell i = *sp++;
	Cell h = sp [i];
	for (; i > 0; i--)
		sp [i] = sp [i-1];
	sp [0] = h;
}

Code (save_input)
{
	save_input ((Input **)&sp);
	*--sp = sizeof (Input) / sizeof (Cell);
}

Code (to)
{
	char *p;
	int l, n;
	CFA cfa;

	if (sys.state)
	{
		p = word (' ');
		l = *(Byte *)p++;
		if (sys.locals && (n = find_local (p, l)) != 0)
		{
			COMPILE (to_local);
			COMMA (n);
		}
		else
		{
			if ((p = find (p, l)) == NULL)
				throw (THROW_UNDEFINED);
			COMPILE (to_value);
			COMMA (name_from (p));
		}
	}
	else
	{
		tick (&cfa);
		*TO_BODY (cfa) = *sp++;
	}
}

Code (tuck)
{
	--sp;
	sp [0] = sp [1];
	sp [1] = sp [2];
	sp [2] = sp [0];
}

Code (u_dot_r)
{
	*--sp = 0;
	swap_();
	d_dot_r_();
}

Code (u_greater_than)
{
	sp [1] = FLAG ((uCell)sp [1] > (uCell)sp [0]);
	sp++;
}

Code (unused)
{
	*--sp = memtop.pfa - sys.dp;
}

Code (value)
{
	header (constant_runtime, 0);
	COMMA (0);
}

Code (within)
{
	sp [2] = FLAG ( (uCell)(sp [2] - sp [1]) < 
			(uCell)(sp [0] - sp [1]) );
	sp += 2;
}

code (bracket_compile)
{
	question_comp_();
	tick_();
	comma_();
}

Code (backslash)
{
	switch (sys.srcid)
	{
	case 0:
		if (sys.blk)
		{
			sys.in += 64 - sys.in % 64;
			break;
		}
	case -1:
		sys.in = sys.ntib;
		break;
	default:
		refill ();
	}
}


LISTWORDS (core) =
{
/* core words */
	CO ("!",		store),
	CO ("#",		number_sign),
	CO ("#>",		number_sign_greater),
	CO ("#S",		number_sign_s),
	CO ("'",		tick),
	COi("(",		paren),
	CO ("*",		star),
	CO ("*/",		star_slash),
	CO ("*/MOD",		star_slash_mod),
	CO ("+",		plus),
	CO ("+!",		plus_store),
	COi("+LOOP",		plus_loop),
	CO (",",		comma),
	CO ("-",		minus),
	CO (".",		dot),
	COi(".\"",		dot_quote),
	CO ("/",		slash),
	CO ("/MOD",		slash_mod),
	CO ("0<",		zero_less),
	CO ("0=",		zero_equal),
	CO ("1+",		one_plus),
	CO ("1-",		one_minus),
	CO ("2!",		two_store),
	CO ("2*",		two_star),
	CO ("2/",		two_slash),
	CO ("2@",		two_fetch),
	CO ("2DROP",		two_drop),
	CO ("2DUP",		two_dup),
	CO ("2OVER",		two_over),
	CO ("2SWAP",		two_swap),
	COi(":",		colon),
	COi(";",		semicolon),
	CO ("<",		less_than),
	CO ("<#",		less_number_sign),
	CO ("=",		equals),
	CO (">",		greater_than),
	CO (">BODY",		to_body),
	SV (">IN",		sys.in),
	CO (">NUMBER",		to_number),
	CO (">R",		to_r),
	CO ("?DUP",		question_dupe),
	CO ("@",		fetch),
	CO ("ABORT",		abort),
	COi("ABORT\"",		abort_quote),
	CO ("ABS",		abs),
	CO ("ACCEPT",		accept),
	CO ("ALIGN",		align),
	CO ("ALIGNED",		aligned),
	CO ("ALLOT",		allot),
	CO ("AND",		and),
	SV ("BASE",		sys.base),
	COi("BEGIN",		begin),
	OC ("BL",		' '),
	CO ("C!",		c_store),
	CO ("C,",		c_comma),
	CO ("C@",		c_fetch),
	CO ("CELL+",		cell_plus),
	CO ("CELLS",		cells),
	CO ("CHAR",		char),
	CO ("CHAR+",		char_plus),
	CO ("CHARS",		chars),
	CO ("CONSTANT",		constant),
	CO ("COUNT",		count),
	CO ("CR",		cr),
	CO ("CREATE",		create),
	CO ("DECIMAL",		decimal),
	CO ("DEPTH",		depth),
	COi("DO",		do),
	COi("DOES>",		does),
	CO ("DROP",		drop),
	CO ("DUP",		dupe),
	COi("ELSE",		else),
	CO ("EMIT",		emit),
	CO ("ENVIRONMENT?",	environment_query),
	CO ("EVALUATE",		evaluate),
	CO ("EXECUTE",		execute),
	COi("EXIT",		exit),
	CO ("FILL",		fill),
	CO ("FIND",		find),
	CO ("FM/MOD",		f_m_slash_mod),
	CO ("HERE",		here),
	CO ("HOLD",		hold),
	CO ("I",		i),
	COi("IF",		if),
	CO ("IMMEDIATE",	immediate),
	CO ("INVERT",		invert),
	CO ("J",		j),
	CO ("KEY",		key),
	CO ("LEAVE",		leave),
	COi("LITERAL",		literal),
	COi("LOOP",		loop),
	CO ("LSHIFT",		l_shift),
	CO ("M*",		m_star),
	CO ("MAX",		max),
	CO ("MIN",		min),
	CO ("MOD",		mod),
	CO ("MOVE",		move),
	CO ("NEGATE",		negate),
	CO ("OR",		or),
	CO ("OVER",		over),
	COi("POSTPONE",		postpone),
	CO ("QUIT",		quit),
	CO ("R>",		r_from),
	CO ("R@",		r_fetch),
	COi("RECURSE",		recurse),
	COi("REPEAT",		repeat),
	CO ("ROT",		rot),
	CO ("RSHIFT",		r_shift),
	COi("S\"",		s_quote),
	CO ("S>D",		s_to_d),
	CO ("SIGN",		sign),
	CO ("SM/REM",		s_m_slash_rem),
	CO ("SOURCE",		source),
	CO ("SPACE",		space),
	CO ("SPACES",		spaces),
	SV ("STATE",		sys.state),
	CO ("SWAP",		swap),
	COi("THEN",		then),
	CO ("TYPE",		type),
	CO ("U.",		u_dot),
	CO ("U<",		u_less_than),
	CO ("UM*",		u_m_star),
	CO ("UM/MOD",		u_m_slash_mod),
	CO ("UNLOOP",		unloop),
	COi("UNTIL",		until),
	CO ("VARIABLE",		variable),
	COi("WHILE",		while),
	CO ("WORD",		word),
	CO ("XOR",		xor),
	COi("[",		left_bracket),
	COi("[']",		bracket_tick),
	COi("[CHAR]",		bracket_char),
	CO ("]",		right_bracket),
/* core extension words */
	SV ("#TIB",		sys.ntib),
	COi(".(",		dot_paren),
	CO (".R",		dot_r),
	CO ("0<>",		zero_not_equals),
	CO ("0>",		zero_greater),
	CO ("2>R",		two_to_r),
	CO ("2R>",		two_r_from),
	CO ("2R@",		two_r_fetch),
	COi(":NONAME",		colon_noname),
	CO ("<>",		not_equals),
	COi("?DO",		question_do),
	COi("AGAIN",		again),
	COi("C\"",		c_quote),
	COi("CASE",		case),
	COi("COMPILE,",		compile_comma),
	CO ("CONVERT",		convert),
	COi("ENDCASE",		endcase),
	COi("ENDOF",		endof),
	CO ("ERASE",		erase),
	CO ("EXPECT",		expect),
	OC ("FALSE",		FALSE),
	CO ("HEX",		hex),
	CO ("MARKER",		marker),
	CO ("NIP",		nip),
	COi("OF",		of),
	CO ("PAD",		pad),
	CO ("PARSE",		parse),
	CO ("PICK",		pick),
	CO ("QUERY",		query),
	CO ("REFILL",		refill),
	CO ("RESTORE-INPUT",	restore_input),
	CO ("ROLL",		roll),
	CO ("SAVE-INPUT",	save_input),
	SC ("SOURCE-ID",	sys.srcid),
	SV ("SPAN",		sys.span),
	SC ("TIB",		sys.tib),
	COi("TO",		to),
	OC ("TRUE",		TRUE),
	CO ("TUCK",		tuck),
	CO ("U.R",		u_dot_r),
	CO ("U>",		u_greater_than),
	CO ("UNUSED",		unused),
	CO ("VALUE",		value),
	CO ("WITHIN",		within),
	COi("[COMPILE]",	bracket_compile),
	COi("\\",		backslash)
};
COUNTWORDS (core, "Core words + extensions");
