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
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * This file is version 0.8.4 of 24-Aug-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.z
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * efpreload.h ---	types, codes and macros for initial symbol table load
 * (duz 09Jul93)
 */

#ifndef __SYSDEP_H
#include "sysdep.h"
#endif

struct comp_exec_pair		/* immediate definitions with separate */
{				/* compilation and execution semantics */
	pcode exec;		/* what to do when executing */
	pcode comp;		/* what to do when compiling */
};

struct word			/* describe a word for registration */
{				/* in the dictionary */
	char *name;		/* name of word */
	void *ptr;		/* code it executes or something */
};

struct words			/* describes the set of words */
{				/* a module registers to the dictionary */
	int n;
	struct word *w;
	char *name;
};

#define COMPILES(C,E)\
	struct comp_exec_pair C##_pair = { E##_, C##_ }
#define LISTWORDS(SET)\
	struct word SET##_word []
#define COUNTWORDS(SET,NAME)\
	struct words SET##_words = { DIM (SET##_word), SET##_word, NAME }

enum				/* codes encoding the kind of definition */
{				/* i.e. which runtime to fill into the cfa: */
	CO_def = 0100,		/*  code definition */
	CI_def,			/*  immediate code definition */
	CS_def,			/*  immediate with execution semantics */
	SV_def,			/*  system variable */
	SC_def,			/*  system constant */
	OC_def,			/*  ordinary constant */
	VO_def			/*  vocabulary */
};

/* macros to build the entries in the wordlists: */
#define	CO(NM,PCODE)		{ "\100"NM, (void *)PCODE##_ }
#define	CI(NM,PCODE)		{ "\101"NM, (void *)PCODE##_ }
#define CS(NM,PAIR)		{ "\102"NM, (void *)&PAIR##_pair }
#define	SV(NM,VAR)		{ "\103"NM, (void *)&(VAR) }
#define	SC(NM,VAR)		{ "\104"NM, (void *)&(VAR) }
#define	OC(NM,VAL)		{ "\105"NM, (void *)(VAL) }
#define	VO(NM,RUNTM)		{ "\106"NM, (void *)(RUNTM) }
