/* This file is version 0.7.2 of 29-Jul-93 */
/*****************************************************************************/
/* This is a preliminary version. It's provided for evaluation and comment   */
/* only. It's updated weekly!						     */
/*****************************************************************************/
/*									     */
/*  This file belongs to portable Forth-Environment, written in C.	     */
/*  It is copyright Dirk Uwe Zoller 1993.				     */
/*									     */
/*  You are welcome to use and modify it and to copy and share it with	     */
/*  others on disks, via e-mail, ftp or bulletin board systems		     */
/*  PROVIDED THAT:							     */
/*									     */
/*	- you leave THIS MESSAGE INTACT on every file			     */
/*	- you copy and share the PACKAGE AS A WHOLE only, not in parts	     */
/*	- you CHARGE NO FEE for copying it				     */
/*	- if you choose to give away a changed version:			     */
/*	  clearly STATE, WHAT THESE CHANGES ARE and which original version   */
/*	  you started from						     */
/*									     */
/*  I want this system to be a working, really usable piece of software.     */
/*  If you find any bugs in it, please let me know. I'll try to fix them.    */
/*  Also tell me if you would like to have more features implemented. Of     */
/*  cause: I can't promise to implement everything.			     */
/*  Please send your comments via internet to				     */
/*									     */
/*		duz@roxi.rz.fht-mannheim.de				     */
/*									     */
/*  Check for the latest version of this package via anonymous ftp at	     */
/*									     */
/*		roxi.rz.fht-mannheim.de					     */
/*		/pub/unix/languages/ef-VERSION.tar.z			     */
/*									     */
/*  Thank You.								     */
/*									     */
/*****************************************************************************/
/*
 * file.c ---		The Optional File-Access Word Set and
 *			File-Access Extension Words.
 * (duz 12Jul93)
 */

#include "missing.h"

#include <stdio.h>
#include <errno.h>
#include <sys/stat.h>
#include "ef.h"
#include "support.h"


Code (bin)
{
	*sp += FMODE_BIN;
}

Code (close_file)
{
	*sp = close_file ((File *)*sp)
		? errno : 0;
}

Code (create_file)
{
	sp [2] = (Cell)create_file ((char *)sp [2], sp [1], sp [0]);
	sp++;
	sp [0] = sp [1] ? 0 : errno;
}

Code (delete_file)
{
	char fn [128];

	store_asciiz ((char *)sp [1], sp [0], fn, sizeof fn);
	*++sp = remove (fn) == 0
		? 0 : errno;
}

Code (file_position)
{
	dCell d;

	d.lo = ftell (((File *)*sp)->f);
	d.hi = 0;
	sp -= 2;
	*(dCell *)&sp [1] = d;
	*sp = errno;
}

Code (file_size)
{
	dCell d;
	fpos_t size;
	FILE *f = ((File *)*sp)->f;

	clearerr (f);
	size = fsize (f);
	sp -= 2;
	d.hi = 0;
	if (size != (fpos_t)-1)
	{
		d.lo = size;
		*sp = 0;
	}
	else
	{
		d.lo = 0;
		*sp = errno;
	}
	*(dCell *)&sp [1] = d;
}

Code (include_file)
{
	include_file ((File *)*sp++);
}

Code (included)
{
	char *fn;
	int n;

	fn = (char *)sp [1];
	n = sp [0];
	sp += 2;
	included (fn, n);
}

Code (open_file)
{
	sp [2] = (Cell)open_file ((char *)sp [2], sp [1], sp [0]);
	sp++;
	sp [0] = sp [1] ? 0 : errno;
}

Code (read_file)
{
	char *p = (char *)sp [2];
	sp [2] = sp [1];
	sp [1] = read_file (p, (uCell *)&sp [2], (File *)sp [0]);
	sp++;
}

Code (read_line)
{
	uCell n = sp [1];
	sp [1] = read_line ((char *)sp [2], &n, (File *)sp [0], &sp [0]);
	sp [2] = n;
}

Code (reposition_file)
{
	dCell d = *(dCell *)&sp [1];

	sp [2] = reposition_file (d.lo, (File *)sp [0]);
	sp += 2;
}

Code (resize_file)
{
	File *f = (File *)*sp++;
	dCell d = *(dCell *)sp;
	int r;

	if (f == NULL || f->f == NULL)
		throw (THROW_FILE_NEX);
	fclose (f->f);
	r = resize_file (f->name, d.lo);
	f->f = fopen (f->name, f->mdstr);
	++sp;
	if (r)
		f->size = d.lo / BPBUF, *sp = 0;
	else
		*sp = errno;
}

Code (write_file)
{
	sp [2] = write_file ((char *)sp [2], sp [1], (File *)sp [0]);
	sp += 2;
}

Code (write_line)
{
	FILE *f = ((File *)sp [0])->f;
	write_file_();
	putc ('\n', f);
}

Code (file_status)
{
	int mode = file_access ((char *)sp [1], sp [0]);

	if (mode == -1)
	{
		sp [1] = 0;
		sp [0] = errno;
	}
	else
	{
		sp [1] = mode;
		sp [0] = 0;
	}
}

Code (flush_file)
{
	File *f = (File *)sp [0];

	if (sys.file == f)
		save_buffers_();
	fflush (f->f);
}

Code (rename_file)
{
	char old [80], new [80];
	store_asciiz ((char *)sp [3], sp [2], old, sizeof old);
	store_asciiz ((char *)sp [1], sp [0], old, sizeof old);
	sp += 3;
	*sp = rename (old, new) ? errno : 0;
}


LISTWORDS (file) =
{
	CO ("BIN",		bin),
	CO ("CLOSE-FILE",	close_file),
	CO ("CREATE-FILE",	create_file),
	CO ("DELETE-FILE",	delete_file),
	CO ("FILE-POSITION",	file_position),
	CO ("FILE-SIZE",	file_size),
	CO ("INCLUDE-FILE",	include_file),
	CO ("INCLUDED",		included),
	CO ("OPEN-FILE",	open_file),
	OC ("R/O",		FMODE_RO),
	OC ("R/W",		FMODE_RW),
	CO ("READ-FILE",	read_file),
	CO ("READ-LINE",	read_line),
	CO ("REPOSITION-FILE",	reposition_file),
	CO ("RESIZE-FILE",	resize_file),
	OC ("W/O",		FMODE_WO),
	CO ("WRITE-FILE",	write_file),
	CO ("WRITE-LINE",	write_line),
	CO ("FILE-STATUS",	file_status),
	CO ("FLUSH-FILE",	flush_file),
	CO ("RENAME-FILE",	rename_file)
};
COUNTWORDS (file, "File-access + extensions");
