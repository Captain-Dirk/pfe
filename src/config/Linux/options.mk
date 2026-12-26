#
# Linux/options.mk ---	Part of Makefile for PFE, compiler options for Linux.
#
# $Id: options.mk,v 1.2 1998/03/21 11:21:30 duz Exp $

PREFIX	= /usr/local
PFELIB	= $(PREFIX)/lib/pfe
PFEHLP	= $(PFELIB)/help

# The sources are C89 and access Cells through casted pointers.
CC	= gcc -std=gnu89 -fno-strict-aliasing -pipe -Wall

# On i386 you can add -DUSE_REGS for global register variables. There is
# no register assignment for x86-64 in virtual.h, it didn't make it faster.
OPTIM	= -O2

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
