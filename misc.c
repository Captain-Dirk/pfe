/* This file is version 0.7.5 of 06-Aug-93 */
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
 * misc.c ---	Compatiblity with former standards, miscellaneous useful words.
 * (duz 09Jul93)
 */

#include "sysdep.h"

#include <stdlib.h>
#include <errno.h>
#include <string.h>

#include "term.h"
#include "ef.h"
#include "support.h"


/*****************************************************************************/
/* FORTH-83 compatibility						     */
/*****************************************************************************/

/* all FORTH-83-Standard words are included here that are not in the dpANS
   already. Only some of the "uncontrolled reference words" are omitted.   */

/* required word set */

Code (two_plus)			/* 2+ */
{
	*sp += 2;
}

Code (two_minus)		/* 2- */
{
	*sp -= 2;
}

Code (question_terminal)	/* ?TERMINAL */
{
	*--sp = FLAG (keypressed ());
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

/* system extension word set */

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

/* Controlled reference words */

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

/* Some uncontrolled reference words */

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

/* Search order specification and control */

Code (seal)			/* SEAL */
{
	Wordl **w;

	for (w = sys.context; w <= &sys.only; w++)
		if (*w == sys.only)
			w = NULL;
}

/* Definition field address conversion operators */

Code (to_name)			/* >NAME */
{
	*sp = (Cell)to_name ((CFA)*sp);
}

Code (to_link)			/* >LINK */
{
	*sp = (Cell)TO_LINK (*sp);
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
	*sp = (Cell)LINK_FROM (*sp);
}

Code (l_to_name)		/* L>NAME */
{
	*sp = (Cell)link_to_name ((char **)*sp);
}

Code (n_to_link)		/* N>LINK */
{
	*sp = (Cell)name_to_link ((char *)*sp);
}


/*****************************************************************************/
/* FIG Forth compatibility						     */
/*****************************************************************************/

Code (dot_line)			/* .LINE (line# block# --) */
{
	dot_line (sp [0], sp [1]);
	sp += 2;
}

code (store_csp)		/* !CSP */
{
	sys.csp = sp;
}

code (question_csp)		/* ?CSP */
{
	if (sp != sys.csp)
		throw (THROW_CONTROL_MISMATCH);
}

code (question_comp)		/* ?COMP */
{
	if (!sys.state)
		throw (THROW_COMPILE_ONLY);
}

code (question_exec)		/* ?EXEC */
{
	if (sys.state)
		throw (THROW_COMPILER_NESTING);
}

code (question_file)		/* ?FILE */
{
	int error = *sp++;

	if (error)
	{
		char *msg = strerror (error);
		throw (THROW_ABORT_QUOTE, msg, strlen (msg));
	}
}

code (question_loading)		/* ?LOADING */
{
	if (sys.blk == 0)
		throw (THROW_INVALID_BLOCK);
}

code (question_pairs)		/* ?PAIRS */
{
	question_comp_();
	question_pairs (*sp++);
}

code (question_stack)		/* ?STACK */
{
	if (sp > sys.s0)	throw (THROW_STACK_UNDER);
	if (sp < membot.stack)	throw (THROW_STACK_OVER);
	if (fp > sys.f0)	throw (THROW_FSTACK_UNDER);
	if (fp < membot.fstack)	throw (THROW_FSTACK_OVER);
	if (rp > sys.r0)	throw (THROW_RSTACK_UNDER);
	if (rp < membot.rstack)	throw (THROW_RSTACK_OVER);
}

Code (toggle)			/* TOGGLE */
{
	*(Byte *)sp [1] ^= (Byte)sp [0];
	sp += 2;
}

Code (latest)			/* LATEST */
{
	*--sp = (Cell)latest ();
}

code (smudge)			/* SMUDGE (modified from FIG definition) */
{				/* FIG definition toggles the bit! */
	*latest () |= SMUDGED;
}

code (unsmudge)			/* UNSMUDGE (turn smudge-bit off) */
{				/* neccessary because SMUDGE modified */
	*latest () &= ~SMUDGED;
}


/*****************************************************************************/
/* some well known words with no clear pedigree				     */
/*****************************************************************************/

Code (u_d_dot_r)		/* UD.R */
{
	Cell w = *sp++;
	less_number_sign_();
	number_sign_s_();
	number_sign_greater_();
	spaces (w - *sp);
	type_();
}

Code (u_d_dot)			/* UD. */
{
	*--sp = 0;
	u_d_dot_r_();
	space_();
}

Code (dot_name)			/* .NAME */
{
	dot_name ((char *)*sp++);
}

Code (dash_rot)			/* -ROT */
{
	Cell h = sp [2];
	sp [2] = sp [0];
	sp [0] = sp [1];
	sp [1] = h;
}

Code (dash_roll)		/* -ROLL */
{
	Cell n = *sp++;
	Cell h = sp [n];
	Cell i;

	for (i = 0; i <= n; i++)
		sp [i] = sp [i + 1];
	sp [i] = h;
}

Code (bounds)			/* BOUNDS */
{
	Cell h = sp [1];
	sp [1] += sp [0];
	sp [0] = h;
}

Code (off)			/* OFF */
{
	*(Cell *)*sp++ = FALSE;
}

Code (on)			/* ON */
{
	*(Cell *)*sp++ = TRUE;
}

Code (r_from_drop)		/* R>DROP */
{
	rp++;
}

Code (dup_to_r)			/* DUP>R */
{
	RPUSH (*sp);
}

#if 0
Code (i_tick)			/* I' */
{
	*--sp = RP [1];
}
#endif

Code (vocs)			/* VOCS */
{
	Wordl *wl = sys.voclk;

	while (wl != NULL)
	{
		dot_name (to_name (BODY_FROM (wl)));
		wl = wl->prev;
	}
}


/*****************************************************************************/
/* more comparision operators						     */
/*****************************************************************************/

Code (less_equal)
{
	sp [1] = FLAG (sp [1] <= sp [0]);
	sp++;
}

Code (greater_equal)
{
	sp [1] = FLAG (sp [1] >= sp [0]);
	sp++;
}

Code (u_less_equal)
{
	sp [1] = FLAG ((uCell)sp [1] <= (uCell)sp [0]);
	sp++;
}

Code (u_greater_equal)
{
	sp [1] = FLAG ((uCell)sp [1] >= (uCell)sp [0]);
	sp++;
}

Code (u_max)
{
	if ((uCell)sp [0] > (uCell)sp [1])
		sp [1] = sp [0];
	sp++;
}

Code (u_min)
{
	if ((uCell)sp [0] < (uCell)sp [1])
		sp [1] = sp [0];
	sp++;
}


/*****************************************************************************/
/* implementation							     */
/*****************************************************************************/

Code (r_p_fetch)		/* RP@ (--- addr) */
{				/* returns return stack pointer */
	*--sp = (Cell)rp;
}

code (pocket)			/* POCKET (--- addr u) */
{				/* returns string from last interactive S" */
	sp -= 2;
	sp [1] = (Cell)membot.pocket + 1;
	sp [0] = *(Byte *)membot.pocket;
}

Code (wl_hash)			/* WL-HASH (addr len -- n) */
{				/* calc hash-code for selection of thread */
	sp [1] = wl_hash ((char *)sp [1], sp [0]);
	sp++;
}

Code (w_fetch)			/* W@ */
{
	*sp = *(short *)*sp;
}

Code (w_store)			/* W! */
{
	*(short *)sp [0] = (short)sp [1];
	sp += 2;
}

Code (w_plus_store)		/* W+! */
{
	*(short *)sp [0] += (short)sp [1];
	sp += 2;
}

Code (paren_forget)		/* (FORGET) (addr ---) */
{				/* forgets everything above addr */
	forget ((void *)*sp++);
}

Code (tab)			/* TAB (n --) jump to next divisible column */
{
	tab (*sp++);
}

code (backspace)		/* BACKSPACE (--) reverse of SPACE */
{
	outs ("\b \b");
}

Code (question_stop)		/* ?STOP (-- flag) check for 'q' pressed */
{
	*--sp = FLAG (question_stop ());
}

code (start_question_cr)	/* START?CR */
{				/* initialize for more-like effect */
	sys.more = ymax - 2;
	sys.lines = 0;
}

Code (question_cr)		/* ?CR */
{				/* like CR, stop 25 lines past START?CR */
	*--sp = question_cr ();
}

code (close_all_files)		/* CLOSE-ALL-FILES */
{
	File *f;

	for (f = membot.files; f < memtop.files; f++)
		if (f->f)
		{
			if (f->updated)
				read_write (f, f->buffer, f->n, FALSE);
			fclose (f->f);
		}
}

code (dot_version)
{
	fputs (	"A Forth-environment written in C. "
		"Version "VERSION" of "DATE"", stderr);
}

code (dot_memory)
{
	printf ("Dictionary space:    %7ld Bytes, in use: %7ld Bytes\n"
		"Stack space:         %7ld cells\n"
		"Floating stack space:%7ld floats\n"
		"Return stack space:  %7ld cells\n",
		(long)memsiz.pfa,
		(long)((char *)sys.dp - (char *)membot.pfa),
		(long)(memsiz.stack / sizeof (Cell)),
		(long)(memsiz.fstack / sizeof (double)),
		(long)(memsiz.rstack / sizeof (void *)));
}


/*****************************************************************************/
/* more advanced screen control						     */
/*****************************************************************************/

Code (question_xy)		/* ?XY (-- x y) */
{				/* returns cursor position on screen */
	sp -= 2;
	wherexy (&sp [1], &sp [0]);
}

/* these are defined in the driver term.c. */
/* They are renamed here to satisfy the macro CO(char *, pcode) */

#define	cls_			clrscr
#define	clreol_			clreol
#define	home_			home
#define bell_			bell
#define highlight_		standout_on
#define minus_highlight_	standout_off
#define underline_		underline_on
#define minus_underline_	underline_off
#define intensity_		bright
#define minus_intensity_	normal
#define blink_			blinking
#define minus_blink_		normal
#define reverse_		reverse
#define minus_reverse_		normal
#define normal_			normal

/*****************************************************************************/
/* hooks to editors and os services					     */
/*****************************************************************************/

void edit (int n, int r, int c);

Code (edit)
{
	edit (*sp++, 0, 0);
}

Code (using)
{
	char *p, *name;
	int len;

	p = word (' ');
	name = p + 1;
	len = *(Byte *)p;
	if (len == 0)
		throw (THROW_INVALID_NAME);
	if (!use_block_file (name, len))
		throw (THROW_FILE_NEX);
}

Code (using_new)
{
	char *p, *name;
	int len;
	File *f;

	p = word (' ');
	name = p + 1;
	len = *(Byte *)p;
	if (len == 0)
		throw (THROW_INVALID_NAME);
	f = open_file (name, len, FMODE_ROB);
	if (f == NULL)
	{
		f = create_file (name, len, FMODE_RWB);
		if (f == NULL)
			throw (THROW_FILE_ERROR);
	}
	close_file (f);
	if (!use_block_file (name, len))
		throw (THROW_FILE_NEX);
}

Code (edit_text_file)
{
	char *fn = word (' ');
	char buf [0x80];
	sprintf (buf, "%s %.*s", option.editor, *(Byte *)fn, fn + 1);
	system (buf);
}

Code (include)
{
	char *fn = word (' ');
	included (fn + 1, *(Byte *)fn);
}

Code (system)
{
	char buf [0x100];
	store_asciiz ((char *)sp [1], sp [0], buf, sizeof buf);
	system (buf);
}

Code (system_quote_execution)
{
	char buf [0x100], *p = (char *)ip;

	ADD (ip, aligned (*p + 1));
	store_asciiz (p+1, *(Byte *)p, buf, sizeof buf);
	system (buf);
}

Code (system_quote)
{
	if (sys.state)
	{
		compile ();
		alloc_parsed_string ('"');
	}
	else
	{
		char buf [0x100], *p;
		uCell l;

		parse ('"', &p, &l);
		store_asciiz (p, l, buf, sizeof buf);
		system (buf);
	}
}
COMPILES (system_quote, system_quote_execution);


LISTWORDS (misc) =
{
/* FORTH-83 required word set */
	CO ("2+",		two_plus),
	CO ("2-",		two_minus),
	CO ("?TERMINAL",	question_terminal),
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
	CO ("N>LINK",		n_to_link),
/* FIG-FORTH */
	OC ("0",		0),
	OC ("1",		1),
	OC ("2",		2),
	OC ("3",		3),
	CO ("LIT",		literal_execution),
	CO (".LINE",		dot_line),
	SV ("CSP",		sys.csp),
	CO ("!CSP",		store_csp),
	CO ("?CSP",		question_csp),
	CO ("?COMP",		question_comp),
	CO ("?EXEC",		question_exec),
	CO ("?FILE",		question_file),
	CO ("?LOADING",		question_loading),
	CO ("?PAIRS",		question_pairs),
	CO ("?STACK",		question_stack),
	CO ("TOGGLE",		toggle),
	CO ("LATEST",		latest),
	CO ("SMUDGE",		smudge),
	CO ("UNSMUDGE",		unsmudge),
/* words without pedigree */
	CO ("UD.R",		u_d_dot_r),
	CO ("UD.",		u_d_dot),
	CO (".NAME",		dot_name),
	CO ("-ROT",		dash_rot),
	CO ("-ROLL",		dash_roll),
	CO ("BOUNDS",		bounds),
	CO ("OFF",		off),
	CO ("ON",		on),
	CO ("R>DROP",		r_from_drop),
	CO ("DUP>R",		dup_to_r),
	CO ("VOCS",		vocs),
/* more comparision */
	CO ("<=",		less_equal),
	CO (">=",		greater_equal),
	CO ("U<=",		u_less_equal),
	CO ("U>=",		u_greater_equal),
	CO ("UMIN",		u_min),
	CO ("UMAX",		u_max),
/* implementation */
	SV ("S0",		sys.s0),
	SV ("R0",		sys.r0),
	SV ("F0",		sys.f0),
	CO ("RP@",		r_p_fetch),
	SV ("LOWER-CASE",	sys.lower_case),
	CO ("FLIT",		f_literal_execution),
	CO ("POCKET",		pocket),
	OC ("WSIZE",		sizeof (Cell)),
	CO ("W@",		w_fetch),
	CO ("W!",		w_store),
	CO ("W+!",		w_plus_store),
	CO ("WL-HASH",		wl_hash),
	CO ("(FORGET)",		paren_forget),
	CO ("BELL",		bell),
	CO ("TAB",		tab),
	CO ("BACKSPACE",	backspace),
	CO ("?STOP",		question_stop),
	CO ("START?CR",		start_question_cr),
	CO ("?CR",		question_cr),
	CO ("CLOSE-ALL-FILES",	close_all_files),
	CO (".VERSION",		dot_version),
	CO (".MEMORY",		dot_memory),
/* more advanced screen control */
	SC ("XMAX",		xmax),
	SC ("YMAX",		ymax),
	CO ("?XY",		question_xy),
	CO ("CLS",		cls),
	CO ("CLREOL",		clreol),
	CO ("HOME",		home),
	CO ("HIGHLIGHT",	highlight),
	CO ("-HIGHLIGHT",	minus_highlight),
	CO ("UNDERLINE",	underline),
	CO ("-UNDERLINE",	minus_underline),
	CO ("INTENSITY",	intensity),
	CO ("-INTENSITY",	minus_intensity),
	CO ("BLINKING",		blink),
	CO ("-BLINKING",	minus_blink),
	CO ("REVERSE",		reverse),
	CO ("-REVERSE",		minus_reverse),
	CO ("NORMAL",		normal),
/* the block editor */
	CO ("EDIT",		edit),
	SV ("BLOCK-FILE",	sys.file),
	CO ("USING",		using),
	CO ("USING-NEW",	using_new),
	CO ("EDT",		edit_text_file),
	CO ("INCLUDE",		include),
	CO ("SYSTEM",		system),
	CS ("SYSTEM\"",		system_quote),
};
COUNTWORDS (misc, "Compatibility + miscellaneous");
