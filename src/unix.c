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
 * unix.c ---	Words making sense in UNIX-like systems only.
 *		This file exports a word set system_words. So should do
 *		any alternative files you might create for your OS.
 * (duz 24Feb94)
 */

#include "sysdep.h"

#include <unistd.h>
#include <time.h>
#include <sys/time.h>		/* i -tho */

#include "forth.h"
#include "support.h"


#if defined (LINUX) && !defined (_CPLUSPLUS_)

/*****************************************************************************/
/* Linux shared library calls -- KAH 930824				     */
/*****************************************************************************/

Code (uselibrary)
{
  *sp = uselib((char *)*sp);
}

static void
call_c (pcode *sub)
{
  int i, high, low, result_type;
  udCell *tmp;
  control_word x = *(control_word *)sp++;

  i = x.nargs;
  result_type = x.restype;
  tmp = (udCell *)fp;
  while (i--)
    {
      switch (x.argtype)
	{
	case DYN_LONGINT:
	  cpush (*sp++);
	case DYN_INTEGER:
	  cpush (*sp++);
	  break;
	case DYN_LONGFLOAT:
	  cpush (tmp->hi);
	case DYN_FLOAT:
	  cpush (tmp++->lo);
	}
      *(uCell *)&x >>= 2;
    }
  exec (sub, high, low);
  switch (result_type)
    {
    case DYN_INTEGER:
      *--sp = low;
      break;
    case DYN_LONGINT:
      *--sp = low;
      *--sp = high;
      break;
    case DYN_FLOAT:
      lowfresult (*--tmp);
      break;
    case DYN_LONGFLOAT:
      lowfresult (*--tmp);
      highfresult (*--tmp);
    }
}

Code (call_c)
{
  call_c ((pcode *)*sp++);
}

#endif

#ifndef EMX
/* defining `#!' to support pfe scripts executed by the kernel: */
#define ignore_line_ (pcode)refill

Code (termcap)			/* display what we got from termcap */
{
  extern void show_control_strings (int (*outf) (char *fmt, ...));
  extern void show_rawkey_strings (int (*outf) (char *fmt, ...));
  show_control_strings (outf);
  show_rawkey_strings (outf);
}
#endif

Code (clock)			/* CLOCK ( --- ticks )	return clock() */
{
  *--sp = clock ();
}

Code (u_sec)			/* U-SEC ( --- us )	ib -tho */
{
  struct timeval tv;
  struct timezone tz;

  gettimeofday (&tv, &tz);
  *--sp = (uCell)(tv.tv_sec * 1000000UL + tv.tv_usec);
}


LISTWORDS (system) =
{
#if defined (LINUX) && !defined (_CPLUSPLUS_)
  /* shared libraries */
  CO ("CALL-C",		call_c),
  CO ("USELIBRARY",	uselibrary),
#endif
#ifndef EMX
  CO ("#!",		ignore_line),
  CO ("TERMCAP",	termcap),
#endif
  CO ("CLOCK",		clock),
  OC ("CLK_TCK",	CLOCKS_PER_SEC),
  CO ("U-SEC",		u_sec),	/* i -tho */
};
COUNTWORDS (system, "Unix words");
