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
 * facility.c ---	The Optional Facility Word Set
 * (duz 13Jul93)
 */

#include "sysdep.h"

#include <time.h>
#include <unistd.h>		/* sleep() */
#include "term.h"
#include "support.h"


Code (at_x_y)
{
	gotoxy (sp [1], sp [0]);
	sp += 2;
}

code (key_question)
{
	*--sp = FLAG (keypressed ());
}

Code (page)
{
	clrscr ();
}

/* Facility Extension Words */

Code (ekey)
{
	*--sp = (Cell)getekey ();
}

Code (ekey_to_char)
{
	--sp;
	sp [0] = FLAG ((uCell)sp [1] < 0x100);
}

Code (ekey_question)
{
	key_question_();
}

Code (emit_question)
{
	*--sp = TRUE;
}

Code (ms)
{
	sleep ((*sp++ + 999) / 1000);
}

Code (time_and_date)
{
	time_t t;
	struct tm *tm;
	time (&t);
	tm = localtime (&t);
	sp -= 6;
	sp [5] = tm->tm_sec;
	sp [4] = tm->tm_min;
	sp [3] = tm->tm_hour;
	sp [2] = tm->tm_mday;
	sp [1] = tm->tm_mon + 1;
	sp [0] = tm->tm_year + 1900;
}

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
