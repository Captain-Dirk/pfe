/* This file is version 0.7.4a of 04-Aug-93 */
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
 * memory.c ---		The Optional Memory Allocation Word Set
 * (duz 08Jul93)
 */

#include "missing.h"

#ifdef AIX3
#include <sys/errno.h>
#else
#include <errno.h>
#endif
#include <stdlib.h>

#include "ef.h"


Code (allocate)
{
	if ((*sp = (Cell)malloc ((size_t)*sp)) != 0)
		*--sp = 0;
	else
		*--sp = errno;
}

Code (free)
{
	errno = 0;
	free (*(void **)sp);
	*sp = errno;
}

Code (resize)
{
	void *p = realloc ((void *)sp [1], (size_t)sp [0]);
	if (p == NULL)
		sp [0] = errno;
	else
		sp [1] = (Cell)p, sp [0] = 0;
}


LISTWORDS (memory) =
{
	CO ("ALLOCATE",		allocate),
	CO ("FREE",		free),
	CO ("RESIZE",		resize)
};
COUNTWORDS (memory, "Memory allocation");
