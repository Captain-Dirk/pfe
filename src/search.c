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
 * This file is version 0.9.0b of 08-Nov-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * search.c ---		The Optional Search Order Word Set
 * (duz 09Jul93)
 */

#include "sysdep.h"

#include <string.h>
#include "forth.h"
#include "support.h"
#include "compiler.h"


code (definitions)
{
  sys.current = sys.context [0];
}

Code (get_current)
{
  *--sp = (Cell)sys.current;
}

Code (get_order)
{
  Wordl **p, **q;
  Cell n = 0;

  for (p = sys.context; p < &sys.context [ORDER_LEN]; p++)
    {
      if (!*p) continue;
      for (q = sys.context; *q != *p; q++);
      if (q == p)
	*--sp = (Cell)*p, n++;
    }
  *--sp = n;
}

Code (search_wordlist)
{
  char *nfa;

  nfa = search_wordlist ((char *)sp [2], sp [1], (Wordl *)sp [0]);
  if (nfa == NULL)
    {
      sp += 2;
      sp [0] = 0;
    }
  else
    {
      sp += 1;
      sp [0] = *nfa & IMMEDIATE ? 1 : -1;
      sp [1] = (Cell)name_from (nfa);
    }
}

Code (set_current)
{
  sys.current = (Wordl *)*sp++;
}

Code (set_order)
{
  Cell i, n = *sp++;

  if (n == -1)	/* minimum search order */
    n = 0;	/* equals cleared search order */
  if ((uCell)n > ORDER_LEN)
    throw (THROW_SEARCH_OVER);
  for (i = 0; i < n; i++)
    sys.context [i] = (Wordl *)*sp++;
  for ( ; i < ORDER_LEN; i++)
    sys.context [i] = NULL;
}

Code (wordlist)
{
  *--sp = (Cell)word_list ();
}

/* Search order extension words ============================================ */

code (also)
{
  int i;

  if (sys.context [ORDER_LEN - 1])
    throw (THROW_SEARCH_OVER);
  for (i = ORDER_LEN; --i > 0; )
    sys.context [i] = sys.context [i - 1];
}

void
only_runtime (void)
{
  ZERO (sys.context);
  sys.context [0] = sys.current = sys.only;
}

Code (order)
{
  int i, n;

  get_order_();
  n = *sp++;
  for (i = n; --i >= 0; )
    {
      Wordl *w = (Wordl *)sp [i];
      dot_name (to_name (BODY_FROM (w)));
    }
  cr_();
  dot_name (to_name (BODY_FROM (sys.only)));
  dot_name (to_name (BODY_FROM (sys.current)));
  sp += n;
}

Code (previous)
{
  int i;

  for (i = 0; i < ORDER_LEN - 1; i++)
    sys.context [i] = sys.context [i + 1];
  sys.context [i] = NULL;
  for (i = 0; i < ORDER_LEN; i++)
    if (sys.context [i])
      return;
  throw (THROW_SEARCH_UNDER);
}

LISTWORDS (search) =
{
  CO ("DEFINITIONS",	definitions),
  SC ("FORTH-WORDLIST",	sys.forth),
  CO ("GET-CURRENT",	get_current),
  CO ("GET-ORDER",	get_order),
  CO ("SEARCH-WORDLIST",search_wordlist),
  CO ("SET-CURRENT",	set_current),
  CO ("SET-ORDER",	set_order),
  CO ("WORDLIST",	wordlist),
  CO ("ALSO",		also),
  VO ("FORTH",		vocabulary_runtime),
  VO ("ONLY",		only_runtime),
  CO ("ORDER",		order),
  CO ("PREVIOUS",	previous)
};
COUNTWORDS (search, "Search-order + extensions");
