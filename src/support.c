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
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * This file is version 0.9.1 of 15-Dec-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * support.c ---	Subroutines for the Forth-System
 * (duz 09Jul93)
 */

#include "sysdep.h"
#include "syserr.h"
#include "term.h"
#include "lined.h"

#include "forth.h"
#include "support.h"
#include "compiler.h"
#include "dblsub.h"

#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>
#include <setjmp.h>

#include <signal.h>
#include <unistd.h>


/*****************************************************************************/
/* miscellaneous execution semantics and runtimes			     */
/*****************************************************************************/

code (noop) {}

void
sysvar_runtime (void)
{
  *--sp = *(Cell *)(w + 1);
}

void
sysconst_runtime (void)
{
  *--sp = **(Cell **)(w + 1);
}

void				/* compiles the execution semantics */
compile1 (void)			/* of a state smart word */
{
  question_comp_();
  COMMA (&((Semant **)w) [-1]->exec [0]);
}

void				/* compiles the alternative exec.sem. */
compile2 (void)			/* of an even smarter word (e.g. TO) */
{
  question_comp_();
  COMMA (&((Seman2 **)w) [-1]->exec [1]);
}


/*****************************************************************************/
/* strings								     */
/*****************************************************************************/

void
to_lower (char *p, int n)	/* tolower() applied to counted string */
{
  while (--n >= 0)
    *p = tolower (*p), p++;
}

void
to_upper (char *p, int n)	/* toupper() applied to counted string */
{
  while (--n >= 0)
    *p = toupper (*p), p++;
}

char *
stpcpy (char *dst, const char *src)
/* like strcpy() but return end of destination string. */
{
  while ((*dst++ = *src++) != '\0');
  return dst - 1;
}

char *
expand_filename (char *nm, char *path, char *ext, char *fn)
/*
 * nm	file name input, short
 * path	search path for files
 * ext	default file extensions
 * fn	full file name, output
 */
{
  char buf [256], *p, *q, *e;
  char *home = getenv ("HOME");

  if (path == NULL)
    path = ".";
  while (*path)
    {
      p = buf;
      while (*path == PATH_DELIMITER) path++;
      while (*path && *path != PATH_DELIMITER)
	if (*path == '~' && home)
	  p = stpcpy (p, home), path++;
	else
	  *p++ = *path++;
      *p++ = DIR_DELIMITER;
      p = stpcpy (p, nm);
      if (access (buf, F_OK) == 0)
	{
	  strcpy (fn, buf);
	  return fn;
	}
      for (e = ext; *e; )
	{
	  q = p;
	  while (*e == PATH_DELIMITER) e++;
	  while (*e && *e != PATH_DELIMITER)
	    *q++ = *e++;
	  *q = '\0';
	  if (access (buf, F_OK) == 0)
	    {
	      strcpy (fn, buf);
	      return fn;
	    }
	}
    }
  stpcpy (fn, nm);
  return fn;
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
      char *p = (char *)memchr (p1, *(Byte *)p2, u1 + 1);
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
/* unsigned and floored divide and number i/o conversion		     */
/*****************************************************************************/

udiv_t
udiv (uCell num, uCell denom)	/* unsigned divide procedure, single prec */
{
  udiv_t res;

  res.quot = num / denom;
  res.rem = num % denom;
  return res;
}

fdiv_t
fdiv (Cell num, Cell denom)	/* floored divide procedure, single prec */
{
  fdiv_t res;

  res.quot = num / denom;
  res.rem = num % denom;
  if (res.rem && (num ^ denom) < 0)
    res.quot--,
    res.rem += denom;
  return res;
}

uCell
u_d_div (udCell *ud, uCell denom)
/* Divides *ud by denom, leaves result in *ud, returns remainder. */
/* For number output conversion: dividing by BASE. */
{
  udCell nom = *ud;
  udiv_t h;

  h = udiv (D0 (nom), denom);
  D0 (*ud) = h.quot;
  D0 (nom) = h.rem;
  h = udiv (nom.hi, denom);
  D1 (*ud) = h.quot;
  D1 (nom) = h.rem;
  h = udiv (CELL (D1 (nom), D2 (nom)), denom);
  D2 (*ud) = h.quot;
  D2 (nom) = h.rem;
  h = udiv (nom.lo, denom);
  D3 (*ud) = h.quot;
  return h.rem;
}

void
u_d_mul (udCell *ud, uCell w, uCell c)
/* Computes *ud * w + c, where w is actually only half of a Cell in size. */
/* Leaves result in *ud. */
/* For number input conversion: multiply by BASE and add digit. */
{
  c += D3 (*ud) * w; D3 (*ud) = W1 (c); c >>= HALFCELL;
  c += D2 (*ud) * w; D2 (*ud) = W1 (c); c >>= HALFCELL;
  c += D1 (*ud) * w; D1 (*ud) = W1 (c); c >>= HALFCELL;
  D0 (*ud) = D0 (*ud) * w + c;
}

int
dig2num (Byte c, uCell *n, uCell base)
/* get value of digit c into *n, return flag: valid digit */
{
  if (c < '0')
    return FALSE;
  if (c <= '9')
    c -= '0';
  else
    {
      if (sys.lower_case)
	c = toupper (c);
      if (c < 'A')
	return FALSE;
      if (c <= 'Z')
	c -= 'A' - ('9' - '0' + 1);
      else
	{
	  if (sys.lower_case || c < 'a')
	    return FALSE;
	  c -= 'a' - ('9' - '0' + 1) - ('Z' - 'A' + 1);
	}
    }
  if (c >= base)
    return FALSE;
  *n = c;
  return TRUE;
}

char
num2dig (uCell n)		/* make digit */
{
  return (char)(n <= 9 ? n + '0' : n + 'A' - 10);
}

void
hold (char c)			/* insert into pictured numeric output string*/
{
  if (sys.hld <= (char *)sys.dp)
    throw (THROW_PICNUM_OVER);
  *--sys.hld = c;
}

char *
to_number (char *p, uCell *n, udCell *d, uCell base)
{
  for ( ; *n > 0; p++, --*n)
    {
      uCell c;
      if (!dig2num (*p, &c, base))
	break;
      u_d_mul (d, base, c);
      if (sys.dpl >= 0)
	sys.dpl++;
    }
  return p;
}

int
number_question (char *p, uCell n, dCell *d)
{
  uCell base = 0;
  int sign = 0;

  for ( ; n; p++, n--)
    {
      switch (*p)
	{
	default:
	  break;
	case '-':
	  if (sign) return 0;
	  sign = 1;
	  continue;
#if PREFIX_HEX
	case PREFIX_HEX:
	  if (base) return 0;
	  base = 16;
	  continue;
#endif
#if PREFIX_BINARY
	case PREFIX_BINARY:
	  if (base) return 0;
	  base = 2;
	  continue;
#endif
	}
      break;
    }
  if (base == 0)
    base = sys.base;
  d->lo = d->hi = 0;
  sys.dpl = -1;
  p = to_number (p, &n, (udCell *)d, base);
  if (n == 0) goto happy;
  if (*p != '.') return 0;
  sys.dpl = 0; p++; n--;
  p = to_number (p, &n, (udCell *)d, base);
  if (n != 0) return 0;
 happy:
  if (sign) dnegate (d);
  return 1;
}

Flag
to_float (char *p, Cell n, double *f)
{
  char buf [80], *q;
  double res;

  while (n > 0 && isspace (p [n - 1]))
    n--;
  if (n == 0)
    {
      *f = 0;
      return TRUE;
    }
  store_asciiz (p, n, buf, sizeof buf);
  if (sys.lower_case)
    to_upper (buf, n);
  q = strrchr (buf, 'D');
  if (q) *q = 'E';
  if (buf [n - 1] == 'E')
    {
      buf [n++] = '0';
      buf [n] = '\0';
    }
  res = strtod (buf, &p);
  if (p && p != buf + n)
    return FALSE;
  *f = res;
  return TRUE;
}

/* These are for internal use only (SEE and debugger), */
/* The real `UD.R' etc. words use HOLD and the memory area below PAD */

char *
str_ud_dot_r (udCell ud, char *p, int w, int base)
{
  *--p = '\0';
  do
    {
      *--p = num2dig (u_d_div (&ud, base));
      w--;
    }
  while (ud.lo || ud.hi);
  while (w > 0)
    *--p = ' ', w--;
  return p;
}

char *
str_d_dot_r (dCell d, char *p, int w, int base)
{
  int sign = 0;

  if (d.hi < 0)
    dnegate (&d), sign = 1;
  *--p = '\0';
  do
    {
      *--p = num2dig (u_d_div ((udCell *)&d, base));
      w--;
    }
  while (d.lo || d.hi);
  if (sign)
    *--p = '-', w--;
  while (w > 0)
    *--p = ' ', w--;
  return p;
}

char *
str_dot (Cell n, char *p, int base)
{
  dCell d;
  char *bl;

  *--p = '\0';
  bl = p - 1;
  d.lo = n;
  d.hi = n < 0 ? -1 : 0;
  p = str_d_dot_r (d, p, 0, base);
  *bl = ' ';
  return p;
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
  type (p + l * 64, 64);
}


/* input */

int
expect (char *p, Cell n)	/* EXPECT counted string from terminal, */
{				/* simple editing facility with Backspace, */
  int i;			/* very traditional, use lined() instead! */
  char c;

  for (i = 0; i < n; )
    {
      switch (c = getch ())
	{
	default:
	  p [i++] = c;
	  if (!option.noterm) outc (c);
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
	      bell ();
	      continue;
	    }
	  i--;
	  backspace_();
	  continue;
	}
    }
 fin: p [i] = 0;
  sys.span = i;
  return i;
}

int
accept (char *p, int n)		/* better input facility using lined() */
{
  extern struct lined accept_lined;

  accept_lined.string = p;
  accept_lined.max_length = n;
  lined (&accept_lined, NULL);
  space_();
  return accept_lined.length;
}

int
question_stop (void)		/* check for 'q' pressed */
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
question_cr (void)		/* like CR but stop after one screenful */
{				/* and return flag if 'q' pressed */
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
	sys.more = rows - 2;
	return 0;
      case '\r':
      case '\n':
	sys.more = 1;
	return 0;
      default:
	bell ();
      }
}


/*****************************************************************************/
/* files								     */
/*****************************************************************************/

static char open_mode [][4] =	/* mode strings for fopen() */
{
  "r",  "w",  "r+",		/* R/O W/O R/W */
  "rb", "wb", "r+b"		/* after application of BIN */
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
      {
	memset (f, 0, sizeof *f);
	return f;
      }
  return NULL;
}

int
file_access (char *fn)
/* return best possible access method, */
/* 0 if no access but file exists, -1 if file not existing (for you) */
{
  if (access (fn, F_OK) != 0)
    return -1;
  if (access (fn, R_OK | W_OK) == 0)
    return FMODE_RW;
  if (access (fn, R_OK) == 0)
    return FMODE_RO;
  if (access (fn, W_OK) == 0)
    return FMODE_WO;
  return 0;
}

File *
create_file (char *name, int len, int mode)
{
  File *f = free_file_slot ();
  if (f == NULL)
    return NULL;
  store_asciiz (name, len, f->name, sizeof f->name);
  f->mode = mode;
  switch (mode)			/* force file existence */
    {				/*  if mode other than W/O (BIN) */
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
  f->n = (unsigned)-1;
  return f;
}

File *
open_file (char *name, int len, int mode)
{
  File *f = free_file_slot ();
  if (f == NULL)
    return NULL;
  store_asciiz (name, len, f->name, sizeof f->name);
  f->mode = mode;
  strcpy (f->mdstr, open_mode [mode - FMODE_RO]);
  if ((f->f = fopen (f->name, f->mdstr)) == NULL)
    return NULL;
  f->size = fsize (f->f) / BPBUF;
  f->n = (unsigned)-1;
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
  return fseek (f->f, pos, SEEK_SET)
    ? errno : 0;
}

int
read_file (void *p, uCell *n, File *f)
{
  int m = fread (p, 1, *n, f->f);

  errno = 0;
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
  errno = 0;
  return fwrite (p, 1, n, f->f) != n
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
  return rename (src, dst) == 0
    ? 1
    : file_copy (src, dst, LONG_MAX) != (fpos_t)-1 &&
      remove (src) == 0;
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
systemf (char *s, ...)		/* issue a system() call after formatting */
{
  char buf [0x100];
  va_list p;
  int r;

  va_start (p, s);
  vsprintf (buf, s, p);
  system_terminal ();
#ifdef _POSIX_JOB_CONTROL
  {
    void (*cont) (int) = Signal (SIGCONT, SIG_IGN);
    void (*tstp) (int) = Signal (SIGTSTP, SIG_IGN);
#endif
    r = system (buf);
#ifdef _POSIX_JOB_CONTROL
    Signal (SIGCONT, cont);
    Signal (SIGTSTP, tstp);
  }
#endif
  interactive_terminal ();
  normal ();
  va_end (p);
  return r;
}


/*****************************************************************************/
/* source input								     */
/*****************************************************************************/

/* 1. read from terminal */

code (query)
{
  IN.srcid = 0;
  IN.blk = 0;
  IN.in = 0;
  IN.tib = membot.tib;
  IN.ntib = option.noterm
    ? expect (IN.tib, TIB_SIZE)
    : accept (IN.tib, TIB_SIZE);
  sys.span = IN.ntib;
}

/* 2. read from text-file */

int
next_line (void)
{
  Cell ior;

  SRCF->len = sizeof SRCF->buffer;
  if (!read_line (SRCF->buffer, &SRCF->len, SRCF, &ior))
    return 0;
  IN.tib = SRCF->buffer;
  IN.ntib = SRCF->len;
  IN.blk = 0;
  IN.in = 0;
  return 1;
}

/* 3. read from block-file */

int
use_block_file (char *name, int len)
{
  char nm [0x80], fn [0x100];
  int mode;
  File *f;

  store_asciiz (name, len, nm, sizeof nm);
  expand_filename (nm, option.blkpaths, option.blkext, fn);
  mode = file_access (fn);
  if (mode == -1)
    return FALSE;
  f = open_file (fn, strlen (fn), mode + FMODE_BIN);
  if (f == NULL)
    return FALSE;
  if (BLKF)
    {
      save_buffers_();
      close_file (BLKF);
    }
  BLKF = f;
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

  f = BLKF;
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
    read_write (BLKF, p, n, TRUE);
  return p;
}

/* dispatch input source */

void
source (char **p, int *n)
{
  switch (SRC)
    {
    case -1:			/* string from EVALUATE */
      *p = IN.tib;
      *n = IN.ntib;
      break;
    case 0:			/* string from QUERY or BLOCK */
      if (IN.blk)
	{
	  *p = block (IN.blk);
	  *n = BPBUF;
	}
      else
	{
	  *p = IN.tib;
	  *n = IN.ntib;
	}
      break;
    default:			/* source line from text file */
      *p = SRCF->buffer;
      *n = SRCF->len;
    }
}

void *
save_input (void *p)
{
  DEC (p, Iframe);
  ((Iframe *)p)->magic = INPUT_MAGIC;
  ((Iframe *)p)->in = IN;
  ((Iframe *)p)->prev = sys.saved_input;
  sys.saved_input = (Iframe *)p;
  return p;
}

void *
restore_input (void *p)
{
  if (((Iframe *)p)->magic != INPUT_MAGIC)
    throw (THROW_ARG_TYPE);
  IN = ((Iframe *)p)->in;
  sys.saved_input = ((Iframe *)p)->prev;
  INC (p, Iframe);
  return p;
}

int
refill (void)
{
  switch (SRC)
    {
    case -1:
      return 0;
    case 0:
      if (IN.blk)
	{
	  IN.blk++;
	  IN.in = 0;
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
  q += IN.in;
  n -= IN.in;
  for (i = 0; i < n && q [i] != del; i++);
  *p = q;
  *l = i;
  IN.in += i;
  if (i == n)
    return 0;
  IN.in++;
  return 1;
}

char *
word (char del)			/* action of WORD callable from C functions */
{
  char *p, *q;
  int n, i;

  source (&q, &n);
  q += IN.in;
  n -= IN.in;
  for (i = 0; i < n && *q == del; i++)
    q++;
  n -= i;
  IN.in += i;
  p = (char *)sys.dp + 1;
  for (i = 0; i < n && *q != del; i++)
    *p++ = *q++;
  IN.in += i + (i < n);
  *p = '\0';
  *sys.dp = i;
  return (char *)sys.dp;
}


/*****************************************************************************/
/* dictionary and words lists						     */
/*****************************************************************************/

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
forget (char *above)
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
  sys.dp = (Byte *)above;
  if (sys.current >= (Wordl *)above)
    throw (THROW_CURRENT_DELETED);
}

/* A vocabulary is organized as a mixture between hash-table and linked list.
 * (This is a practice you can observe in several systems.)
 * It works like this: Given a name, first a hash-code is generated. This
 * hash-code selects one of several linked lists called threads.
 * The hooks to these threads are stored in a table.
 * The body of a WORDLIST is essentially such an array of pointers to threads,
 * where in FIG-Forth it was just a pointer to the one and only linked list
 * a VOCABULARY consits of in these systems.
 */

int
wl_hash (char *s, int l)
/* s string, l length of string, returns hash-code for that name */
{
  int n = *s++ - '@';

  while (--l > 0)
    n = n * 37 + *s++ - '@';
  return n & (THREADS - 1);
}

/* If we want to traverse a WORDLIST in it's entirety, we must follow all
 * threads simultaneously. The following definition eases this by locating
 * the thread with the hook pointing to the highest memory location, assuming
 * that this thread contains the latest definition entered in the given
 * WORDLIST. For usage refer to the definition of WORDS.
 */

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

char *				/* return the NFA of the latest */
latest (void)			/* definition in the CURRENT WORDLIST */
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
  char *p;			/* (to detect immediacy) */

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
/* writes counted string into dictionary, returns address */
{
  char *p = (char *)sys.dp;

  if (len >= (1 << CHAR_BIT))
    throw (THROW_ARG_TYPE);
  *sys.dp++ = len;		/* store count byte */
  while (--len >= 0)		/* store string */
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
illegal_xt (void)		/* to give an error msg when calling */
{				/* a word without execution semantics */
  throw (THROW_INVALID_NAME);
}

static Head *
make_head (char *name, int count, char **nfa, Wordl *wid)
/* make a new dictionary entry in the word list identified by wid */
{
  Head *h;
  int hc;

  if (count == 0)
    throw (THROW_ZERO_NAME);
  if (count > 0x1F)
    throw (THROW_NAME_TOO_LONG);
  if (sys.redefined_msg && find (name, count))
    outf ("\"%.*s\" is redefined\n", count, name);
  *nfa = sys.last = alloc_string (name, count);
  if (sys.lower_case)
    to_upper (*nfa + 1, *(Byte *)*nfa);
  **nfa |= 0x80;
  hc = wl_hash (name, count);
  h = (Head *)sys.dp;
  INC (sys.dp, Head);
  h->link = wid->thread [hc];
  wid->thread [hc] = *nfa;
  h->aux = illegal_xt;
  h->cfa = illegal_xt;
  return h;
}

void
header (pcode cfa, char flags)
{
  char *p = word (' ');
  make_head (p + 1, *(Byte *)p, &p, sys.current)->cfa = cfa;
  *p |= flags;
}

/* navigation in the header */

char **
name_to_link (char *p)
{
  p += 1 + (*p & 0x1F);
  while (!ALIGNED (p)) p++;
  return (char **)p;
}

char *
link_to_name (char **l)
/* scan backward for count byte preceeding name of definition */
{
  char *p = (char *)l;
  int n;

  for (n = 0; *--p == '\0'; n++)
    if (n > 3)
      return NULL;
  for (n = 0; n < 32; n++, p--)
    {
      if (*p & 0x80 && (*p & 0x1F) == n)
	return p;
      if (!isprint (*p))
	return NULL;
    }
  return NULL;
}

Semant *			/* I don't like this either. */
to_semant (CFA cfa)
{
#define TO_SEMANT(CFA,ELEMENT) \
  ((Semant *)((char *)CFA - OFFSET_OF (Semant, ELEMENT)))
  Semant *s;

  s = TO_SEMANT (cfa, exec [0]);
  if (s->magic == SEMANT_MAGIC)
    return s;
  s = TO_SEMANT (cfa, exec [1]);
  if (s->magic == SEMANT_MAGIC)
    return s;
  return NULL;
#undef TO_SEMANT
}

CFA
link_from (char **lnk)
{
  return (CFA)((void **)lnk + 2);
}

char **
to_link (CFA cfa)
{
  Semant *s = to_semant (cfa);
  return s ? name_to_link (s->name)
           : (char **)cfa - 2;
}

CFA
name_from (char *p)
{
  return link_from (name_to_link (p));
}

char *
to_name (CFA c)
{
  return link_to_name (to_link (c));
}

CFA
runtime (void)
{
  return name_from (sys.last);
}

void
dot_name (char *nfa)
{
  int len;

  if (!nfa || !(*nfa & 0x80))
    {
      outs ("<\?\?\?> ");
      return;
    }
  len = *nfa++ & 0x1F;
  type (nfa, len);
  space_();
}

/* completion of word against dictionary */

static char *
search_incomplete (char *name, int len, Wordl *w)
/* traverses the entire given wordlist to find a matching word */
/* caution: clobbers *w. This is needed to be able to continue searching. */
{
  char **t, *s;

  for (t = thrwlw (w); *t; t = thrwlw (w))
    {
      s = *t;
      *t = *name_to_link (*t);
      if ((*s & 0x1F) >= len && strncmp (s + 1, name, len) == 0)
	return s;
    }
  return NULL;
}

static int
complete_word (char *in, int len, char *out)
{
  Wordl	w, **p, **q;
  char	*s, *t;			/* no, s and m are NOT used uninitialized */
  int	n, m, cnt = 0;

  for (p = sys.context; p <= &sys.only; p++)
    {
      if (!*p) continue;
      for (q = sys.context; *q != *p; q++);
      if (q != p) continue;
      for (w = **p; (t = search_incomplete (in, len, &w)); cnt++)
	if (cnt == 0)
	  {
	    s = t + 1;
	    m = *t & 0x1F;
	  }
	else
	  {
	    ++t;
	    for (n = 0; n < m; n++)
	      if (s [n] != t [n])
		break;
	    m = n;
	  }
    }
  if (cnt)
    store_asciiz (s, m, out, 32);
  return cnt;
}

int
complete_dictionary (char *in, char *out)
{
  char *lw, buf [32];
  int n;

  lw = strrchr (in, ' ');
  if (lw)
    lw++;
  else
    lw = in;
  memcpy (out, in, lw - in);
  to_upper (lw, strlen (lw));
  n = complete_word (lw, strlen (lw), buf);
  strcpy (&out [lw - in], buf);
  return n;
}

/* load a list of words into the dictionary */

static uCell finger_print;	/* identifies the system */

static int
load_words (struct words *wl, Wordl *wid)
{
  struct word *w = wl->w;
  Head *h;
  char *nfa;
  uCell fp = finger_print;
  int i;

  for (i = wl->n; --i >= 0; w++)
    {
      h = make_head (w->name + 1, strlen (w->name + 1), &nfa, wid);
      h->aux = illegal_xt;
      switch (*(Byte *)w->name)
	{
	case CS_def:
	  *nfa |= IMMEDIATE;
	  h->aux = w->ptr;
	  h->cfa = ((Semant *)w->ptr)->comp;
	  ((Semant *)w->ptr)->name = nfa;
	  break;
	case CI_def:
	  *nfa |= IMMEDIATE;
	case CO_def:
	  h->cfa = (pcode)w->ptr;
	  break;
	case SV_def:
	  h->cfa = sysvar_runtime;
	  COMMA (w->ptr);
	  break;
	case SC_def:
	  h->cfa = sysconst_runtime;
	  COMMA (w->ptr);
	  break;
	case OC_def:
	  h->cfa = constant_runtime;
	  COMMA (w->ptr);
	  break;
	case VO_def:
	  h->cfa = (pcode)w->ptr;
	  word_list ();
	  break;
	}
      fp = fp * 37 + (uCell)h->cfa * 7 + (uCell)&h->cfa;
    }
  finger_print = fp;
#if DEBUG
  if (option.debug)
    outf ("preloaded %3d words of %s\n",
	  wl->n, wl->name);
#endif
  return wl->n;
}

#if DEBUG
static void
word_list_statistics (Wordl *w, int *n)
{
  char *thread [THREADS];
  int i;

  COPY (thread, w->thread);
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
    double_words,	exception_words,
    facility_words,	file_words,
    floating_words,	locals_words,
    memory_words,	toolkit_words,
    search_words,	string_words,
    forth_83_words,	lpf83_words,
    misc_words,		debug_words;
  static struct words *set [] =
    {
      &core_words,	&block_words,
      &double_words,	&exception_words,
      &facility_words,	&file_words,
      &floating_words,	&locals_words,
      &memory_words,	&toolkit_words,
      /*&search_words,*/&string_words,
      &forth_83_words,	&lpf83_words,
      &misc_words,	&debug_words
    };
  Wordl only;			/* scratch ONLY word list */
  char *nfa;			/* to find the real ONLY and FORTH */
  int i, sum;

  finger_print = 0;
  memset (membot.pfa, 0, memsiz.pfa);
  sys.dp = membot.pfa;

  memset (&only, 0, sizeof only);
  sum = load_words (&search_words, &only);

  /* copy scratch ONLY and FORTH to real ONLY and FORTH: */
  nfa = search_wordlist ("ONLY", 4, &only);
  sys.only = (Wordl *)TO_BODY (name_from (nfa));
  COPY (sys.only->thread, only.thread);
  nfa = search_wordlist ("FORTH", 5, &only);
  sys.forth = (Wordl *)TO_BODY (name_from (nfa));

  for (i = DIM (set); --i >= 0; )
    sum += load_words (set [i], sys.forth);

  if (option.debug)
    {
      outf ("preloaded %3d words total.\n", sum);
#if DEBUG
      {
	int stat [THREADS];
	printf ("Words per thread:\nFORTH: ");
	word_list_statistics (sys.forth, stat);
	for (i = 0; i < THREADS; i++)
	  printf ("%3d ", stat [i]);
	printf ("\nONLY:  ");
	word_list_statistics (sys.only, stat);
	for (i = 0; i < THREADS; i++)
	  printf ("%3d ", stat [i]);
	printf ("\n\n");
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
  CFA *saved_ip;
  CFA list [3];
  jmp_buf stop;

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
      (**w) ();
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
	  switch (SRC)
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
		  COMPILE1 (two_literal);
		  COMMA (d.hi);
		}
	      else
		COMPILE1 (literal);
	      COMMA (d.lo);
	      continue;
	    }
	  if (sys.base == 10 && to_float (p, len, &f))
	    {
#if DFLOAT_ALIGN > CELL_ALIGN
	      if (DFALIGNED (sys.dp))
		COMPILE2 (f_literal);
#endif
	      COMPILE1 (f_literal);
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
	  if (sys.base == 10 && to_float (p, len, &f))
	    {
	      *--fp = f;
	      continue;
	    }
	}
      throw (THROW_UNDEFINED);
    }
}

void
evaluate (char *p, int n)
{
  rp = (CFA **)save_input (rp);
  IN.srcid = -1;
  IN.blk = 0;
  IN.tib = p;
  IN.ntib = n;
  IN.in = 0;
  interpret_();
  rp = (CFA **)restore_input (rp);
}

void
load (uCell blk)
{
  if (blk == 0)
    throw (THROW_INVALID_BLOCK);
  rp = (CFA **)save_input (rp);
  SRC = 0;
  IN.blk = blk;
  IN.in = 0;
  interpret_();
  rp = (CFA **)restore_input (rp);
}

void
include_file (File *f)
{
  if (f == NULL || f->f == NULL)
    throw (THROW_FILE_NEX);
  rp = (CFA **)save_input (rp);
  SRC = (Cell)f;
  IN.blk = 0;
  IN.in = 0;
  interpret_();
  rp = (CFA **)restore_input (rp);
}

void
included (char *name, int len)
{
  char nm [0x80], fn [0x100];
  File *f;

  store_asciiz (name, len, nm, sizeof nm);
  expand_filename (nm, option.incpaths, option.incext, fn);
  f = open_file (fn, strlen (fn), FMODE_RO);
  if (!f) throw (THROW_FILE_NEX);
  include_file (f);
  close_file (f);
}

static void
unnest_input (Iframe *p)
{
  while (sys.saved_input && sys.saved_input != p)
    {
      switch (IN.srcid)
	{
	case -1:
	case 0:
	  break;
	default:
	  close_file (SRCF);
	}
      rp = (CFA **)restore_input (sys.saved_input);
    }
}


/*****************************************************************************/
/* QUIT, ABORT and exception handling					     */
/*****************************************************************************/

static void real_throw (int, ...);
jmp_buf quit_dest;		/* QUIT and ABORT do a THROW which longjmp() */
jmp_buf abort_dest;		/* here thus C-stack gets cleaned up too */

static void
do_quit (void)
{
  setjmp (quit_dest);
  unnest_input (NULL);
  rp = sys.r0;
  lp = NULL;
  sys.state = FALSE;
  sys.catch = NULL;
  throw = real_throw;
  if (option.incfile)
    {
      char *fn = option.incfile;
      option.incfile = NULL;
      included (fn, strlen (fn));
    }
  if (option.stdio)
    {
      include_file (sys.stdIn);
      return;
    }
  for (;;)
    {
      cr_();
      query_();
      interpret_();
      question_stack_();
      if (!sys.state)
	cputs ("ok");
    }
}

void
do_abort (void)
{
  setjmp (abort_dest);
  sp = sys.s0;
  fp = sys.f0;
  only_runtime ();
  sys.context [0] = sys.forth;
  also_();
  definitions_();
  decimal_();
  standard_io_();
  do_quit ();
}

static void
show_error (char *fmt, ...)
{
  char buf [128];
  va_list p;
  int n;

  sys.err = IN;			/* save input specification of error */
  va_start (p, fmt);
  vsprintf (buf, fmt, p);
  va_end (p);
  outf ("\nError: \"%.*s\" %s\n", *sys.dp, sys.dp + 1, buf);
  switch (SRC)
    {
    case 0:
      if (IN.blk && BLKF && !ferror (BLKF->f))
	{
	  outf ("Block %lu line %d:\n",
		(unsigned long)IN.blk, (int)IN.in / 64);
	  dot_line (IN.blk, IN.in / 64);
	  n = IN.in % 64;
	  break;
	}
    case -1:
      type (IN.tib, IN.ntib);
      n = IN.in;
      break;
    default:
      outf ("File %s line %ul:\n",
	    SRCF->name, (unsigned long)SRCF->n);
      type (IN.tib, IN.ntib);
      n = IN.in;
    }
  outf ("\n%*s", n, "^");
  longjmp (abort_dest, 2);
}

static char *
throw_code_explanation [] =
{
  /*  -1 */ NULL, /* ABORT */
  /*  -2 */ NULL, /* ABORT" */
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
  /* -56 */ NULL, /* QUIT */
  /* -57 */ "error in sending or receiving a character",
  /* -58 */ "[IF], [ELSE] or [THEN] error"
},
*pfe_throw_code_explanation [] =
{
  /* -2048 */ "no or not matching binary image",
  /* -2049 */ "binary image too big",
  /* -2050 */ "out of memory",
  /* -2051 */ "index out of range",
};

int
catch (CFA xt)
{
  Except *x = DEC (rp, Except);
  int code;

  x->magic = EXCEPTION_MAGIC;
  x->ip = ip;
  x->sp = sp;
  x->iframe = sys.saved_input;
  x->prev = sys.catch;
  sys.catch = x;
  code = setjmp (x->jmp);
  if (!code)
    run_forth (xt);
  sys.catch = x->prev;
  rp = (CFA **)&x [1];
  return code;
}

static void
preliminary_throw (int code, ...)
{
  fatal ("%d THROW while setting up", code);
}

static void
real_throw (int code, ...)
{
  Except *x = sys.catch;

  if (x && x->magic == EXCEPTION_MAGIC)
    {
      ip = x->ip;
      sp = x->sp;
      unnest_input (x->iframe);
      longjmp (x->jmp, code);
    }
  switch (code)
    {
    case -2:
      {
	va_list p;
	char *msg;
	int len;

	va_start (p, code);
	msg = va_arg (p, char *);
	len = va_arg (p, int);
	va_end (p);
	show_error ("%.*s", len, msg);
      }
    case -1:
      longjmp (abort_dest, 1);
    case -56:
      longjmp (quit_dest, 1);
    }
  if (-1 - DIM (throw_code_explanation) < code && code <= -1)
    show_error (throw_code_explanation [-1 - code]);
  if (-2048 < code && code <= -256)
    show_error ("[%d] %s", -256 - code, strerror (-256 - code));
  if (-2048 - DIM (pfe_throw_code_explanation) < code && code <= -2048)
    show_error (pfe_throw_code_explanation [-2048 - code]);
  show_error ("%d THROW unassigned", code);
}

void (*throw) (int, ...) = preliminary_throw;

void
abortq (char *fmt, ...)
{
  char buf [128];
  va_list p;

  va_start (p, fmt);
  throw (-1, buf, vsprintf (buf, fmt, p));
  va_end (p);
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

/*****************************************************************************/
/* save system state							     */
/*****************************************************************************/

struct saved_header		/* header of saved entire dictionary */
{
  uCell	magic;			/* makes sure it's a saved dictionary */
  uCell	fgprnt;			/* checksum of forth kernel */
  uCell	pfabot;			/* base of the dictionary */
  uCell	size;			/* of the saved dictionary */
};

#if 0
struct binary_header		/* header of saved module */
{
  uCell magic;
  uCell 
};
#endif

static void			/* sets up memory map sensitive */
mem_to_sys (void)		/* system variables */
{
  sys.s0 = memtop.stack;
  sys.f0 = memtop.fstack;
  sys.r0 = memtop.rstack;
  sys.in.tib = membot.tib;
  sys.local = (char (*) [32])membot.stack;
}

long
save_system (FILE *f)		/* save entire dictionary to file */
{
  struct saved_header sv;
  long len;

  if (f == NULL)
    throw (THROW_FILE_NEX);
  sv.magic = SAVE_MAGIC;
  sv.fgprnt = finger_print;
  sv.pfabot = (Cell)membot.pfa;
  sv.size = sys.dp - membot.pfa;
  len  = fwrite (&sv, 1, sizeof sv, f);
  len += fwrite (&sys, 1, sizeof sys, f);
  len += fwrite (membot.pfa, 1, sv.size, f);
  if (len != sizeof sv + sizeof sys + sv.size)
    throw (THROW_FILE_ERROR);
  return len;
}

long
load_system (FILE *f)		/* load compiled dictionary from file */
{
  struct saved_header sv;
  long len;

  if (f == NULL)
    throw (THROW_FILE_NEX);
  len = fread (&sv, 1, sizeof sv, f);
  if (len != sizeof sv ||
      sv.magic != SAVE_MAGIC ||
      sv.fgprnt != finger_print ||
      sv.pfabot != (Cell)membot.pfa)
    throw (THROW_NO_BINARY);
  if (sv.size > memsiz.pfa)
    throw (THROW_BIN_TOO_BIG);
  len += fread (&sys, 1, sizeof sys, f);
  if (fread (membot.pfa, 1, sv.size, f) != sv.size)
    {
      cold ();
      throw (THROW_FILE_ERROR);
    }
  len += sv.size;
  mem_to_sys ();
  return len;
}

long
save (char *fn)
{
  FILE *f;
  long len;

  f = fopen (fn, "wb");
  len = save_system (f);
  fclose (f);
  if (!option.quiet)
    outf ("\nSaved dictionary %ld bytes to `%s'.\n", len, fn);
  return len;
}

long
reload (char *fn)
{
  FILE *f;
  long len;

  f = fopen (fn, "rb");
  len = load_system (f);
  fclose (f);
  if (!option.quiet)
    outf ("\nReloaded dictionary %ld bytes from `%s'.\n", len, fn);
  return len;
}

void
cold (void)
{
  memset (&sys, 0, sizeof sys);
  mem_to_sys ();
  sys.base = 10;
  sys.dpl = -1;
  sys.fprec = 6;
  sys.lower_case = option.lower;
  sys.dp = membot.pfa;
  dictionary_preload ();
  sys.fence = sys.dp;
  sys.redefined_msg = TRUE;

  memset (memtop.files - 3, 0, sizeof (File) * 3);
  sys.stdIn = memtop.files - 3;
  sys.stdIn->f = stdin;
  strcpy (sys.stdIn->name, "<STDIN>");
  strcpy (sys.stdIn->mdstr, "r");
  sys.stdIn->mode = FMODE_RO;

  sys.stdOut = memtop.files - 2;
  sys.stdOut->f = stdout;
  strcpy (sys.stdOut->name, "<STDOUT>");
  strcpy (sys.stdOut->mdstr, "a");
  sys.stdOut->mode = FMODE_WO;

  sys.stdErr = memtop.files - 1;
  sys.stdErr->f = stderr;
  strcpy (sys.stdErr->name, "<STDERR>");
  strcpy (sys.stdErr->mdstr, "a");
  sys.stdErr->mode = FMODE_WO;

  if (option.verbose)
    dot_memory_();
  if (option.blkfile)
      BLKF = open_file (option.blkfile, strlen (option.blkfile),
			FMODE_BIN + file_access (option.blkfile));
  if (option.binfile)
    {
      if (!setjmp (abort_dest))
	reload (option.binfile);
      option.binfile = NULL;
    }
}
