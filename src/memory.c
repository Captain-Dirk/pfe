/*-
 * memory.c ---		The Optional Memory Allocation Word Set.
 * (duz 08Jul93)
 *
 * $Id: memory.c,v 1.1.1.1 1997/01/19 20:28:45 duz Exp $
 */

#include "forth.h"

#include <stdlib.h>
#include <errno.h>

#include "missing.h"

Code (allocate)
{
  if ((*sp = (Cell) malloc ((size_t) * sp)) != 0)
    *--sp = 0;
  else
    *--sp = errno;
}

Code (free)
{
  errno = 0;
  free (* (void **) sp);
  *sp = errno;
}

Code (resize)
{
  void *p = realloc ((void *) sp[1], (size_t) sp[0]);

  if (p == NULL)
    sp[0] = errno;
  else
    sp[1] = (Cell) p, sp[0] = 0;
}

/* *INDENT-OFF* */
LISTWORDS (memory) =
{
  CO ("ALLOCATE",	allocate),
  CO ("FREE",		free),
  CO ("RESIZE",		resize)
};
COUNTWORDS (memory, "Memory allocation");
