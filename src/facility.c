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
 * This file is version 0.9.0a of 08-Nov-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * facility.c ---	The Optional Facility Word Set
 * (duz 13Jul93)
 */

#include "sysdep.h"

#include <time.h>
#ifdef EMX
#include <stdlib.h>		/* sleep2() */
#else
#include <unistd.h>		/* sleep() bzw. usleep() */
#endif
#include "term.h"
#include "support.h"

Code (at_x_y)
{
  gotoxy (sp [1], sp [0]);
  sp += 2;
}

code (key_question)
{
  *--sp = FLAG (keypressed ());
}

Code (page)
{
  clrscr ();
}

/* Facility Extension Words */

Code (ekey)
{
  *--sp = (Cell)getekey ();
}

Code (ekey_to_char)
{
  --sp;
  sp [0] = FLAG ((uCell)sp [1] < 0x100);
}

Code (ekey_question)
{
  key_question_();
}

Code (emit_question)
{
  *--sp = TRUE;
}

Code (ms)
{
#ifdef LACKS_USLEEP			/* ib -tho */
  sleep ((*sp++ + 999) / 1000);
#elif defined (IRIX)
     /********************************************************************
     * SGI's have sginap(), which will pause for a given amount of
     * clock ticks (there are a number of them per second).  So, we
     * have to convert milliseconds to seconds, then divide by CLK_TCK.
     * That'll have to do for now 8-)
     * 
     * This code brought to you by spc@pineal.math.fau.edu
     *********************************************************************/

  sginap((*sp++ * 1000) / CLK_TCK);
#elif defined (EMX)
  sleep2 (*sp++);
#else
  usleep (*sp++ * 1000);
#endif
}

Code (time_and_date)
{
  time_t t;
  struct tm *tm;
  time (&t);
  tm = localtime (&t);
  sp -= 6;
  sp [5] = tm->tm_sec;
  sp [4] = tm->tm_min;
  sp [3] = tm->tm_hour;
  sp [2] = tm->tm_mday;
  sp [1] = tm->tm_mon + 1;
  sp [0] = tm->tm_year + 1900;
}

LISTWORDS (facility) =
{
  CO ("AT-XY",		at_x_y),
  CO ("KEY?",		key_question),
  CO ("PAGE",		page),
  CO ("EKEY",		ekey),
  CO ("EKEY>CHAR",	ekey_to_char),
  CO ("EKEY?",		ekey_question),
  CO ("EMIT?",		emit_question),
  CO ("MS",		ms),
  CO ("TIME&DATE",	time_and_date)
};
COUNTWORDS (facility, "Facility + extensions");
