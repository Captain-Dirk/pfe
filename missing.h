/* This file is version 0.7.3 of 30-Jul-93 */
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
 * missing.h ---	missing declarations in your system
 *
 *			This file is included from every source module
 *			in the first first place.
 *			Insert any missing declarations HERE!
 * (duz 26Jul93)
 */

#ifndef __MISSING_H
#define __MISSING_H

#ifdef LINUX

/* Linux must be an ideal system. Nothing's missing! */

#endif

#if defined (AIX12) || defined (AIX31)
#if defined (AIX12)
typedef unsigned long fpos_t;
#endif
/* On my site the AIX systems lack the termcap.h file. */
#include <sys/types.h>
extern char PC;
extern char *UP;
extern char *BC;
extern short ospeed;
typedef int (*outfuntype) (int);
int tgetent (char *, char *);
int tgetnum (char *);
int tgetflag (char *);
char *tgetstr (char *, char **);
int tputs (char *, int, outfuntype);
char *tgoto (char *, int, int);

#define pow10(X)	pow (10., (X))
#endif /* AIX */


#endif /* _MISSING_H_ */
