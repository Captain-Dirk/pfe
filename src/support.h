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
 * This file is version 0.9.1c of 24-Feb-94
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * support.h ---	declare types and prototypes for support.c
 * (duz 09Jul93)
 */

#ifndef __SUPPORT_H
#define __SUPPORT_H

#ifndef __SYSDEP_H
#include "sysdep.h"
#endif

#ifndef __FORTH_H
#include "forth.h"
#endif

#ifndef FILE
#include <stdio.h>
#endif


/* miscellaneous =========================================================== */

code (rot);
code (invert);
code (fetch);
code (pocket);
code (update);
code (save_buffers);
code (close_all_files);
code (decimal);
code (key_question);

/* strings ================================================================= */

char *stpcpy (char *dst, const char *src);
void to_lower (char *p, int n);
void to_upper (char *p, int n);
char *expand_filename (char *nm, char *path, char *ext, char *fn);
char *search (char *p1, int u1, char *p2, int u2);

/* floored divide and number i/o conversion ================================ */

udiv_t udiv (uCell num, uCell denom);
fdiv_t fdiv (Cell num, Cell denom);
uCell u_d_div (udCell *ud, uCell denom);
void u_d_mul (udCell *ud, uCell w, uCell c);

int dig2num (Byte c, uCell *n, uCell base);
char num2dig (uCell n);
void hold (char c);
char *to_number (char *p, uCell *n, udCell *d, uCell base);
int number_question (char *p, uCell n, dCell *d);
Flag to_float (char *p, Cell n, double *f);

char *str_ud_dot_r (udCell ud, char *p, int w, int base);
char *str_d_dot_r (dCell d, char *p, int w, int base);
char *str_dot (Cell n, char *p, int base);

code (less_number_sign);
code (number_sign_s);
code (number_sign_greater);

code (s_to_d);			/* in core.c */
code (d_dot_r);			/* in double.c */
code (d_dot);			/* in double.c */
code (dot_r);			/* in core.c */
code (dot);			/* in core.c */

void d_dot_r (dCell d, int w);
void d_dot (dCell d);
void dot_r (Cell n, int w);
void dot (Cell n);

/* console i/o ============================================================= */

code (standard_io);

void outc (char c);		/* these work on C-strings */
void outs (char *s);		/* but adjust the OUT variable */
int outf (char *s, ...);
void type (char *s, Cell n);	/* this works with a Forth-string */

code (type);			/* in core.c */
code (space);			/* in core.c */
code (cr);			/* in core.c */
code (backspace);		/* in misc.c */
code (bell);			/* in misc.c */

void spaces (int n);
code (spaces);			/* in core.c */

void tab (int n);
void dot_line (Cell blk, Cell line);
int expect (char *p, Cell n);
int accept (char *p, int n);
int question_stop (void);
int question_cr (void);
code (start_question_cr);	/* in misc.c */

/* files =================================================================== */

enum 
{
	FMODE_RO = 1, FMODE_WO,  FMODE_RW,
	FMODE_ROB,    FMODE_WOB, FMODE_RWB
};
#define FMODE_BIN (FMODE_ROB - FMODE_RO)

void store_asciiz (char *src, int n, char *dst, int max);

int file_access (char *fn);
File *create_file (char *p, int n, int mode);
File *open_file (char *p, int n, int mode);
int close_file (File *f);
fpos_t fsize (FILE *f);
int reposition_file (fpos_t pos, File *f);
int read_file (void *p, uCell *n, File *f);
int write_file (void *p, uCell n, File *f);
int read_line (char *p, uCell *u, File *f, Cell *ior);
fpos_t file_copy (char *dst, char *src, fpos_t limit);
int lengthen_file (char *fn, fpos_t n);
int resize (char *fn, fpos_t size);
int resize_file (File *f, fpos_t size);
int systemf (char *s, ...);

/* source input ============================================================ */

code (query);
int next_line (void);
int use_block_file (char *name, int len);
void read_write (File *f, char *p, uCell n, Flag readflag);
char *buffer (uCell n, int *reload);
char *block (uCell n);
int refill (void);

void *save_input (void *p);
void *restore_input (void *p);
void source (char **p, int *n);
int parse (char del, char **p, uCell *l);
char *word (char del);

/* dictionary and words lists ============================================== */

Wordl *word_list (void);
void forget (char *above);

int wl_hash (char *s, int l);
char **thread_with_latest (Wordl *w);
char *latest (void);

char *search_wordlist (char *nm, int l, Wordl *w);
char *find (char *nm, int l);
char *tick (CFA *xt);

Cell aligned (Cell n);
code (align);			/* in core.c */
code (aligned);

char *alloc_string (char *s, int l);
char *alloc_parsed_string (char del);
void header (pcode cfa, char flags);

char **name_to_link (char *p);
char *link_to_name (char **l);
CFA link_from (char **lnk);
char **to_link (CFA cfa);
#define TO_BODY(C)	((Cell *)((CFA)(C) + 1))
#define BODY_FROM(P)	((CFA)((Cell *)(P) - 1))
char *to_name (CFA c);
CFA name_from (char *p);
CFA runtime (void);
void dot_name (char *nfa);

int complete_dictionary (char *in, char *out);

code (only);
code (forth);
code (also);
code (definitions);

uCell pfe_version_code (void);
void preload_dictionary (void);
long save_dictionary (Dict *d1, Dict *d2, char *fn);
int reload_dictionary (char *fn, Dict *dict);

/* inner and outer interpreter ============================================= */

#ifdef LINUX
code (call_c);			/* Linux shared library calls -- KAH 930824 */
#endif

void run_forth (CFA xt);
code (interpret);
void evaluate (char *p, int n);
void load (uCell blk);
void include_file (File *f);
void included (char *fn, int n);

/* ABORT and exception handling ============================================ */

extern jmp_buf abort_dest;
void do_abort (void);

int cAtch (CFA xt);		/* catch is a keyword in C++ */
extern void (*throw) (int code, ...); /* accepts -2 addr cnt */
void abortq (char *fmt, ...);	/* accepts printf()-like parameters */

code (question_comp);		/* in misc.c */
code (question_exec);
code (question_pairs);
code (store_csp);
code (question_csp);
code (question_loading);
code (question_stack);
void question_pairs (Cell n);
void question_file_open (File *f);

int initialize_system (void);

#endif
