/*
 * This file is part of the portable Forth environment written in ANSI C.
 * Copyright (C) 1993  Dirk Uwe Zoller
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * This file is version 0.9.3a of 11-Mar-94
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * preload.h ---	types, codes and macros for initial symbol table load
 * (duz 09Jul93)
 */

#ifndef __SYSDEP_H
#include "sysdep.h"
#endif

struct word			/* describe a word for registration */
{				/* in the dictionary */
  char *name;			/* name of word */
  pcode ptr;			/* code it executes or something */
};				/* according to spc@pineal.math.fau.edu: */
				/* 'void *' doesn't work here on SGI */

struct words			/* describes the set of words */
{				/* a module loads into the dictionary */
  int n;			/* how many words? */
  struct word *w;		/* pointer to vector of words */
#if DEBUG
  char *name;			/* name of word set */
#endif
};

#define LISTWORDS(SET)\
	struct word SET##_word []
#if DEBUG
#define COUNTWORDS(SET,NAME)\
	struct words SET##_words = { DIM (SET##_word), SET##_word, NAME }
#else
#define COUNTWORDS(SET,NAME)\
	struct words SET##_words = { DIM (SET##_word), SET##_word }
#endif

enum				/* encoding the kind of definition */
{				/* i.e. which runtime to fill into the cfa: */
  CO_def = 0100,		/*  code definition */
  CI_def,			/*  immediate code definition */
  CS_def,			/*  immediate state smart words */
  SV_def,			/*  system variable */
  SD_def,			/*  dictionary related system variable */
  SC_def,			/*  system constant */
  OC_def,			/*  ordinary constant */
  VO_def			/*  vocabulary */
};

/* macros to build the entries in the wordlists: */
#define	CO(NM,PCODE)		{ "\100"NM, PCODE##_ }
#define	CI(NM,PCODE)		{ "\101"NM, PCODE##_ }
#define CS(NM,SEM)		{ "\102"NM, (pcode)&SEM##_semantics }
#define	SV(NM,VAR)		{ "\103"NM, (pcode)&(VAR) }
#define	SD(NM,COMPONENT)	{ "\104"NM, (pcode)OFFSET_OF(Dict, COMPONENT) }
#define	SC(NM,VAR)		{ "\105"NM, (pcode)&(VAR) }
#define	OC(NM,VAL)		{ "\106"NM, (pcode)(VAL) }
#define	VO(NM,RUNTM)		{ "\107"NM, (pcode)(RUNTM) }
