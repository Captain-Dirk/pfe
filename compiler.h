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
 * compiler.h ---	lists of declarations reflecting internal structures
 *			of pfe mainly for decompiler (SEE) and debugger.
 * (duz 23Aug93)
 */

#ifndef __COMPILER_H
#define __COMPILER_H

code (noop);
void compile (void);		/* compiles execution semantics */
code (ahead);

code (backward_mark);		/* FORTH-83 style system extension words */
code (backward_resolve);
code (forward_mark);
code (forward_resolve);
code (bracket_compile);

code (smudge);
code (unsmudge);

code (if_execution);
code (else_execution);
code (do_execution);
code (question_do_execution);
code (of_execution);

code (postpone_execution);

code (literal_execution);
code (d_literal_execution);
code (f_literal_execution);

code (s_quote_execution);
code (c_quote_execution);
code (dot_quote_execution);
code (abort_quote_execution);
code (system_quote_execution);

code (local_exit);

extern pcode
	literal_execution_cfa,
	two_literal_execution_cfa,
	f_literal_execution_cfa,
	local_execution_cfa,
	local_paren_execution_cfa,
	to_local_cfa,
	local_exit_cfa,
	noop_cfa;

void create_runtime (void);
void constant_runtime (void);
void two_constant_runtime (void);
void f_constant_runtime (void);
void colon_runtime (void);
void sysvar_runtime (void);
void sysconst_runtime (void);

void only_runtime (void);
void vocabulary_runtime (void);
void does_defined_runtime (void);
void marker_runtime (void);

#endif
