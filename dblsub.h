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
 * dblsub.h ---	Declarations for double number (64 Bit) arithmetics.
 *		This file depends on GNU-C version 2.3.3
 *
 * (duz 16Jul93)
 */

#ifndef __DBLSUB_H
#define __DBLSUB_H

#ifndef __MISSING_H
#include "missing.h"
#endif

#include "efconst.h"
#include "eftypes.h"

void madd (dCell *a, Cell b);
void dnegate (dCell *a);
void dasl (dCell *a, int n);
void dasr (dCell *a, int n);
void dadd (dCell *a, dCell *b);
void dsub (dCell *a, dCell *b);
int dless (dCell *a, dCell *b);
int duless (dCell *a, dCell *b);
void udmul (dCell *a, dCell *b);
dCell ummul (uCell a, uCell b);
dCell mmul (Cell a, Cell b);
ddiv_t uddiv (dCell num, dCell denom);
fdiv_t umdiv (dCell num, uCell denom);
fdiv_t fmdiv (dCell num, Cell denom);
fdiv_t smrem (dCell num, Cell denom);

#endif
