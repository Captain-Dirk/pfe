/*-
 * file.c ---		The Optional File-Access Word Set and
 *			File-Access Extension Words.
 * (duz 12Jul93)
 *
 * $Id: file.c,v 1.1.1.1 1997/01/19 20:28:45 duz Exp $
 */

#include "forth.h"
#include "support.h"

#include <stdio.h>
#include <errno.h>

#include "missing.h"

Code (bin)
{
  *sp += FMODE_BIN;
}

Code (close_file)
{
  File *fid = (File *) sp[0];

  sp[0] = close_file (fid) ? errno : 0;
}

Code (create_file)
{
  char *fn = (char *) sp[2];	/* c-addr, name */
  uCell u = sp[1];		/* length of name */
  Cell fam = sp[0];		/* file access mode */
  File *fid = create_file (fn, u, fam);

  sp += 1;
  sp[1] = (Cell) fid;
  sp[0] = fid ? 0 : errno;
}

Code (delete_file)
{
  char *fn = (char *) sp[1];	/* c-addr, name */
  uCell u = sp[0];		/* length of name */
  char fnz[PATH_LENGTH];	/* to store name in ascii-z format */

  sp += 1;
  store_filename (fn, u, fnz, sizeof fnz);
  sp[0] = remove (fnz) ? errno : 0;
}

Code (file_position)
{
  File *fid = (File *) sp[0];	/* file-id */
  long pos = ftell (fid->f);
  udCell ud;

  sp -= 2;
  if (pos != -1)
    {
      UL2UDC (pos, ud);
      sp[0] = 0;		/* ior */
    }
  else
    {
      ud.lo = ud.hi = UCELL_MAX;
      sp[0] = errno;		/* ior */
    }
  * (udCell *) &sp[1] = ud;	/* ud */
}

Code (file_size)
{
  File *fid = (File *) sp[0];	/* fileid */
  long size = fsize (fid->f);
  udCell ud;

  sp -= 2;
  if (size != -1)
    {
      UL2UDC (size, ud);
      sp[0] = 0;		/* ior */
    }
  else
    {
      ud.lo = ud.hi = UCELL_MAX;
      sp[0] = errno;		/* ior */
    }
  * (udCell *) &sp[1] = ud;	/* ud */
}

Code (include_file)
{
  include_file ((File *) *sp++);
}

Code (included)
{
  char *fn = (char *) sp[1];	/* c-addr, name */
  uCell u = sp[0];		/* length of name */

  sp += 2;
  included (fn, u);
}

Code (open_file)
{
  char *fn = (char *) sp[2];	/* c-addr, name */
  uCell u = sp[1];		/* length of name */
  Cell fam = sp[0];		/* file access mode */
  File *fid = open_file (fn, u, fam);

  sp += 1;
  sp[1] = (Cell) fid;
  sp[0] = fid ? 0 : errno;
}

Code (read_file)
{
  char *c_addr = (char *) sp[2];
  uCell u = sp[1];
  File *fid = (File *) sp[0];
  Cell r = read_file (c_addr, &u, fid);

  sp += 1;
  sp[1] = u;
  sp[0] = r;
}

Code (read_line)
{
  char *c_addr = (char *) sp[2];
  uCell u = sp[1];
  File *fid = (File *) sp[0];
  Cell ior;
  int r = read_line (c_addr, &u, fid, &ior);

  sp[2] = u;
  sp[1] = r;
  sp[0] = ior;
}

Code (reposition_file)
{
  File *fid = (File *) sp[0];
  long pos = UDC2UL (sp[1], sp[2]);

  sp += 2;
  sp[0] = reposition_file (fid, pos);
}

Code (resize_file)
{
  File *fid = (File *) sp[0];
  long size = UDC2UL (sp[1], sp[2]);

  sp += 2;
  if (resize_file (fid, size) != 0)
    *sp = errno;
  else
    *sp = 0, fid->size = (uCell) (size / BPBUF);
}

Code (write_file)
{
  char *c_addr = (char *) sp[2];
  uCell u = sp[1];
  File *fid = (File *) sp[0];

  sp += 2;
  sp[0] = write_file (c_addr, u, fid);
}

Code (write_line)
{
  char *c_addr = (char *) sp[2];
  uCell u = sp[1];
  File *fid = (File *) sp[0];

  sp += 2;
  if ((sp[0] = write_file (c_addr, u, fid)) == 0)
    putc ('\n', fid->f);
}

Code (file_status)
{
  int mode = file_access ((char *) sp[1], sp[0]);

  if (mode == -1)
    {
      sp[1] = 0;
      sp[0] = errno;
    }
  else
    {
      sp[1] = mode;
      sp[0] = 0;
    }
}

Code (flush_file)
{
  File *fid = (File *) sp[0];

  if (BLOCK_FILE == fid)
    {
      save_buffers_();
      sp[0] = 0;
    }
  else
    {
      if (fflush (fid->f))
	sp[0] = errno;
      else
	sp[0] = 0;
    }
}

Code (rename_file)
{
  char oldnm[PATH_LENGTH], newnm[PATH_LENGTH];

  store_filename ((char *) sp[3], sp[2], oldnm, sizeof oldnm);
  store_filename ((char *) sp[1], sp[0], newnm, sizeof newnm);
  sp += 3;
  *sp = rename (oldnm, newnm) ? errno : 0;
}

/* *INDENT-OFF* */
LISTWORDS (file) =
{
  CO ("BIN",		bin),
  CO ("CLOSE-FILE",	close_file),
  CO ("CREATE-FILE",	create_file),
  CO ("DELETE-FILE",	delete_file),
  CO ("FILE-POSITION",	file_position),
  CO ("FILE-SIZE",	file_size),
  CO ("INCLUDE-FILE",	include_file),
  CO ("INCLUDED",	included),
  CO ("OPEN-FILE",	open_file),
  OC ("R/O",		FMODE_RO),
  OC ("R/W",		FMODE_RW),
  CO ("READ-FILE",	read_file),
  CO ("READ-LINE",	read_line),
  CO ("REPOSITION-FILE",reposition_file),
  CO ("RESIZE-FILE",	resize_file),
  OC ("W/O",		FMODE_WO),
  CO ("WRITE-FILE",	write_file),
  CO ("WRITE-LINE",	write_line),
  CO ("FILE-STATUS",	file_status),
  CO ("FLUSH-FILE",	flush_file),
  CO ("RENAME-FILE",	rename_file)
};
COUNTWORDS (file, "File-access + extensions");
