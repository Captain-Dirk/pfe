#
# Linux/options.mk ---	Part of Makefile for PFE, compiler options for Linux.
#
# $Id: options.mk,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $

PREFIX	= /usr/local
PFELIB	= $(PREFIX)/lib/pfe
PFEHLP	= $(PFELIB)/help

CC	= gcc -m486 -pipe -Wall -mpreferred-stack-boundary=2

# comment out -DUNROLL_NEXT when you run it on a Pentium
OPTIM	= -O2 -fomit-frame-pointer -fno-force-mem -fno-force-addr -DUSE_REGS -DUNROLL_NEXT

# specifying -ansi -pedantic disables global register variables
DEBUG	= -g -O -ansi -pedantic

CL	= $(CC)
CPP	= $(CC) -E

OPTIONS	=
LIBS	= -lncurses -lm

# It's possible to use the improved ncurses library like this
# but it has no advantages.
#OPTIONS = -I/usr/include/ncurses
#LIBS	= -lncurses -lm

STRIP	= -s
LFLAGS	=
TERM_O	= termunix$o
SYS_O	= unix$o
