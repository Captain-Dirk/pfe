/* This file is version 0.7.4 of 02-Aug-93 */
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
 * support.c ---	Subroutines for the Forth-System
 * (duz 09Jul93)
 */

#include "missing.h"

#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#ifdef AIX3
#include <sys/errno.h>
#else
#include <errno.h>
#endif
#include <string.h>
#include <ctype.h>
#include <setjmp.h>
#include <limits.h>

#include <unistd.h>

#include "term.h"
#include "lined.h"
#include "ef.h"
#include "support.h"
#include "dblsub.h"


/*****************************************************************************/
/* execution semantics of control-flow words				     */
/*****************************************************************************/

void
colon_runtime (void)
{
	*--rp = ip;
	ip = (CFA *)w;
}

void
create_runtime (void)
{
	*--sp = (Cell)w;
}

void
constant_runtime (void)
{
	*--sp = *(Cell *)w;
}

void
two_constant_runtime (void)
{
	*--sp = ((Cell *)w) [1];
	*--sp = ((Cell *)w) [0];
}

void
f_constant_runtime (void)
{
	*--fp = *(double *)w;
}

void
sysvar_runtime (void)
{
	*--sp = *(Cell *)w;
}

void
sysconst_runtime (void)
{
	*--sp = **(Cell **)w;
}

void
vocabulary_runtime (void)
{
	sys.context [0] = (Wordl *)w;
}

void
marker_runtime (void)
{
	forget (to_name (BODY_FROM (w)));
}

void
does_defined_runtime (void)
{
	*--sp = (Cell)w;
	*--rp = ip;
	ip = ((CFA **)w) [-2];
}

Code (exit_execution)
{
	ip = *rp++;
}

Code (locals_bar_execution)
{
	Cell *p, *q;
	int n;

	p = sp;
	q = RP;
	for (n = (int)*ip++; n; n--)
		*--q = *p++;
	sp = p;
	*--q = (Cell)lp;
	*--q = (Cell)rp;
	lp = q;
	rp = (CFA **)q;
}

Code (local_exit_execution)
{
	lp = (Cell *)rp [1];
	rp = (CFA **)*rp;
	ip = *rp++;
}

Code (local_execution)
{
	*--sp = lp [(int)*ip++];
}

Code (to_local_execution)
{
	lp [(int)*ip++] = *sp++;
}

Code (does_execution)
{
	CFA p = runtime ();

	*p = does_defined_runtime;
	--p;
	*(CFA **)p = ip;
	if (lp == RP)
		local_exit_execution_();
	else
		ip = *rp++;
}

code (literal_execution)
{
	POP (Cell, ip, *--sp);
}

code (two_literal_execution)
{
	Cell h;
	POP (Cell, ip, h);
	POP (Cell, ip, *--sp);
	*--sp = h;
}

code (f_literal_execution)
{
	POP (double, ip, *--fp);
}

Code (c_quote_execution)
{
	*--sp = (Cell)ip;
	ADD (ip, aligned (*(char *)ip + 1));
}

Code (s_quote_execution)
{
	Byte *p = (Byte *)ip;

	sp -= 2;
	sp [0] = *p;
	sp [1] = (Cell)(p + 1);
	ADD (ip, aligned (*p + 1));
}

Code (dot_quote_execution)
{
	char *p = (char *)ip;
	type (p + 1, *p);
	ADD (ip, aligned (*p + 1));
}

Code (abort_quote_execution)
{
	char *p = (char *)ip;

	ADD (ip, aligned (*p + 1));
	if (*sp++ == 0)
		return;
	throw (THROW_ABORT_QUOTE, p + 1, *(Byte *)p);
}

Code (system_quote_execution)
{
	char buf [0x100], *p = (char *)ip;

	ADD (ip, aligned (*p + 1));
	store_asciiz (p+1, *(Byte *)p, buf, sizeof buf);
	system (buf);
}

Code (compile_execution)
{
	Cell xt;

	POP (Cell, ip, xt);
	COMMA (xt);
}

Code (to_value_execution)
{
	*TO_BODY (*ip++) = *sp++;
}

code (branch)
{
	BRANCH;
}

code (question_branch)
{
	if (*sp++)
		ip++;
	else
		BRANCH;
}

Code (do_execution)
{
	Cell	lo = *sp++,
		hi = *sp++;
				/* push onto return-stack: */
	*--rp = ++ip;		/*   ip to jump back to just after DO */
	PUSH (Cell, hi, rp);	/*   upper limit */
	PUSH (Cell, lo-hi, rp); /*   lower minus upper limit */
}

Code (question_do_execution)
{
	if (sp [0] == sp [1])	/* if limits are equal */
		sp += 2, BRANCH;/* drop them and branch */
	else
		do_execution_();	/* else like DO */
}

Code (loop_execution)
{
	if (++*RP == 0)		/* increment top of return stack */
		rp += 3;	/* if zero: terminate loop */
	else
		ip = rp [2];	/* else loop back */
}

Code (plus_loop_execution)
{
	Cell i = *sp++;		/* get increment */

	*RP += i;		/* add increment to loop control variable */
	if (i < 0 ? *RP < 0	/* compare with limit */
		  : *RP >= 0)	/* if limit exceeded */
		rp += 3;	/*   terminate loop */
	else
		ip = rp [2];	/* else loop back */
}

Code (of_execution)
{
	if (sp [0] == sp [1])	/* tos equals second? */
		sp += 2, ip++;	/* yes: drop both, don't branch */
	else
		sp += 1, BRANCH; /* no: drop top, branch */
}

/* this table allows compilation */

pcode compile_table [] =	/* This table fakes the cfa's of words */
{				/* that must be compiled but don't exist */
	exit_execution_,	/* before dictionary is loaded. */
	locals_bar_execution_,	/* Adresses in this table are the "execution */
	local_exit_execution_,	/* tokens" compiled by control-flow words. */
	local_execution_,
	to_local_execution_,
	does_execution_,
	literal_execution_,
	two_literal_execution_,
	f_literal_execution_,
	c_quote_execution_,
	s_quote_execution_,
	dot_quote_execution_,
	abort_quote_execution_,
	system_quote_execution_,
	compile_execution_,
	to_value_execution_,
	branch_,
	question_branch_,
	do_execution_,
	question_do_execution_,
	loop_execution_,
	plus_loop_execution_,
	of_execution_,
	drop_,			/* for ENDCASE */
};



/*****************************************************************************/
/* strings								     */
/*****************************************************************************/

void
to_upper (char *p, int n)
{
	while (--n >= 0)
		*p = toupper (*p), p++;
}

char *
search (char *p1, int u1, char *p2, int u2)
{
	if (u2 == 0)
		return p1;
	if (u2 > u1)
		return NULL;
	u1 -= u2;
	for (;;)
	{
		char *p = memchr (p1, *(Byte *)p2, u1 + 1);
		if (p == NULL)
			return NULL;
		if (memcmp (p, p2, u2) == 0)
			return p;
		u1 -= p - p1;
		if (u1 == 0)
			return NULL;
		p1 = p + 1;
		u1--;
	}
}


/*****************************************************************************/
/* number i/o conversion						     */
/*****************************************************************************/

fdiv_t
fdiv (Cell num, Cell denom)	/* floored divide procedure, single prec */
{
	fdiv_t res;

	res.quot = num / denom;
	res.rem = num % denom;
	if ((num ^ denom) < 0)
		res.quot--,
		res.rem += denom;
	return res;
}

char
num2dig (uCell n)		/* make digit */
{
	return (char)(n <= 9 ? n + '0' : n + 'A' - 10);
}

void
hold (char c)			/* prepend to pictured numeric output string */
{
	if (sys.hld <= (char *)sys.dp)
		throw (THROW_PICNUM_OVER);
	*--sys.hld = c;
}

int				/* get value of digit into *n, */
dig2num (Byte c, uCell *n)	/* return flag: valid digit */
{
	if (c < '0')
		return FALSE;
	if (c <= '9')
		c -= '0';
	else
		if (c < 'A')
			return FALSE;
		else
			c -= 'A' - 10;
	if (c >= sys.base)
		return FALSE;
	*n = c;
	return TRUE;
}

char *
to_number (char *p, uCell *n, dCell *d)
{
	uCell dig;
	dCell base;

	base.hi = 0;
	base.lo = sys.base;
	for (; *n > 0; p++, --*n)
	{
		if (!dig2num (*p, &dig))
			break;
		udmul (d, &base);
		madd (d, dig);
		if (sys.dpl >= 0)
			sys.dpl++;
	}
	return p;
}

static int
number_question (char *p, uCell n, dCell *d)
{
	int sign;

	d->lo = d->hi = 0;
	if (*p == '-')
		sign = 1, p++, n--;
	else
		sign = 0;
	sys.dpl = -1;
	p = to_number (p, &n, d);
	if (n == 0)
		goto happy;
	if (*p != '.')
		return 0;
	sys.dpl = 0; p++; n--;
	p = to_number (p, &n, d);
	if (n != 0)
		return 0;
 happy:
	if (sign)
		dnegate (d);
	return 1;
}

Flag
floating_question (char *p, uCell n, double *f)
{
	char buf [80];
	double res;

	store_asciiz (p, n, buf, sizeof buf);
	if (toupper (buf [n - 1] == 'E'))
		buf [n++] = '0', buf [n] = '\0';
	res = strtod (buf, &p);
	if (p != buf + n)
		return FALSE;
	*f = res;
	return TRUE;
}

/*****************************************************************************/
/* i/o on standard input/output						     */
/*****************************************************************************/

/* output adjusting the OUT variable */

void
outc (char c)			/* emit single character */
{
	int x, y;

	cputc (c);
	wherexy (&x, &y);
	sys.out = x;
}

void
outs (char *s)			/* type a string */
{
	int x, y;

	cputs (s);
	wherexy (&x, &y);
	sys.out = x;
}

int
outf (char *s, ...)		/* type a string with formatting */
{
	char buf [0x100];
	va_list p;
	int r;

	va_start (p, s);
	r = vsprintf (buf, s, p);
	outs (buf);
	va_end (p);
	return r;
}

void
type (char *s, Cell n)		/* TYPE counted string to terminal */
{
	int x, y;

	while (--n >= 0)
		_cputc (*s++);
	fflush (stdout);
	wherexy (&x, &y);
	sys.out = x;
}

void
spaces (int n)
{
	int x, y;

	while (--n >= 0)
		_cputc (' ');
	fflush (stdout);
	wherexy (&x, &y);
	sys.out = x;
}

void
tab (int n)
{
	spaces (n - sys.out % n);
}

void
dot_line (Cell n, Cell l)
{
	char *p = block (n);
	outf ("%64.64s", p + l * 64);
}


/* input */

int
expect (char *p, Cell n)	/* EXPECT counted string from terminal */
{
	int i;
	char c;

	for (i = 0; i < n; )
	{
		switch (c = getch ())
		{
		default:
			p [i++] = c;
			outc (c);
			continue;
		case 27:
			for ( ; i > 0; i--)
				backspace_();
			continue;
		case '\t':
			while (i < n)
			{
				p [i++] = ' ';
				space_();
				if (sys.out % 8 == 0)
					break;
			}
			continue;
		case '\r':
		case '\n':
			space_();
			goto fin;
		case 127:
		case '\b':
			if (i <= 0)
			{
				bell_();
				continue;
			}
			i--;
			backspace_();
			continue;
		}
	}
   fin:	p [i] = 0;
	sys.span = i;
	return i;
}

int
accept (char *p, int n)
{
	extern struct lined accept_lined;

	accept_lined.string = p;
	accept_lined.max_length = n;
	lined (&accept_lined, NULL);
	space_();
	return accept_lined.length;
}

int
question_stop (void)
{
	if (keypressed ())
	{
		if (tolower (getch ()) == 'q')
			return 1;
		if (tolower (getch ()) == 'q')
			return 1;
	}
	return 0;
}

int
question_cr (void)
{
	cr_();
	if (sys.lines < sys.more)
		return 0;
	sys.lines = 0;
	for (;;)
		switch (tolower (getch ()))
		{
		case 'q':
			return 1;
		case ' ':
			sys.more = sys.ymax - 2;
			return 0;
		case '\r':
		case '\n':
			sys.more = 1;
			return 0;
		default:
			bell_ ();
		}
}


/*****************************************************************************/
/* files								     */
/*****************************************************************************/

void
store_asciiz (char *src, int n, char *dst, int max)
{
	if (n >= max)
		n = max - 1;
	memcpy (dst, src, n);
	dst [n] = '\0';
}

static char open_mode [][4] =	/* mode strings for fopen() */
{
	"r",  "w",  "r+",	/* R/O W/O R/W */
	"rb", "wb", "r+b"	/* after application of BIN */
};

static void
file_error (void)
{
	throw (-256 - errno);
}

static File *
free_file_slot (void)
{
	File *f;
	for (f = membot.files; f < memtop.files; f++)
		if (f->f == NULL)
			return f;
	return NULL;
}

File *
create_file (char *p, int n, int mode)
{
	File *f = free_file_slot ();
	if (f == NULL)
		return NULL;
	store_asciiz (p, n, f->name, sizeof f->name);
	f->mode = mode;
	switch (mode)		/* force file existance */
	{			/*  if mode other than W/O (BIN) */
	case FMODE_RO:
	case FMODE_RW:
		fclose (fopen (f->name, "w"));
		break;
	case FMODE_ROB:
	case FMODE_RWB:
		fclose (fopen (f->name, "wb"));
		break;
	}
	strcpy (f->mdstr, open_mode [mode - FMODE_RO]);
	if ((f->f = fopen (f->name, f->mdstr)) == NULL)
		return NULL;
	f->size = 0;
	f->n = -1;
	return f;
}

File *
open_file (char *p, int n, int mode)
{
	File *f = free_file_slot ();
	if (f == NULL)
		return NULL;
	store_asciiz (p, n, f->name, sizeof f->name);
	f->mode = mode;
	strcpy (f->mdstr, open_mode [mode - FMODE_RO]);
	if ((f->f = fopen (f->name, f->mdstr)) == NULL)
		return NULL;
	f->size = fsize (f->f) / BPBUF;
	f->n = -1;
	return f;
}

int
close_file (File *f)
{
	int res = 0;

	if (f->f)
	{
		res = fclose (f->f);
		f->f = NULL;
	}
	return res;
}

fpos_t
fsize (FILE *f)			/* Result: file length, -1 if error */
{
	fpos_t pos, len;

	pos = ftell (f);
	if (pos == -1)
		return -1;
	if (fseek (f, 0, SEEK_END) != 0)
		return -1;
	len = ftell (f);
	if (fseek (f, pos, SEEK_SET) != 0)
		return -1;
	return len;
}

int
reposition_file (fpos_t pos, File *f)
{
	return	fseek (f->f, pos, SEEK_SET)
		? errno : 0;
}

int
read_file (void *p, uCell *n, File *f)
{
	int m = fread (p, 1, *n, f->f);

	if (m != *n)
	{
		*n = m;
		return errno;
	}
	return 0;
}

int
write_file (void *p, uCell n, File *f)
{
	return	fwrite (p, 1, n, f->f) != n
		? errno : 0;
}

int
read_line (char *p, uCell *u, File *f, Cell *ior)
{
	int c, n;

	if (feof (f->f))
	{
		*u = 0;
		*ior = 0;
		return FALSE;
	}
	for (n = 0; n < *u; n++)
		switch (c = getc (f->f))
		{
		case EOF:
			if (!ferror (f->f))
				goto happy;
			*u = n;
			*ior = errno;
			return FALSE;
		case '\r':
			c = getc (f->f);
			if (c == '\n')
				ungetc (c, f->f);
		case '\n':
			goto happy;
		case '\t':
			c = ' ';
		default:
			*p++ = c;
		}
happy:	*u = n;
	*ior = 0;
	f->n++;
	return TRUE;
}

fpos_t
file_copy (char *src, char *dst, fpos_t limit)
/*
 * copies file, but maximum limit characters.
 * Returns destination file length if successful, -1 otherwise
 */
{
	FILE *f, *g;
	char buf [BUFSIZ];
	fpos_t n, m;

	if ((f = fopen (src, "rb")) == NULL)
		return 0;
	if ((g = fopen (dst, "wb")) == NULL)
	{
		fclose (f);
		return 0;
	}
	for (m = limit; m; m -= n)
	{
		n = BUFSIZ < m ? BUFSIZ : m;
		n = fread (buf, 1, n, f);
		if (n == 0 || n != fwrite (buf, 1, n, g))
			break;
	}
	n = ferror (f) || ferror (g);
	fclose (f);
	fclose (g);
	return n ? (fpos_t)-1 : limit - m;
}

int
file_move (char *src, char *dst)
{
	return	rename (src, dst) == 0 ? 1
		: file_copy (src, dst, LONG_MAX) != (fpos_t)-1
			&& remove (src) == 0;
}

int
lengthen_file (char *fn, fpos_t n)
{
	FILE *f = fopen (fn, "ab");

	if (f == NULL)
		return 0;
	while (n--)
		if (putc (' ', f) == EOF)
		{
			fclose (f);
			return 0;
		}
	fclose (f);
	return 1;
}

int
resize (char *fn, fpos_t size)
/* returns 1 if successful, 0 otherwise */
{
	char tfn [L_tmpnam];
	fpos_t old, len;
	FILE *f;

	f = fopen (fn, "rb");
	if (f == NULL)
		return 0;
	old = fsize (f);
	fclose (f);
	if (old == (fpos_t)-1)
		return 0;
	if (old <= size)
		return lengthen_file (fn, size - old);
	tmpnam (tfn);
	len = file_copy (fn, tfn, size);
	if (len == size && remove (fn) == 0)
		return file_move (tfn, fn);
	remove (tfn);
	return 0;
}

int
resize_file (File *f, fpos_t size)
{
	int r;

	if (f == NULL || f->f == NULL)
		throw (THROW_FILE_NEX);
	fclose (f->f);
	r = resize (f->name, size);
	f->f = fopen (f->name, f->mdstr);
	return r;
}

int
file_access (char *fn, int n)
/* return best possible access method, */
/* 0 if no access but file exists, -1 if file not existing (for you) */
{
	char buf [80];

	store_asciiz (fn, n, buf, sizeof buf);
	if (access (buf, F_OK) != 0)
		return -1;
	if (access (buf, R_OK|W_OK) == 0)
		return FMODE_RW;
	if (access (buf, R_OK) == 0)
		return FMODE_RO;
	if (access (buf, W_OK) == 0)
		return FMODE_WO;
	return 0;
}


/*****************************************************************************/
/* source input								     */
/*****************************************************************************/

/* 1. read from terminal */

code (query)
{
	sys.srcid = 0;
	sys.blk = 0;
	sys.in = 0;
	sys.tib = membot.tib;
	sys.ntib = (option.noterm ? expect : accept) (sys.tib, TIB_SIZE);
	sys.span = sys.ntib;
}

/* 2. read from text-file */

int
next_line (void)
{
	Cell ior;

	SRC->len = sizeof SRC->buffer;
	if (!read_line (SRC->buffer, &SRC->len, SRC, &ior))
		return 0;
	sys.tib = SRC->buffer;
	sys.ntib = SRC->len;
	sys.blk = 0;
	sys.in = 0;
	return 1;
}

/* 3. read from block-file */

int
use_block_file (char *name, int len)
{
	int mode;
	File *f;

	mode = file_access (name, len);
	if (mode == -1)
		return FALSE;
	f = open_file (name, len, mode + FMODE_BIN);
	if (f == NULL)
		return FALSE;
	if (sys.file)
	{
		save_buffers_();
		close_file (sys.file);
	}
	sys.file = f;
	return TRUE;
}

void
read_write (File *f, char *p, uCell n, Flag readflag)
/* very traditional block read/write primitive */
{
	fpos_t len;
	
	question_file_open (f);
	clearerr (f->f);
	if (n > f->size)
		throw (THROW_INVALID_BLOCK);
	if (readflag && n == f->size)
	{
		memset (p, ' ', BPBUF);
		return;
	}
	if (fseek (f->f, n * BPBUF, SEEK_SET) != 0)
		file_error ();
	if (readflag)
	{
		len = fread (p, 1, BPBUF, f->f);
		if (ferror (f->f))
			file_error ();
		memset (p + len, ' ', BPBUF - len);
	}
	else
	{
		len = fwrite (p, 1, BPBUF, f->f);
		if (len < BPBUF || ferror (f->f))
			file_error ();
		if (n == f->size)
			f->size++;
	}
	return;
}

char *
buffer (uCell n, int *reload)
{
	File *f;

	f = sys.file;
	if (f->n != n)
	{
		if (f->updated)
			read_write (f, f->buffer, f->n, FALSE);
		f->n = n;
		*reload = 1;
	}
	else
		*reload = 0;
	return f->buffer;
}

char *
block (uCell n)
{
	char *p;
	int reload;

	p = buffer (n, &reload);
	if (reload)
		read_write (sys.file, p, n, TRUE);
	return p;
}

/* dispatch input source */

void
source (char **p, int *n)
{
	switch (sys.srcid)
	{
	case -1:		/* string from EVALUATE */
		*p = sys.tib;
		*n = sys.ntib;
		break;
	case 0:			/* string from QUERY or BLOCK */
		if (sys.blk)
		{
			*p = block (sys.blk);
			*n = BPBUF;
		}
		else
		{
			*p = sys.tib;
			*n = sys.ntib;
		}
		break;
	default:		/* source line from text file */
		*p = SRC->buffer;
		*n = SRC->len;
	}
}

void
save_input (Input **p)
{
	DEC (*p, Input);
	(*p)->prev = sys.saved_input;
	sys.saved_input = (*p);
	(*p)->magic = INPUT_MAGIC;
	(*p)->srcid =	sys.srcid;
	(*p)->file =	sys.file;
	(*p)->blk =	sys.blk;
	(*p)->tib =	sys.tib;
	(*p)->ntib =	sys.ntib;
	(*p)->in =	sys.in;
}

void
restore_input (Input **p)
{
	if ((*p)->magic != INPUT_MAGIC)
		throw (THROW_ARG_TYPE);
	sys.srcid =	(*p)->srcid;
	sys.file =	(*p)->file;
	sys.blk =	(*p)->blk;
	sys.tib =	(*p)->tib;
	sys.ntib =	(*p)->ntib;
	sys.in =	(*p)->in;
	sys.saved_input = (*p)->prev;
	INC (*p, Input);
}

int
refill (void)
{
	switch (sys.srcid)
	{
	case -1:
		return 0;
	case 0:
		if (sys.blk)
		{
			sys.blk++;
			sys.in = 0;
		}
		else
			query_();
		return 1;
	default:
		return next_line ();
	}
}

int
parse (char del, char **p, uCell *l)
{
	char *q;
	int i, n;

	source (&q, &n);
	q += sys.in;
	n -= sys.in;
	for (i = 0; i < n && q [i] != del; i++);
	*p = q;
	*l = i;
	sys.in += i;
	if (i == n)
		return 0;
	sys.in++;
	return 1;
}

char *
word (char del)
{
	char *p, *q;
	int n, i;

	source (&q, &n);
	q += sys.in;
	n -= sys.in;
	for (i = 0; i < n && *q == del; i++)
		q++;
	n -= i;
	sys.in += i;
	p = (char *)sys.dp + 1;
	for (i = 0; i < n && *q != del; i++)
		*p++ = *q++;
	sys.in += i + (i < n);
	*p = '\0';
	*sys.dp = i;
	return (char *)sys.dp;
}


/*****************************************************************************/
/* dictionary and words lists						     */
/*****************************************************************************/


/* locals */

int
find_local (char *nm, int l)
{
	char name [32];
	int i;

	store_asciiz (name, l, name, sizeof name);
	if (sys.lower_case)
		to_upper (name, l);
	for (i = 0; i < *sys.locals; i++)
		if (strcmp (name, sys.local [i]) == 0)
			return *sys.locals - i + 1;
	return 0;
}

void
new_local (char *nm, int l)
{
	char name [32];		/* save nm from HERE while compiling */
				/* locals_bar_execution_() */
	question_comp_();
	if (l == 0)
		return;
	if (l > 31)
		throw (THROW_NAME_TOO_LONG);
	memcpy (name, nm, l);
	if (sys.lower_case)
		to_upper (name, l);
	if (sys.locals == NULL)
	{
		COMPILE (locals_bar);
		sys.locals = (Cell *)sys.dp;
		COMMA (0);
	}
	if (find_local (name, l))
		throw (THROW_INVALID_NAME);
	store_asciiz (name, l, sys.local [(*sys.locals)++], 32);
}

static int
compile_local (char *name, int len)
{
	int n;

	if ((n = find_local (name, len)) == 0)
		return 0;
	COMPILE (local);
	COMMA (n);
	return 1;
}


/* word list and forget */

Wordl *
word_list (void)
/* create a word list in the dictionary */
{
	Wordl *w = (Wordl *)sys.dp;
	INC (sys.dp, Wordl);
	ZERO (w->thread);
	w->prev = sys.voclk;
	sys.voclk = w;
	return w;
}

void
forget (void *above)
{
	Wordl *wl;

	if ((Byte *)above < sys.fence)
		throw (THROW_INVALID_FORGET);
	for (wl = sys.voclk; wl != NULL; wl = wl->prev)
	{
		char **p = wl->thread;
		int i;

		for (i = THREADS; --i >= 0; p++)
			while (*p >= (char *)above)
				*p = *name_to_link (*p);
	}
	/* unchain word lists above above */
	while (sys.voclk >= (Wordl *)above)
		sys.voclk = sys.voclk->prev;
	sys.dp = above;
	if (sys.current >= (Wordl *)above)
		throw (THROW_CURRENT_DELETED);
}

/* pick the right thread */

int
wl_hash (char *s, int l)
/* s string, l length of string, returns hash-code for that name */
{
	int n = *s++ - '@';

	while (--l > 0)
		n = n * 3 + *s++ - '@';
	return n & (THREADS - 1);
}

char **
thrwlw (Wordl *w)
/* find the thread with the latest word in the given word list */
{
	int n = THREADS;
	char **p, **s = w->thread;

	for (p = s++; --n; s++)
		if (*s > *p)
			p = s;
	return p;
}

char *
latest (void)
{
	return *thrwlw (sys.current);
}

/* search a header */

static char *
search_thread (char *nm, int l, char *t)
{
	char name [32];

	if (l > 31)
		return NULL;
	memcpy (name, nm, l);
	if (sys.lower_case)
		to_upper (name, l);
	while (t)
	{
		if ((*t & 0x3F) == l && strncmp (name, t + 1, l) == 0)
			break;
		t = *name_to_link (t);
	}
	return t;
}

char *
search_wordlist (char *nm, int l, Wordl *w)
{
	return search_thread (nm, l, w->thread [wl_hash (nm, l)]);
}

char *
find (char *nm, int l)
/* search all word lists in the search order for name, return NFA */
{
	Wordl **p, **q;
	char *w = NULL;
	int n = wl_hash (nm, l);

	for (p = sys.context; !w && p <= &sys.only; p++)
	{
		if (!*p) continue;
		for (q = sys.context; *q != *p; q++);
		if (q != p) continue;
		w = search_thread (nm, l, (*p)->thread [n]);
	}
	return w;
}

char *
tick (CFA *xt)			/* tick next word, store CFA, */
{				/* return count byte of name field */
	char *p;		/* (to detect immediacy) */

	p = word (' ');
	p = find ((char *)p + 1, *(Byte *)p);
	if (!p) throw (THROW_UNDEFINED);
	*xt = name_from (p);
	return p;
}

/* create a header */

Cell
aligned (Cell n)
{
	while (!ALIGNED (n)) n++;
	return n;
}

char *
alloc_string (char *s, int len)
/* writes string into dictionary, preceeded with count byte, returns address */
{
	char *p = (char *)sys.dp;

	if (len >= (1 << CHAR_BIT))
		throw (THROW_ARG_TYPE);
	*sys.dp++ = len;	/* store count byte */
	while (--len >= 0)	/* store string */
		*sys.dp++ = (Byte)*s++;
	align_();
	return p;
}

char *
alloc_parsed_string (char del)
{
	char *p;
	uCell n;

	parse (del, &p, &n);
	return alloc_string (p, (int)n);
}

static void			/* written to cfa by make_head() */
illegal_xt (void)
{
	throw (THROW_INVALID_NAME);
}

Head *
make_head (char *name, int count, char flags, Wordl *wid)
/* make a new dictionary entry in the word list identified by wid */
/* flags is a combination of IMMEDIATE and SMUDGED */
{
	Head *h;
	char *nf;
	int hc;

	if (count == 0)
		throw (THROW_ZERO_NAME);
	if (count > 0x1F)
		throw (THROW_NAME_TOO_LONG);
	if (find (name, count))
		outf ("\"%.*s\" is redefined\n", count, name);
	nf = alloc_string (name, count);
	if (sys.lower_case)
		to_upper (nf + 1, *(Byte *)nf);
	*nf |= 0x80 | flags;
	hc = wl_hash (name, count);
	h = (Head *)sys.dp;
	INC (sys.dp, Head);
	h->l = wid->thread [hc];
	wid->thread [hc] = nf;
	h->h = NULL;
	h->c = illegal_xt;
	return h;
}

void
header (pcode cfa, char flags)
{
	char *p = word (' ');
	make_head (p + 1, *(Byte *)p, flags, sys.current)->c = cfa;
}

/* navigation in the header */

char *
link_to_name (char **l)
/* scan backward for count byte preceeding name of definition */
{
	char *p = (char *)l;
	int n;

	while (*--p == '\0');
	for (n = 0; n < 32; n++, p--)
		if (*p & 0x80 && (*p & 0x1F) == n)
			return p;
	return NULL;
}

char **
name_to_link (char *p)
{
	p += 1 + (*p & 0x1F);
	while (!ALIGNED (p)) p++;
	return (char **)p;
}

CFA
name_from (char *p)
{
	return LINK_FROM (name_to_link (p));
}

char *
to_name (CFA c)
{
	return link_to_name (TO_LINK (c));
}

CFA
runtime (void)
{
	return name_from (latest ());
}

void
dot_name (char *nfa)
{
	char buf [32];
	int len;

	if (!nfa)
	{
		outs ("<???> ");
		return;
	}
	len = *nfa++ & 0x1F;
	strncpy (buf, nfa, len);
	buf [len] = '\0';
	outs (buf);
	space_();
}

/* load a list of words into the dictionary */

static int
load_words (struct words *wl, Wordl *wid)
{
	struct word *w = wl->w;
	int i;

	for (i = wl->n; --i >= 0; w++)
	{
		Head *h = make_head (
				w->name + 1,
				strlen (w->name + 1),
				*w->name & 0200 ? IMMEDIATE : 0,
				wid);
		switch (*(Byte *)w->name & ~0200)
		{
		case CO_def:
			h->c = (pcode)w->cfa;
			break;
		case SV_def:
			h->c = sysvar_runtime;
			COMMA (w->cfa);
			break;
		case SC_def:
			h->c = sysconst_runtime;
			COMMA (w->cfa);
			break;
		case OC_def:
			h->c = constant_runtime;
			COMMA (w->cfa);
			break;
		}
	}
	if (option.debug)
		outf ("preloaded %3d words of %s\n",
		      wl->n, wl->name);
	return wl->n;
}

#if DEBUG
static void
word_list_statistics (Wordl *w, int *n)
{
	char *thread [THREADS];
	int i;

	memcpy (thread, w->thread, sizeof thread);
	for (i = 0; i < THREADS; i++)
		for (n [i] = 0; thread [i]; n [i]++)
			thread [i] = *name_to_link (thread [i]);
}
#endif

void
dictionary_preload (void)
{
	extern struct words
		core_words,		block_words,
		double_words,		exception_words,
		facility_words,		file_words,
		floating_words,		locals_words,
		memory_words,		toolkit_words,
		search_words,		string_words,
		misc_words;
	static struct words *set [] =
	{
		&misc_words,		&string_words,
		&toolkit_words,		&memory_words,
		&locals_words,		&floating_words,
		&file_words,		&facility_words,
		&exception_words,	&double_words,
		&block_words,		&core_words
	};
	Wordl *forth, *only;
	int i, sum;
	
	memset (membot.pfa, 0, memsiz.pfa);
	sys.dp = membot.pfa;
	only = word_list ();
	forth = word_list ();
	sum = load_words (&search_words, only);
	for (i = 0; i < DIM (set); i++)
		sum += load_words (set [i], forth);
	if (option.debug)
	{
		outf ("preloaded %3d words total.\n", sum);
#if DEBUG
	{
		int stat [THREADS];
		printf ("Words per thread:\nFORTH: ");
		word_list_statistics (forth, stat);
		for (i = 0; i < THREADS; i++)
			printf ("%3d ", stat [i]);
		printf ("\nONLY:  ");
		word_list_statistics (only, stat);
		for (i = 0; i < THREADS; i++)
			printf ("%3d ", stat [i]);
	}
#endif
	}
}


/*****************************************************************************/
/* inner and outer interpreter						     */
/*****************************************************************************/

Code (longjmp)			/* longjmp via *(jmp_buf*) following inline */
{				/* purpose: stop the inner interpreter */
	longjmp (**(jmp_buf **)ip, 1);
}

static pcode longjmp_p = longjmp_;

void
run_forth (CFA xt)		/* Run a forth word from within C-code. */
{				/* This is the inner interpreter. */
	jmp_buf stop;
	CFA list [3];
	CFA *saved_ip;

	list [0] = xt;
	list [1] = &longjmp_p;
	list [2] = (CFA)&stop;
	saved_ip = ip;
	ip = list;
	if (setjmp (stop))
	{
		ip = saved_ip;
		return;
	}
	for (;;)
	{
		w = *ip++;
		(**w++) ();
	}
}

code (interpret)
{
	char *s, *p;
	int len;
	dCell d;
	double f;

	for (;;)
	{
		for (;;)
		{
			p = word (' ');
			if ((len = *(Byte *)p++) != 0)
				break;
			switch (sys.srcid)
			{
			default:
				if (next_line ())
					continue;
			case 0:
			case -1:
				return;
			}
		}
		if (sys.state)
		{
			if (sys.locals && compile_local (p, len))
				continue;
			s = find (p, len);
			if (s != NULL)
			{
				if (*s & IMMEDIATE)
				{
					run_forth (name_from (s));
					question_stack_();
				}
				else
					COMMA (name_from (s));
				continue;
			}
			if (number_question (p, len, &d))
			{
				if (sys.dpl >= 0)
				{
					COMPILE (two_literal);
					COMMA (d.hi);
				}
				else
					COMPILE (literal);
				COMMA (d.lo);
				continue;
			}
			if (sys.base == 10 && floating_question (p, len, &f))
			{
				COMPILE (f_literal);
				FCOMMA (f);
				continue;
			}
		}
		else
		{
			s = find (p, len);
			if (s != NULL)
			{
				run_forth (name_from (s));
				question_stack_();
				continue;
			}
			if (number_question (p, len, &d))
			{
				*--sp = d.lo;
				if (sys.dpl >= 0)
					*--sp = d.hi;
				continue;
			}
			if (sys.base == 10 && floating_question (p, len, &f))
			{
				*--fp = f;
				continue;
			}
		}
		throw (THROW_UNDEFINED);
	}
}

void
load (uCell blk)
{
	if (blk == 0)
		throw (THROW_INVALID_BLOCK);
	save_input ((Input **)&rp);
	sys.srcid = 0;
	sys.blk = blk;
	sys.in = 0;
	interpret_();
	restore_input ((Input **)&rp);
}

void
include_file (File *f)
{
	if (f == NULL || f->f == NULL)
		throw (THROW_FILE_NEX);
	save_input ((Input **)&rp);
	sys.srcid = (Cell)f;
	sys.blk = 0;
	sys.in = 0;
	interpret_();
	restore_input ((Input **)&rp);
}

void
included (char *fn, int n)
{
	File *f;

	f = open_file (fn, n, FMODE_RO);
	include_file (f);
	close_file (f);
}


/*****************************************************************************/
/* QUIT, ABORT and exception handling					     */
/*****************************************************************************/

code (quit)
{
	rp = sys.r0;
	sys.state = FALSE;
	sys.catch = NULL;
	if (option.incfile)
	{
		char *fn = option.incfile;
		option.incfile = NULL;
		included (fn, strlen (fn));
	}
	for (;;)
	{
		cr_();
		query_();
		interpret_();
		if (!sys.state)
			cputs ("ok");
	}
}

jmp_buf abort_dest;

void
do_abort (void)
{
	setjmp (abort_dest);
	sp = sys.s0;
	fp = sys.f0;
	lp = NULL;
	only_();
	forth_();
	also_();
	definitions_();
	decimal_();
	quit_();
}

void
abortq (char *fmt, ...)
{
	char buf [80];
	va_list p;
	int r;

	va_start (p, s);
	r = vsprintf (buf, fmt, p);
	va_end (p);
	outf ("\nError: \"%.*s\" %s\n", *sys.dp, sys.dp + 1, buf);
	if (sys.blk)
	{
		dot_line (sys.blk, sys.in / 64);
		outf ("\n%*s", sys.in % 64, "^");
	}
	else
	{
		type (sys.tib, sys.ntib);
		outf ("\n%*s", sys.in, "^");
	}
	longjmp (abort_dest, 2);
}

static char *throw_code_explanation [] =
{
	/*  -1 */ "ABORT",
	/*  -2 */ "ABORT\"",
	/*  -3 */ "stack overflow",
	/*  -4 */ "stack underflow",
	/*  -5 */ "return stack overflow",
	/*  -6 */ "return stack underflow",
	/*  -7 */ "do-loops nested too deeply during execution",
	/*  -8 */ "dictionary overflow",
	/*  -9 */ "invalid memory address",
	/* -10 */ "division by zero",
	/* -11 */ "result out of range",
	/* -12 */ "argument type mismatch",
	/* -13 */ "undefined word",
	/* -14 */ "interpreting a compile-only word",
	/* -15 */ "invalid FORGET",
	/* -16 */ "attempt to use a zero-length string as a name",
	/* -17 */ "pictured numeric output string overflow",
	/* -18 */ "parsed string overflow",
	/* -19 */ "word name too long",
	/* -20 */ "write to a read-only location",
	/* -21 */ "unsupported operation",
	/* -22 */ "control structure mismatch",
	/* -23 */ "address alignment exception",
	/* -24 */ "invalid numeric argument",
	/* -25 */ "return stack imbalance",
	/* -26 */ "loop parameters unavailable",
	/* -27 */ "invalid recursion",
	/* -28 */ "user interrupt",
	/* -29 */ "compiler nesting",
	/* -30 */ "obsolescent feature",
	/* -31 */ ">BODY used on non-CREATEDd definition",
	/* -32 */ "invalid name argument",
	/* -33 */ "block read exception",
	/* -34 */ "block write exception",
	/* -35 */ "invalid block number",
	/* -36 */ "invalid file position",
	/* -37 */ "file I/O exception",
	/* -38 */ "non-existent file",
	/* -39 */ "unexpected end of file",
	/* -40 */ "invalid BASE for floating-point conversion",
	/* -41 */ "loss of precision",
	/* -42 */ "floating-point divide by zero",
	/* -43 */ "floating-point result out of range",
	/* -44 */ "floating-point stack overflow",
	/* -45 */ "floating-point stack underflow",
	/* -46 */ "floating-point invalid argument",
	/* -47 */ "compilation word list deleted",
	/* -48 */ "invalid POSTPONE",
	/* -49 */ "search-order overflow",
	/* -50 */ "search-order underflow",
	/* -51 */ "compilation word list changed",
	/* -52 */ "control flow stack overflow",
	/* -53 */ "exception stack overflow",
	/* -54 */ "floating-point underflow",
	/* -55 */ "floating-point unidentified fault",
	/* -56 */ "QUIT",
	/* -57 */ "error in sending or receiving a character",
	/* -58 */ "[IF], [ELSE] or [THEN] error"
};

int
catch (CFA xt)
{
	Except *x = DEC (rp, Except);
	int code;

	x->magic = EXCEPTION_MAGIC;
	x->ip = ip;
	x->sp = sp;
	x->input = sys.saved_input;
	x->prev = sys.catch;
	sys.catch = x;
	code = setjmp (x->jmp);
	if (!code)
		run_forth (xt);
	sys.catch = x->prev;
	rp = (CFA **)&x [1];
	return code;
}

void
throw (int code, ...)
{
	Except *x = sys.catch;

	if (x && x->magic == EXCEPTION_MAGIC)
	{
		ip = x->ip;
		sp = x->sp;
		while (sys.saved_input != x->input)
		{
			rp = (CFA **)sys.saved_input;
			restore_input ((Input **)&rp);
		}
		longjmp (x->jmp, code);
	}
	if (-1 == code)
		longjmp (abort_dest, 2);
	if (-2 == code)
	{
		va_list p;
		char *msg;
		int len;

		va_start (p, code);
		msg = va_arg (p, char *);
		len = va_arg (p, int);
		va_end (p);
		abortq ("%.*s", len, msg);
	}
	if (-3 - DIM (throw_code_explanation) < code && code <= -1)
		abortq (throw_code_explanation [-1 - code]);
	if (-4096 < code && code <= -256)
		abortq ("[%d] %s", -256 - code,	strerror (-256 - code));
	abortq ("throw %d unassigned", code);
}

void
question_pairs (Cell n)
{
	if (n != *sp++)
		throw (THROW_CONTROL_MISMATCH);
}

void
question_file_open (File *f)
{
	if (f == NULL || f->f == NULL)
		throw (THROW_FILE_NEX);
}
