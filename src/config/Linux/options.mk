#
# Linux/options.mk ---	Part of Makefile for PFE, compiler options for Linux.
#

PREFIX	= /usr/local
PFELIB	= $(PREFIX)/lib/pfe
PFEHLP	= $(PFELIB)/help

# specifying -ansi -pedantic disables global register variables
CC	= gcc -m486 -pipe -Wall #-ansi -pedantic
OPTIM	= -O2 -fomit-frame-pointer -DUSE_REGS
DEBUG	= -g -O

CL	= $(CC)
CPP	= $(CC) -E

OPTIONS	=
LIBS	= -ltermcap -lm

# It's possible to use the improved ncurses library like this
# but it has no advantages.
#OPTIONS = -I/usr/include/ncurses
#LIBS	= -lncurses -lm

STRIP	= -s
LFLAGS	= 
TERM_O	= termunix$o
SYS_O	= unix$o


