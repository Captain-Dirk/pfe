/*-
 * support.h ---	Declare types and prototypes for support.c.
 * (duz 09Jul93)
 */

#ifndef __SUPPORT_H
#define __SUPPORT_H

#ifndef __SYSDEP_H
#include "config.h"
#endif

#ifndef __FORTH_H
#include "forth.h"
#endif

#ifndef FILE
#include <stdio.h>
#endif


/* miscellaneous =========================================================== */

void millisec (int ms);

code (rot);
code (invert);
code (fetch);
code (pocket);
code (update);
code (save_buffers);
code (close_all_files);
code (decimal);
code (key_question);

/* strings, memory ========================================================= */

_fast Cell aligned (Cell n);
_fast Cell dfaligned (Cell n);
_fast void *getmem (size_t size);
_fast void *xalloc (size_t size);

_fast void strpush (const char *s);
_fast char *pocket (void);
_fast int dash_trailing (char *s, int n);
_fast char *strlwr (char *str);
_fast char *strupr (char *str);
_fast void lower (char *p, int n);
_fast void upper (char *p, int n);
_fast char *store_c_string (const char *src, int n, char *dst, int max);
_fast char *store_filename (const char *src, int n, char *dst, int max);
_fast char *expand_filename (const char *nm, const char *path,
			     const char *ext, char *fn);
_fast char *search (const char *p1, int u1, const char *p2, int u2);
_fast int match (const char *pattern, const char *string);

/* floored divide and number i/o conversion ================================ */

_fast udiv_t udiv (uCell num, uCell denom);
_fast fdiv_t fdiv (Cell num, Cell denom);
_fast uCell u_d_div (udCell *ud, uCell denom);
_fast void u_d_mul (udCell *ud, uCell w, uCell c);

_fast int dig2num (Byte c, uCell *n, uCell base);
_fast char num2dig (uCell n);
_fast void hold (char c);
_fast const char *to_number (const char *p, uCell *n, udCell *d, uCell base);
_fast int number_question (const char *p, uCell n, dCell *d);

_fast char *str_ud_dot_r (udCell ud, char *p, int w, int base);
_fast char *str_d_dot_r (dCell d, char *p, int w, int base);
_fast char *str_dot (Cell n, char *p, int base);

code (less_number_sign);
code (number_sign_s);
code (number_sign_greater);

code (s_to_d);			/* in core.c */
code (d_dot_r);			/* in double.c */
code (d_dot);			/* in double.c */
code (dot_r);			/* in core.c */
code (dot);			/* in core.c */

_fast void d_dot_r (dCell d, int w);
_fast void d_dot (dCell d);
_fast void dot_r (Cell n, int w);
_fast void dot (Cell n);

/* console i/o ============================================================= */

code (standard_io);

void outc (char c);		/* these work on C-strings */
void outs (const char *s);	/* but adjust the OUT variable */
int outf (const char *s, ...) PRINTF (1,2);
void type (const char *s, Cell n); /* this works with a Forth-string */
void type_on_line (const char *s, Cell n);

code (type);			/* in core.c */
code (space);			/* in core.c */
code (cr);			/* in core.c */
code (backspace);		/* in misc.c */
code (bell);			/* in misc.c */

void spaces (int n);
code (spaces);			/* in core.c */

void tab (int n);
void dot_line (File *fid, Cell blk, Cell line);
int expect (char *p, Cell n);
int aCcept (char *p, int n);
int question_stop (void);
int question_cr (void);
code (start_question_cr);	/* in misc.c */

/* files =================================================================== */

long fsize (FILE *f);
long size (const char *fn);
long copy (const char *dst, const char *src, long limit);
int move (const char *src, const char *dst);
int resize (const char *fn, long size);

int systemf (const char *s, ...) PRINTF (1, 2);

void file_errorz (const char *fn);
void file_error (const char *fn, int len);
int file_access (const char *fn, int len);
File *create_file (const char *p, int n, int mode);
File *open_file (const char *p, int n, int mode);
int close_file (File *f);
int reposition_file (File *f, long pos);
int read_file (void *p, uCell *n, File *f);
int write_file (void *p, uCell n, File *f);
int resize_file (File *f, long size);
int read_line (char *p, uCell *u, File *f, Cell *ior);

/* source input ============================================================ */

code (query);
int next_line (void);

File *open_block_file (const char *name, int len);
int use_block_file (const char *name, int len);
void read_write (File *f, char *p, uCell n, int readflag);
char *buffer (File *fid, uCell n, int *reload);
char *block (File *fid, uCell n);
void update (File *fid);
void empty_buffers (File *fid);
void save_buffers (File *fid);
void list (File *fid, int n);

int refill (void);

void *save_input (void *p);
void *restore_input (void *p);
void source (char **p, int *n);
void skip_delimiter (char del);
int parse (char del, char **p, uCell *l);
char *word (char del);

/* dictionary and words lists ============================================== */

Wordl *word_list (void);
void forget (const char *above);

int wl_hash (const char *s, int l);
char **topmost (Wordl *w);
char *latest (void);

const char *search_wordlist (const char *nm, int l, const Wordl *w);
const char *find (const char *nm, int l);
const char *find_word (void);

code (align);			/* in core.c */
code (aligned);

char *alloc_string (const char *s, int l);
char *alloc_parsed_string (char del);
char *alloc_word (char del);
void header (pCode cfa, char flags);

char **name_to_link (const char *p);
char *link_to_name (char **l);
Xt link_from (char **lnk);
char **to_link (Xt xt);
#define TO_BODY(C)	((Cell *)((Xt)(C) + 1))
#define BODY_FROM(P)	((Xt)((Cell *)(P) - 1))
char *to_name (Xt xt);
Xt name_from (const char *p);
Xt runtime (void);
void dot_name (const char *nfa);

void wild_words (const Wordl *wl, const char *pattern, const char *category);
int complete_dictionary (char *in, char *out, int display);

code (only);
code (also);
code (definitions);
code (default_order);
code (reset_order);

uCell pfe_version_code (void);
void preload_dictionary (void);
long save_dictionary (Dict *d1, Dict *d2, const char *fn);
int reload_dictionary (const char *fn, Dict *dict);

/* inner and outer interpreter ============================================= */

void run_forth (Xt xt);
void call_forth (Xt xt);

void normal_execute (Xt xt);
extern void (*execute) (Xt xt);
void debug_off (void);

code (interpret);
void evaluate (char *p, int n);
void load (File *fid, uCell blk);
void load_file (char *fn, int cnt, int blk);
void thru (File *fid, int lo, int hi);
void include_file (File *f);
void included (const char *fn, int n);

/* ABORT and exception handling ============================================ */

extern jmp_buf abort_dest;
extern jmp_buf quit_dest;
void do_abort (void) NORETURN;

int cAtch (Xt xt);		/* catch is a keyword in C++ */
void tHrow (int id, ...) NORETURN; /* accepts -2 addr cnt */
void abortq (const char *fmt, ...) NORETURN PRINTF (1, 2);

code (question_comp);		/* in misc.c */
code (question_exec);
code (question_pairs);
code (store_csp);
code (question_csp);
code (question_loading);
code (question_stack);
void question_pairs (Cell n);
void question_file_open (File *f);

void initialize_system (void);

/* signal stuff ============================================================ */

void install_signal_handlers (void);
void swap_signals (void);
Xt forth_signal (int sig, Xt xt);
void load_signals (Wordl *wid);

#endif
