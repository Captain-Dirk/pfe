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
 * This file is version 0.9.3a of 11-Mar-94
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * dictionary.c ---	Implements dictionary and words lists.
 * (duz 06Feb94)
 */

#include "sysdep.h"

#include <string.h>
#include <ctype.h>

#include "forth.h"
#include "support.h"
#include "compiler.h"
#include "term.h"
#include "lined.h"


/*
 * A vocabulary is organized as a mixture between hash-table and linked list.
 * (This is a practice you can observe in several systems.)
 * It works like this: Given a name, first a hash-code is generated. This
 * hash-code selects one of several linked lists called threads.
 * The hooks to these threads are stored in a table.
 * The body of a WORDLIST is essentially such an array of pointers to threads,
 * where in FIG-Forth it was just a pointer to the one and only linked list
 * a VOCABULARY consists of in these systems.
 */

int
wl_hash (char *s, int l)
/* s string, l length of string, returns hash-code for that name */
{
  int n = *s++ - '@';

  while (--l > 0)
    n = n * 37 + *s++ - '@';	/* a maybe-stupid hash function :-) */
  return n & (THREADS - 1);	/* i.e. modulo threads */
}

/*
 * If we want to traverse a WORDLIST in it's entirety, we must follow all
 * threads simultaneously. The following definition eases this by locating
 * the thread with the hook pointing to the highest memory location, assuming
 * that this thread contains the latest definition entered in the given
 * WORDLIST. For usage refer to the definition of WORDS.
 */

char **
thread_with_latest (Wordl *w)
/* find the thread with the latest word in the given word list */
{
  int n = THREADS;
  char **p, **s = w->thread;

  for (p = s++; --n; s++)
    if (*s > *p)
      p = s;
  return p;
}

/* word list and forget */

Wordl *
word_list (void)
/* create a word list in the dictionary */
{
  Wordl *w = (Wordl *)DP;	/* allocate word list in HERE */
  INC (DP, Wordl);
  ZERO (w->thread);		/* initialize all threads to empty */
  w->prev = VOC_LINK;		/* chain word list in VOC-LINK */
  VOC_LINK = w;
  return w;
}

void
forget (char *above)
/* remove words from dictionary, free dictionary space */
{
  Wordl *wl;

  if ((Byte *)above < FENCE)
    throw (THROW_INVALID_FORGET);
  /* unchain words in all threads of all word lists: */
  for (wl = VOC_LINK; wl; wl = wl->prev)
    {
      char **p = wl->thread;
      int i;
      for (i = THREADS; --i >= 0; p++)
	/* unchain words in thread: */
	while (*p >= (char *)above)
	  *p = *name_to_link (*p);
    }
  /* unchain word lists: */
  while (VOC_LINK >= (Wordl *)above)
    VOC_LINK = VOC_LINK->prev;
  /* free dictionary space: */
  DP = (Byte *)above;
  if (CURRENT >= (Wordl *)above)
    throw (THROW_CURRENT_DELETED);
}

char *				/* return the NFA of the latest */
latest (void)			/* definition in the CURRENT WORDLIST */
{
  return *thread_with_latest (CURRENT);
}

/* search a header */

static char *
search_thread (char *nm, int l, char *t)
{
  char name [32];

  if (l > 31)
    return NULL;
  memcpy (name, nm, l);
  if (LOWER_CASE)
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

  for (p = CONTEXT; !w && p <= &ONLY; p++)
    {
      if (*p == NULL) continue;
      for (q = CONTEXT; *q != *p; q++);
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

char *
alloc_string (char *s, int len)
/* writes counted string into dictionary, returns address */
{
  char *p = (char *)DP;

  if (len >= (1 << CHAR_BIT))
    throw (THROW_ARG_TYPE);
  *DP++ = len;			/* store count byte */
  while (--len >= 0)		/* store string */
    *DP++ = (Byte)*s++;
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
  if (REDEFINED_MSG && find (name, count))
    outf ("\"%.*s\" is redefined\n", count, name);
  *nfa = LAST = alloc_string (name, count);
  if (LOWER_CASE)
    to_upper (*nfa + 1, *(Byte *)*nfa);
  **nfa |= 0x80;
  h = (Head *)DP;
  INC (DP, Head);
  hc = wl_hash (name, count);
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
  make_head (p + 1, *(Byte *)p, &p, CURRENT)->cfa = cfa;
  *p |= flags;
}

/* navigation in the header */

char **
name_to_link (char *p)
{
  return (char **)aligned ((Cell)p + 1 + (*p & 0x1F));
}

char *
link_to_name (char **l)
/*
 * scan backward for count byte preceeding name of definition
 * returns pointer to count byte of name field or NULL
 */
{
  char *p = (char *)l;
  int n;

  /* Skip possible alignment padding: */
  for (n = 0; *--p == '\0'; n++)
    if (n > sizeof (Cell) - 1)
      return NULL;
  /* Scan for count byte. Note: this is not absolutely reliable! */
  for (n = 0; n < 32; n++, p--)
    {
      if (*p & 0x80 && (*p & 0x1F) == n)
	return p;
      if (!printable (*p))
	return NULL;
    }
  return NULL;
}

Semant *			/* I don't like this either. :-) */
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
  return name_from (LAST);
}

void
dot_name (char *nfa)
{
  int len;

  if (!nfa || !(*nfa & 0x80))
    {
      outs ("<\?\?\?> ");	/* avoid trigraph interpretation */
      return;
    }
  len = *nfa++ & 0x1F;
  type (nfa, len);
  space_();
}

/* completion of word against dictionary */

static char *
search_incomplete (char *name, int len, Wordl *w)
/*
 * traverses the entire given wordlist to find a matching word
 * caution: clobbers *w. This is needed to be able to continue the search.
 */
{
  char **t, *s;

  for (t = thread_with_latest (w); *t;
       t = thread_with_latest (w))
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

  for (p = CONTEXT; p <= &ONLY; p++)
    {
      if (!*p) continue;
      for (q = CONTEXT; *q != *p; q++);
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


/*****************************************************************************/
/* initial dictionary setup						     */
/*****************************************************************************/

static uCell finger_print;	/* identifies the system */

static int
load_words (struct words *wl, Wordl *wid)
/*
 * Load a list of words from a C-language module into the dictionary.
 */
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
	case SD_def:
	  h->cfa = dictvar_runtime;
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
preload_dictionary (void)
{
  extern struct words
    core_words,		block_words,
    double_words,	exception_words,
    facility_words,	file_words,
    floating_words,	locals_words,
    memory_words,	toolkit_words,
    search_words,	string_words,
    forth_83_words,	lpf83_words,
    misc_words,		debug_words,
    system_words,	your_words;
  static struct words *set [] =
    {
      &core_words,	&block_words,
      &double_words,	&exception_words,
      &facility_words,	&file_words,
      &floating_words,	&locals_words,
      &memory_words,	&toolkit_words,
      /*&search_words,*/&string_words,
      &forth_83_words,	&lpf83_words,
      &misc_words,	&debug_words,
      &system_words,	&your_words
      };
  Wordl only;			/* scratch ONLY word list */
  char *nfa;			/* to find the real ONLY and FORTH */
  int i, sum;

  DP = (Byte *)&sys.dict [1];
  /* Load the ONLY word list to the empty dictionary using the scratch ONLY: */
  memset (&only, 0, sizeof only);
  sum = load_words (&search_words, &only);

  /* Copy scratch ONLY to real ONLY: */
  nfa = search_wordlist ("ONLY", 4, &only);
  ONLY = (Wordl *)TO_BODY (name_from (nfa));
  COPY (ONLY->thread, only.thread);

  /* Locate the FORTH word list in the dictionary: */
  nfa = search_wordlist ("FORTH", 5, &only);
  FORTH = (Wordl *)TO_BODY (name_from (nfa));

  /* All other word sets are loaded to the FORTH word list: */
  for (i = DIM (set); --i >= 0; )
    sum += load_words (set [i], FORTH);
  FENCE = DP;

#if DEBUG
  /* Maybe output some statistics: */
  if (option.debug)
    {
      int stat [THREADS];

      outf ("preloaded %3d words total.\n", sum);
      printf ("Words per thread:\nFORTH: ");
      word_list_statistics (FORTH, stat);
      for (i = 0; i < THREADS; i++)
	printf ("%3d ", stat [i]);
      printf ("\nONLY:  ");
      word_list_statistics (ONLY, stat);
      for (i = 0; i < THREADS; i++)
	printf ("%3d ", stat [i]);
      printf ("\n\n");
    }
#endif
}

/*****************************************************************************/
/* Save and reload dictionary.						     */
/*****************************************************************************/

static int
encode_dist (int i1, int i2, Byte *p)
/*
 * i2 is an index larger than i1.
 * Encodes distance between i1 and i2 as follows:
 *   6-bit distance:  00bbbbbb
 *  14-bit distance:  01bbbbbb bbbbbbbb
 *  22-bit distance:  10bbbbbb bbbbbbbb bbbbbbbb
 *  30-bit distance:  11bbbbbb bbbbbbbb bbbbbbbb bbbbbbbb
 * Stores the encoding in *p, returns number of bytes stored.
 */
{
  uCell dist = i2 - i1;

  if ((dist & 0xFFFFFFC0) == 0)
    {
      *p++ = dist;
      return 1;
    }
  if ((dist & 0xFFFFC000) == 0)
    {
      *p++ = dist >> 8 | 0x40;
      *p++ = dist;
      return 2;
    }
  if ((dist & 0xFFC00000) == 0)
    {
      *p++ = dist >> 16 | 0x80;
      *p++ = dist >> 8;
      *p++ = dist;
      return 3;
    }
  *p++ = dist >> 24 | 0xC0;
  *p++ = dist >> 16;
  *p++ = dist >> 8;
  *p++ = dist;
  return 4;
}

static int
next_position (Byte *p, int *dist)
/*
 * Reads a distance from p, encoding like described above.
 * Returns number of bytes read, adds distance to *dist.
 */
{
  Byte *q = p, c = *q++;
  uCell d = c & 0x3F;

  switch (c & 0xC0)
    {
    case 0xC0: d <<= 8; d |= *q++;
    case 0x80: d <<= 8; d |= *q++;
    case 0x40: d <<= 8; d |= *q++;
    }
  *dist += d;
  return q - p;
}

static int
compare_dictionary (uCell *src, uCell *dst, uCell cells,
		    Byte *p, uCell *length)
/*
 * Extract relocation information and prepare for later relocation.
 * Compares two chunks of dictionary space, that were built identically
 * on different memory locations.
 * Returns success and stores indices of cells to relocate in a
 * list starting at p, stores length of list in length.
 */
{
  Byte *q = p;
  uCell i0 = 0, i, size, dist, diff;
  int ok = 1;

  size = cells * sizeof (Cell);
  dist = (uCell)dst - (uCell)src;
  for (i = 0; i < cells; i++)
    {
      diff = dst [i] - src [i];
      if (diff == 0)
	/*
	 * Cells are same, nothing to relocate:
	 */
	continue;
      if (diff == dist)
	/*
	 * Cells differ by the distance dst-src, that means cell is
	 * an address pointing inside the chunk, must be relocated:
	 */
	{
	  dst [i] -= (uCell)dst;
	  q += encode_dist (i0, i, q);
	  i0 = i;
	  continue;
	}
      /*
       * Cells differ by some other amount. Hugh!?
       */
      ok = 0;
    }
  *length = q - p;
  return ok;
}

static void
relocate (uCell *dst, Byte *p, int length)
/*
 * Given a piece of code starting at dst and relocation info
 * starting at p with the given length: this relocates the code
 * by adding dst to all locations in the table.
 */
{
  Byte *q = p + length;
  int i;

  i = 0;
  while (p < q)
    {
      p += next_position (p, &i);
      dst [i] += (uCell)dst;
    }
}

struct saved_header		/* header of saved entire dictionary */
{
  uCell	magic;			/* makes sure it's a saved dictionary */
  uCell	pfe_ver;		/* version of pfe system that saved it */
  uCell size;			/* size of dictionary body in bytes */
  uCell reloc_size;		/* size of relocation info in bytes */
};

long
save_dictionary (Dict *d1, Dict *d2, char *fn)
/*
 * Save entire dictionary to file, return file size.
 * Clobbers the dictionary d2. So don't use it afterwards.
 */
{
  FILE *f;
  struct saved_header svhd;
  long len;

  svhd.magic = SAVE_MAGIC;
  svhd.pfe_ver = pfe_version_code ();
  svhd.size = d1->dp - (Byte *)d1;
  if (!compare_dictionary ((uCell *)d1, (uCell *)d2,
			   svhd.size / sizeof (Cell),
			   (Byte *)d2 + svhd.size,
			   &svhd.reloc_size))
    return 0;

  f = fopen (fn, "wb");
  if (f == NULL)
    throw (THROW_FILE_NEX);
  len  = fwrite (&svhd, 1, sizeof svhd, f);
  len += fwrite (d2, 1, svhd.size + svhd.reloc_size, f);
  fclose (f);
  if (len != sizeof svhd + svhd.size + svhd.reloc_size)
    throw (THROW_FILE_ERROR);

  return len;
}

static void			/* words with different compile/runtime */
fixnames (void)			/* semantics: fill in pointer back from */
{				/* semantics structure to name field */
  Wordl *wl;
  int i;
  char *nfa;
  Head *hd;
  Semant *s;

  for (wl = VOC_LINK; wl; wl = wl->prev)
    for (i = 0; i < THREADS; i++)
      for (nfa = wl->thread [i]; nfa; nfa = hd->link)
	/* now nfa runs for all words in the dictionary */
	{
	  hd = (Head *)name_to_link (nfa);
	  s = (Semant *)hd->aux;
	  if (*nfa & IMMEDIATE && s && s->magic == SEMANT_MAGIC)
	    ((Semant *)hd->aux)->name = nfa;
	}
}

int
reload_dictionary (char *fn, Dict *dict)
{
  FILE *f = fopen (fn, "rb");
  struct saved_header svhd;
  long len;

  if (f == NULL)
    throw (THROW_FILE_NEX);
  len  = fread (&svhd, 1, sizeof svhd, f);
  if (svhd.magic != SAVE_MAGIC ||
      svhd.pfe_ver != pfe_version_code ())
    return 0;
  len += fread (dict, 1, svhd.size + svhd.reloc_size, f);
  fclose (f);
  if (len != sizeof svhd + svhd.size + svhd.reloc_size)
    return 0;
  relocate ((uCell *)dict, (Byte *)dict + svhd.size, svhd.reloc_size);
  fixnames ();
  return 1;
}
