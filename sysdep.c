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
 * sysdep.c ---	put here any definitions, missing in your system
 * (duz 05Aug93)
 */

#include "sysdep.h"

/* ========================================================================= */
#if defined (LINUX)
/* ========================================================================= */

/* Linux must be an ideal system. Nothing's missing! */

/* ========================================================================= */
#elif defined (AIX3)
/* ========================================================================= */

char PC, *UP, *BC;		/* now use -lcurses instead of -ltermcap */
short ospeed;

/* ========================================================================= */
#elif defined (HPUX)
/* ========================================================================= */

char PC, *UP, *BC;		/* now use -lcurses instead of -ltermcap */
short ospeed;

/*
 * Simple acosh(), asinh(), atanh() for those unfortunates who don't
 * have them. These are oversimplified routines (no error or boundry
 * checking). !!! DONT TRUST THESE ROUTINES !!!
 */
#include <math.h>
double acosh (double n)
	{ return log (n + sqrt (n * n - 1)); }
double asinh (double n)
	{ return (n < 0 ? -1.0 : 1.0) * log (fabs (n) + sqrt (n * n + 1)); }
double atanh (double n)
	{ return log (1.0 + ((2.0 * n) / (1.0 - n))) * 0.5; }

/* ========================================================================= */
#elif defined (SYSVR2)		/* provided by: mte@cirion.fi, Marko Teiste  */
/* ========================================================================= */

#include <stdio.h>

int
rename (const char *source, const char *target)
/*
 *  Rename file,
 *  This is not foolproof routine, one of those "I'll do it better when
 *  I have more time" things
 */
{
	char save_name [PATH_MAX+1]; /* Name of saved file */

	if (access(target, 0) == 0)
	{
		sprintf (save_name, "%s~", target);
		if (access (save_name, 0) == 0 ||
		    unlink (save_name) == -1 ||
		    link (target, save_name) == -1 ||
		    unlink (target) == -1)
			return -1;
	}
	if (link (source, target) == -1)
	{
		if (save_name != NULL)
			if (link (save_name, target) == -1)
				return -1;
			else
				unlink (save_name);
		return -1;
	}
	if (unlink (source) == -1)
		return -1;
	if (save_name != NULL)
		unlink (save_name);
	return 0;
}

/*
 * Simple acosh(), asinh(), atanh() for those unfortunates who don't
 * have them. These are oversimplified routines (no error or boundry
 * checking). !!! DONT TRUST THESE ROUTINES !!!
 */
#include <math.h>
double acosh (double n)
	{ return log (n + sqrt (n * n - 1)); }
double asinh (double n)
	{ return (n < 0 ? -1.0 : 1.0) * log (fabs (n) + sqrt (n * n + 1)); }
double atanh (double n)
	{ return log (1.0 + ((2.0 * n) / (1.0 - n))) * 0.5; }


/* ========================================================================= */
#endif
/* ========================================================================= */
