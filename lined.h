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
 * lined.h --- declarations for line editor
 * (duz 08Jun93)
 */

/* Simple input of one line only: initialize the members string and max_length
   and all others with 0, then call lined().
   For history comfort: before first call to lined() initialize history and
   history_max with a static or malloc()-ed memory area, all others with 0.
   Then don't change the components between further calls to lined()
*/

struct lined
{
	char	*string;	/* where to place the result */
	int	max_length;	/* maximum chars to input */
	char	*history;	/* where the history is kept */
	int	history_max;	/* size of history area */
	int	length;		/* output: how many chars actually typed */
	char	overtype, caps, hidden;
	/* these are for internal use only */
	int	cursor,
		history_length,
		history_read,
		history_write;
};

int lined (struct lined *l, char *dflt);
