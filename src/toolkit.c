/*-
 * toolkit.c ---	The Optional Programming-Tools Word Set.
 * (duz 09Jul93)
 *
 * $Id: toolkit.c,v 1.1.1.1 1997/01/19 20:28:45 duz Exp $
 */

#include "forth.h"
#include "support.h"
#include "compiler.h"
#include "term.h"

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "missing.h"


#define DECWIDTH (sizeof (Cell) * 5 / 2 + 1)
#define HEXWIDTH (sizeof (Cell) * 2)


static void
printCell (Cell n)
{
  outf ("%*ld [%0*lX] ",
	DECWIDTH, (long)n,
	HEXWIDTH, (unsigned long)n);
}

Code (dot_s)
{
  int i, dd, fd;

  dd = memtop.stack - sp;
  fd = memtop.fstack - fp;
  if (dd == 0)
    if (fd == 0)
      {
	/* both stacks empty */
	outf ("<stacks empty> ");
      }
    else
      {
	/* only floating point stack not empty */
	outf ("\n<stack empty>%*.7G ",
	      (DECWIDTH + HEXWIDTH + 4 - 13) + 15, fp [0]);
	for (i = 1; i < fd; i++)
	  outf ("\n%*.7G ",
		(DECWIDTH + HEXWIDTH + 4) + 15, fp [i]);
      }
  else
    if (fd == 0)
      {
	/* only data stack not empty */
	for (i = 0; i < dd; i++)
	  {
	    cr_();
	    printCell (sp [i]);
	  }
      }
    else
      {
	int bd = dd < fd ? dd : fd;
	for (i = 0; i < bd; i++)
	  {
	    cr_();
	    printCell (sp [i]);
	    outf ("%15.7G ", fp [i]);
	  }
	for (; i < dd; i++)
	  {
	    cr_();
	    printCell (sp [i]);
	  }
	for (; i < fd; i++)
	  outf ("\n%*.7G ",
		(DECWIDTH + HEXWIDTH + 4) + 15, fp [i]);
      }
}

Code (question)
{
  fetch_();
  dot_();
}

Code (dump)
{
  uCell i, j, n = (uCell)*sp++;
  Byte *p;

  POP (Byte *, sp, p);
  cr_();
  start_question_cr_();
  outf ("%*s ", HEXWIDTH, "");
  for (j = 0; j < 16; j++)
    outf ("%02X ", (unsigned)((uCell)(p + j) & 0x0F));
  for (j = 0; j < 16; j++)
    outf ("%X", (unsigned)((uCell)(p + j) & 0x0F));
  for (i = 0; i < n; i += 16, p += 16)
    {
      if (question_cr ())
	break;
      outf ("%0*lX ", HEXWIDTH, (unsigned long)(uCell)p);
      for (j = 0; j < 16; j++)
	outf ("%02X ", p [j]);
      for (j = 0; j < 16; j++)
	outf ("%c", printable (p [j]) ? p [j] : '.');
    }
  space_();
}

Code (see)
{
  const char *nfa = find_word ();
  Xt xt = name_from (nfa);
  decompile (nfa, xt);
}

Code (words)
{
  Wordl *wl = CONTEXT [0] ? CONTEXT [0] : ONLY;
  wild_words (wl, "*", NULL);
}

/* Programming-Tools Extension words */

code (ahead)
{
  forward_mark_();
  *--sp = ORIG_MAGIC;
}

code (bye)
{
  save_buffers_();
  close_all_files_();
  if (option.quiet)
    outc ('\n');
  else
    outs ("\nGoodbye!\n");
  eXit (exitcode);
}

Code (cs_pick)
{
  Cell n = (*sp-- + 1) << 1;
  sp [0] = sp [n];
  sp [1] = sp [n + 1];
}

Code (cs_roll)
{
  Cell n = *sp++;
  dCell h = ((dCell *)sp) [n];
  for (; n > 0; n--)
    ((dCell *)sp) [n] = ((dCell *)sp) [n - 1];
  ((dCell *)sp) [0] = h;
}

Code (forget)
{
  unsmudge_();
  forget (find_word ());
}

Code (bracket_else)
{
  char *p;
  int len, level = 1;

  do
    {
      for (;;)
	{
	  p = word (' ');
	  if ((len = *(Byte *)p++) == 0)
	    break;
	  if (LOWER_CASE)
	    upper (p, len);
	  if (len == 4 && strncmp (p, "[IF]", 4) == 0)
	    ++level;
	  else	if (len == 6 && strncmp (p, "[ELSE]", 6) == 0)
	    if (--level == 0) return; else ++level;
	  else	if (len == 6 && strncmp (p, "[THEN]", 6) == 0)
	    if (--level == 0) return;
	}
    }
  while (refill ());
  tHrow (THROW_UNEXPECTED_EOF);
}

Code (bracket_if)
{
  if (*sp++ == 0)
    bracket_else_();
}

LISTWORDS (toolkit) =
{
  CO (".S",		dot_s),
  CO ("?",		question),
  CO ("DUMP",		dump),
  CO ("SEE",		see),
  CO ("WORDS",		words),
  CI ("AHEAD",		ahead),
  CO ("BYE",		bye),
  CO ("CS-PICK",	cs_pick),
  CO ("CS-ROLL",	cs_roll),
  CO ("FORGET",		forget),
  CI ("[ELSE]",		bracket_else),
  CI ("[IF]",		bracket_if),
  CI ("[THEN]",		noop),
};
COUNTWORDS (toolkit, "Programming-Tools + parts of extensions");
