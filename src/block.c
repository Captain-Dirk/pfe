/*-
 * block.c ---		The Optional Block Word Set.
 * (duz 19Jul93)
 *
 * $Id: block.c,v 1.1.1.1 1997/01/19 20:28:44 duz Exp $
 */

#include "forth.h"
#include "support.h"

#include <string.h>
#include <limits.h>

#include "missing.h"

Code (block)
{
  *sp = (Cell) block (BLOCK_FILE, *sp);
}

Code (buffer)
{
  int n;

  *sp = (Cell) buffer (BLOCK_FILE, *sp, &n);
}

Code (empty_buffers)
{
  empty_buffers (BLOCK_FILE);
}

Code (flush)
{
  save_buffers_ ();
  empty_buffers_ ();
}

Code (list)
{
  list (BLOCK_FILE, SCR = *sp++);
}

Code (load)
{
  load (BLOCK_FILE, *sp++);
}

code (save_buffers)
{
  save_buffers (BLOCK_FILE);
}

Code (thru)
{
  int hi = *sp++;
  int lo = *sp++;

  thru (BLOCK_FILE, lo, hi);
}

code (update)
{
  update (BLOCK_FILE);
}

/* *INDENT-OFF* */
LISTWORDS (block) =
{
  SV ("BLK", BLK),
  CO ("BLOCK", block),
  CO ("BUFFER", buffer),
  CO ("EMPTY-BUFFERS", empty_buffers),
  CO ("FLUSH", flush),
  CO ("LIST", list),
  CO ("LOAD", load),
  CO ("SAVE-BUFFERS", save_buffers),
  SV ("SCR", SCR),
  CO ("THRU", thru),
  CO ("UPDATE", update)
};
COUNTWORDS (block, "Block + extensions");
