#
# AIX3/options.mk ---	Part of Makefile for PFE, compiler options for AIX 3.x
#

# You can use gcc or the IBM xlc compiler.
# The IBM compiler has problems with function pointers sometimes. The critical
# sections are #ifdef'd in the source. These workarounds cause some harmless
# warnings.
# No problem with gcc which is faster anyway due to the global register
# variables.

PREFIX	= '"/usr/local"'

SYSTEM	= AIX3

CC	= gcc -pipe -Wall
OPTIM	= -O2 -fomit-frame-pointer -DUSE_REGS
DEBUG	= -g -O

#CC	= cc
#OPTIM	= -O3
#DEBUG	= -g

CL	= $(CC)
CPP	= $(CC) -E

OPTIONS	= -DUSE_TERMCAP
STRIP	= -s
TERM_O	= termcap$o
SYS_O	= unix$o
LFLAGS	= 
LIBS	= -lcurses -lm


