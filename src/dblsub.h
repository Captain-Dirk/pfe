/*-
 * dblsub.h ---		Declarations for double number (64 Bit) arithmetics.
 *
 * (duz 16Jul93)
 *
 * $Id: dblsub.h,v 1.1.1.1 1997/01/19 20:28:44 duz Exp $
 */

#ifndef __DBLSUB_H
#define __DBLSUB_H

#ifndef __CONFIG_H
#include "config.h"
#endif

#ifndef __VIRTUAL_H
#include "virtual.h"
#endif

void dasl (dCell * a, int n);
void dasr (dCell * a, int n);
void dnegate (dCell * a);
void madd (dCell * a, Cell b);
void dadd (dCell * a, dCell * b);
void dsub (dCell * a, dCell * b);
int dless (dCell * a, dCell * b);
int duless (udCell * a, udCell * b);
udCell ummul (uCell a, uCell b);
dCell mmul (Cell a, Cell b);
udiv_t umdiv (udCell num, uCell denom);
fdiv_t smdiv (dCell num, Cell denom);
fdiv_t fmdiv (dCell num, Cell denom);

#endif
