/* This file is version 0.7.1 of 28-Jul-93 */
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
 * term.h ---	declarations for terminal control library
 * (duz 09May93)
 */

#ifndef __MISSING_H
#include "missing.h"
#endif

extern int xmax, ymax;

int init_term (void);

int keypressed (void);
int getch (void);
char getkey (void);
char getckey (void);

void _cputc (int c);
void cputc (char c);
void cputs (char *s);
void cprintf (char *fmt, ...);
void gotoxy (int x, int y);
void wherexy (int *x, int *y);

void goleft (void);
void goright (void);
void goup (void);
void godown (void);

void home (void);
void clrscr (void);
void clreol (void);
void clrdown (void);
void bell (void);

void standout_on (void);
void standout_off (void);
void bright (void);
void reverse (void);
void blinking (void);
void normal (void);
void underline_on (void);
void underline_off (void);
