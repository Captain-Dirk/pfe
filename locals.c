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
 * locals.c ---		The Optional Locals Word Set
 * (duz 08Jul93)
 */

#include "sysdep.h"

#include "ef.h"
#include "support.h"


Code (paren_local)
{
	new_local ((char *)sp [1], sp [0]);
	sp += 2;
}

Code (locals_bar)
{
	for (;;)
	{
		char *p = word (' ');
		int l = *(Byte *)p++;

		if (l == 1 && *p == '|')
			break;
		new_local (p, l);
	}
	new_local (NULL, 0);
}

code (local_execution)
{
	*--sp = lp [(int)*ip++];
}

code (local_exit)
{
	lp = (Cell *)rp [1];
	rp = (CFA **)*rp;
	ip = *rp++;
}

code (to_local)
{
	lp [(int)*ip++] = *sp++;
}


LISTWORDS (locals) =
{
	CI ("(LOCAL)",		paren_local),
	CI ("LOCALS|",		locals_bar),
};
COUNTWORDS (locals, "Locals + extensions");
