#
# ULTRIX/options.mk ---	Part of Makefile for PFE, compiler options on ULTRIX
#


PREFIX	= '"/usr/local"'

# You can choose between gcc and the DEC compiler,
# gcc vs. >= 2.6.0 is better because of the global register variables.

SYSTEM	= ULTRIX

CC	= gcc -Wall
OPTIM	= -O2 -fomit-frame-pointer -DUSE_REGS
DEBUG	= -g -O

#CC	= cc -std1
#OPTIM	= -O2
#DEBUG	= -g

CL	= $(CC)
CPP	= $(CC) -E

STRIP	= -s
OPTIONS	= -D_BSD -DUSE_TERMCAP -DHAVE_SELECT
TERM_O	= termcap$o
SYS_O	= unix$o
LFLAGS	= 
LIBS	= -ltermlib -lm


