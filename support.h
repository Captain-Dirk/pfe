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
 * support.h ---	declare types and prototypes for support.c
 * (duz 09Jul93)
 */

#ifndef __SUPPORT_H
#define __SUPPORT_H

#ifndef __MISSING_H
#include "missing.h"
#endif

#ifndef __EF_H
#include "ef.h"
#endif

#ifndef FILE
#include <stdio.h>
#endif


/* miscellaneous =========================================================== */

code (decimal);
code (fetch);
code (dot);
code (swap);
code (rot);
code (invert);
code (until);
code (update);
code (save_buffers);
code (close_all_files);
code (dot_version);
code (dot_memory);
code (pocket);

/* runtimes and execution semantics of control flow words ================== */

void colon_runtime (void);
void create_runtime (void);
void constant_runtime (void);
void two_constant_runtime (void);
void f_constant_runtime (void);
void sysvar_runtime (void);
void sysconst_runtime (void);
void vocabulary_runtime (void);
void marker_runtime (void);
void does_defined_runtime (void);

code (exit);
code (branch);
code (question_branch);
code (drop);
code (literal_execution);
code (two_literal_execution);
code (f_literal_execution);

extern pcode compile_table [];

enum				/* to index the compile_table */
{
	compile_code_exit,
	compile_code_locals_bar,
	compile_code_local_exit,
	compile_code_local,
	compile_code_to_local,
	compile_code_does,
	compile_code_literal,
	compile_code_two_literal,
	compile_code_f_literal,
	compile_code_c_quote,
	compile_code_s_quote,
	compile_code_dot_quote,
	compile_code_abort_quote,
	compile_code_system_quote,
	compile_code_compile,
	compile_code_to_value,
	compile_code_branch,
	compile_code_question_branch,
	compile_code_do,
	compile_code_question_do,
	compile_code_loop,
	compile_code_plus_loop,
	compile_code_of,
	compile_code_endcase
};

#define	COMPILE(X) COMMA (compile_table + compile_code_##X)

/* strings ================================================================= */

char *search (char *p1, int u1, char *p2, int u2);

/* floored divide and number i/o conversion ================================ */

fdiv_t fdiv (Cell num, Cell denom);

char num2dig (uCell n);
void hold (char c);
int dig2num (Byte c, uCell *n);
char *to_number (char *p, uCell *n, dCell *d);
Flag floating_question (char *p, uCell n, double *f);

code (less_number_sign);
code (number_sign_s);
code (number_sign_greater);

code (s_to_d);			/* in core.c */
code (d_dot);			/* in double.c */
code (d_dot_r);			/* in double.c */

/* i/o on standard input/output ============================================ */

void outc (char c);
void outs (char *s);
int outf (char *s, ...);
void type (char *s, Cell n);
code (type);			/* in core.c */
code (space);			/* in core.c */
code (cr);			/* in core.c */
code (backspace);		/* in misc.c */
code (bell);			/* in misc.c */
void spaces (int n);
code (spaces);			/* in core.c */
void tab (int n);
void dot_line (Cell n, Cell l);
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
int file_access (char *fn, int n);

/* source input ============================================================ */

code (query);
int next_line (void);
int use_block_file (char *name, int len);
void read_write (File *f, char *p, uCell n, Flag readflag);
char *buffer (uCell n, int *reload);
char *block (uCell n);
int refill (void);

void save_input (Input **p);
void restore_input (Input **p);
void source (char **p, int *n);
int parse (char del, char **p, uCell *l);
char *word (char del);

/* dictionary and words lists ============================================== */

void new_local (char *name, int len);
int find_local (char *name, int len);

Wordl *word_list (void);
void forget (void *above);

int wl_hash (char *s, int l);
char **thrwlw (Wordl *w);
char *latest (void);

char *search_wordlist (char *nm, int l, Wordl *w);
char *find (char *nm, int l);
char *tick (CFA *xt);

Cell aligned (Cell n);
code (align);			/* in core.c */
code (aligned);

char *alloc_string (char *s, int l);
char *alloc_parsed_string (char del);
Head *make_head (char *name, int count, char flags, Wordl *wid);
void header (pcode cfa, char flags);

#define TO_BODY(C)	((Cell *)((CFA)(C) + 1))
#define BODY_FROM(P)	((CFA)((Cell *)(P) - 1))
#define	TO_LINK(C)	((char **)((CFA)(C) - 2))
#define	LINK_FROM(L)	((CFA)((char **)(L) + 2))

char *link_to_name (char **l);
char **name_to_link (char *p);
char *to_name (CFA c);
CFA name_from (char *p);
CFA runtime (void);
void dot_name (char *nfa);

code (only);
code (forth);
code (also);
code (definitions);

void dictionary_preload (void);

/* inner and outer interpreter ============================================= */

code (interpret);
void load (uCell blk);
void include_file (File *f);
void included (char *fn, int n);

/* QUIT, ABORT and exception handling ====================================== */

code (quit);

extern jmp_buf abort_dest;
void do_abort (void);
void abortq (char *fmt, ...);
int catch (CFA xt);
void throw (int code, ...);

code (question_comp);		/* in misc.c */
code (question_exec);
code (question_pairs);
code (store_csp);
code (question_csp);
code (question_loading);
code (question_stack);
void question_pairs (Cell n);
void question_file_open ();

/* compiler ================================================================ */

code (ahead);
code (backward_mark);		/* FORTH-83 style system extension words */
code (backward_resolve);	/* in misc.c */
code (forward_mark);
code (forward_resolve);
code (bracket_compile);		/* to implement COMPILE in misc.c */
code (smudge);
code (unsmudge);

#endif
