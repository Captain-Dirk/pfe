#
# SunOS/options.mk ---	Part of Makefile, compiler options for SunOS.
#
# $Id: options.mk,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $

PREFIX	= /usr/local
PFELIB	= $(PREFIX)/lib/pfe
PFEHLP	= $(PFELIB)/help

SYSTEM	= SunOS

CC	= gcc -pipe -Wall
OPTIM	= -O2 -fomit-frame-pointer# -DUSE_REGS
DEBUG	= -g -O

#CC	= /opt/SUNWspro/bin/CC
#OPTIM	= -fast
#DEBUG	= -O

CL	= $(CC)
CPP	= $(CC) -E

STRIP	= -s
OPTIONS	= -D_BSD
TERM_O	= termunix$o
SYS_O	= unix$o
LFLAGS	=
LIBS	= -ltermcap -lm# -lucb


