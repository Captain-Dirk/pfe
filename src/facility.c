/*-
 * facility.c ---	The Optional Facility Word Set.
 * (duz 13Jul93)
 *
 * $Id: facility.c,v 1.1.1.1 1997/01/19 20:28:45 duz Exp $
 */

#include "forth.h"
#include "support.h"
#include "term.h"

#include <time.h>

#include "missing.h"

Code (at_x_y)
{
  c_gotoxy (sp[1], sp[0]);
  sp += 2;
}

code (key_question)
{
  *--sp = FLAG (c_keypressed ());
}

Code (page)
{
  c_clrscr ();
}

/* Facility Extension Words */

Code (ekey)
{
  *--sp = (Cell) getekey ();
}

Code (ekey_to_char)
{
  --sp;
  sp[0] = FLAG ((uCell) sp[1] < 0x100);
}

Code (ekey_question)
{
  *--sp = FLAG (ekeypressed ());
}

Code (emit_question)
{
  *--sp = TRUE;
}

Code (ms)
{
  millisec (*sp++);
}

Code (time_and_date)
{
  time_t t;
  struct tm *tm;

  time (&t);
  tm = localtime (&t);
  sp -= 6;
  sp[5] = tm->tm_sec;
  sp[4] = tm->tm_min;
  sp[3] = tm->tm_hour;
  sp[2] = tm->tm_mday;
  sp[1] = tm->tm_mon + 1;
  sp[0] = tm->tm_year + 1900;
}

/* *INDENT-OFF* */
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
