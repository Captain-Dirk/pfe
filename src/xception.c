/*-
 * exception.c ---	The Optional Exception Word Set.
 * (duz 22Jul93)
 *
 * $Id: xception.c,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $
 */

#include "forth.h"
#include "support.h"

#include <string.h>
#include <ctype.h>

#include "missing.h"

Code (catch)
{
  Cell catch_code = cAtch ((Xt) *sp++);
  *--sp = catch_code;
}

Code (throw)
{
  Cell n = *sp++;

  switch (n)
    {
    case 0:
      return;
    case 2:
      tHrow (2, (char *) sp[1], sp[0]);
    default:
      tHrow (n);
    }
}

/* *INDENT-OFF* */
LISTWORDS (exception) =
{
  CO ("CATCH", catch),
  CO ("THROW", throw),
};
COUNTWORDS (exception, "Exception + extensions");
