/*****************************************************************************/
/*  This is a preliminary version. It's provided for evaluation and comment  */
/*  only. It's updated weekly!						     */
/*****************************************************************************/
/*									     */
/*  This file belongs to the portable Forth-Environment written in C.	     */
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
/*  This file is version 0.7.6 of 09-Aug-93.				     */
/*  Check for the latest version of this package via anonymous ftp at	     */
/*									     */
/*		roxi.rz.fht-mannheim.de					     */
/*		/pub/unix/languages/ef-VERSION.tar.z			     */
/*									     */
/*  Thank You.								     */
/*									     */
/*****************************************************************************/
/*
 * block.c ---		The Optional Block Word Set
 * (duz 19Jul93)
 */

#include "sysdep.h"

#include <string.h>
#include <limits.h>

#include "ef.h"
#include "support.h"

Code (block)
{
	*sp = (Cell)block (*sp);
}

Code (buffer)
{
	int n;
	*sp = (Cell)buffer (*sp, &n);
}

Code (empty_buffers)
{
	File *f = sys.file;

	question_file_open (f);
	ZERO (f->buffer);
	f->n = UINT_MAX;
	f->updated = 0;
}

Code (flush)
{
	save_buffers_();
	empty_buffers_();
}

Code (list)
{
	int i;

	for (i = 0; i < 16; i++)
	{
		cr_();
		outf ("%2d: ", i);
		dot_line (*sp, i);
	}
	sys.scr = *sp++;
}

Code (load)
{
	load (*sp++);
}

code (save_buffers)
{
	File *f = sys.file;
	if (f && f->updated)
	{
		read_write (f, f->buffer, f->n, FALSE);
		fflush (f->f);
		f->updated = 0;
	}
}

Code (thru)
{
	Cell i = sp [1];
	Cell n = sp [0];
	sp += 2;
	while (i <= n)
		load (i++);
}

code (update)
{
	question_file_open (sys.file);
	sys.file->updated = 1;
}

LISTWORDS (block) =
{
	SV ("BLK",		sys.blk),
	CO ("BLOCK",		block),
	CO ("BUFFER",		buffer),
	CO ("EMPTY-BUFFERS",	empty_buffers),
	CO ("FLUSH",		flush),
	CO ("LIST",		list),
	CO ("LOAD",		load),
	CO ("SAVE-BUFFERS",	save_buffers),
	SV ("SCR",		sys.scr),
	CO ("THRU",		thru),
	CO ("UPDATE",		update),
};
COUNTWORDS (block, "Block + extensions");
