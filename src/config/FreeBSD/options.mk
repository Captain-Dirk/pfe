#
# FreeBSD/options.mk --- Part of Makefile for PFE, compiler options for FreeBSD
#

# My FreeBSD came with gcc-2.4.5 which dies in floating.c when register
# variables are enabled. Enable them if you have another gcc.

PREFIX	= '"/usr/local"'

SYSTEM	= FreeBSD

CC	= gcc -pipe -Wall
OPTIM	= -m486 -O2 -fomit-frame-pointer# -DUSE_REGS
DEBUG	= -g

CL	= $(CC)
CPP	= $(CC) -E

OPTIONS	= -D_BSD -DUSE_TERMCAP
STRIP	= -s
TERM_O	= termcap$o
SYS_O	= unix$o
LFLAGS	= -static
LIBS	= -ltermcap -lm


