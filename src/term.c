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
 * This file is version 0.9.2 of 25-Feb-94
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * term.c ---	terminal i/o, system independent parts
 * (duz 24Feb94)
 */

#include <stdlib.h>
#include <ctype.h>

#include "forth.h"
#include "term.h"

/* global variables exported by the terminal stuff: */

int rows, cols;			/* size of text screen */
int xmax, ymax;			/* size of graphics window in pixels */

/* map function and cursor keys to wordstar key sequences or to EKEY codes: */

static char			/* replacement strings for the key codes, */
*raw2ws [NO_OF_KEYS] =		/* wordstar-like version for block editor: */
{
  "\013L",			/* F1 -> ^KL i.e. interpret this line */
  "\013D",			/* F2 -> ^KD i.e. stamp screen */
  "\013U",			/* F3 -> ^KU i.e. use other block file */
  NULL,
  "\013X",			/* F5 -> ^KX i.e. push line */
  "\013E",			/* F6 -> ^KE i.e. pop line */
  "\013Y",			/* F7 -> ^KY i.e. push and delete line */
  "\013W",			/* F8 -> ^KW i.e. pop and insert line */
  "\013B",			/* F9 -> ^KB i.e. load this block */
  "",				/* F10 -> ^U i.e. quit editor */

  "\023", "\004", "\005", "\030",
  "\021S","\021D","\003", "\022",
  "\008", "\007", "\026", "\026",
  "\016", "\021Y","\031", "\021Z"
},
*raw2ekey [NO_OF_KEYS] =		/* version for EKEY */
{
  "\000", "\001", "\002", "\003", "\004",
  "\005", "\006", "\007", "\010", "\011",

  "\020", "\021", "\022", "\023",
  "\024", "\025", "\026", "\027",
  "\030", "\031", "\032", "\033",
  "\034", "\035", "\036", "\037"
};

static Byte
	keybuf [8],
	*keyptr = NULL;

static int
get_remap_key (Byte *replace [])
{
  int i, n, m;

  if (keyptr)
    if (*keyptr == '\0')
      keyptr = NULL;
    else
      return *keyptr++;
  n = 0;
  for (;;)
    {
      keybuf [n++] = getch ();
      m = -1;
      for (i = m; ++i < NO_OF_KEYS; )
	{
	  if (!rawkey_string [i] || !replace [i])
	    continue;
	  if (memcmp (keybuf, rawkey_string [i], n) == 0)
	    if (rawkey_string [i][n] == '\0')
	      {
		keyptr = replace [i];
		return *keyptr++ | 0x100;
	      }
	    else
	      m = i;
	}
      if (m < 0)
	{
	  keybuf [n] = '\0';
	  keyptr = keybuf;
	  return *keyptr++;
	}
    }
}

int
getekey (void)
{
  return get_remap_key ((Byte **)raw2ekey);
}

int
getwskey (void)
{
  return get_remap_key ((Byte **)raw2ws) & ~0x100;
}

int
printable (int c)
{
  return isprint (c)
#ifdef ISO_CHARSET
    || c == 'Ä' || c == 'Ö' || c == 'Ü'
    || c == 'ä' || c == 'ö' || c == 'ü' || c == 'ß'
    || c == 'á' || c == 'é' || c == 'í' || c == 'ó' || c == 'ú'
    || c == 'à' || c == 'è' || c == 'ì' || c == 'ò' || c == 'ù'
    || c == 'â' || c == 'ê' || c == 'î' || c == 'ô' || c == 'û'
    || c == 'É'
#endif
      ;
}

void				/* write character to screen */
cputc_printable (char c)	/* ensure visible result */
{
  if (printable (c))
    cputc (c);
  else
    {
      standout_on ();
      cputc ((Byte)c < ' ' ? c + '@' : '?');
      standout_off ();
    }
}

int
change_case (int key)
{
  if (key >= 0x100)
    return key;
  if (islower (key))
    return toupper (key);
  if (isupper (key))
    return tolower (key);
  return key;
}

int
getckey (void)
{
  char c = getwskey ();
  return c < ' ' ? c + '@'
		 : toupper (c);
}
