#
# NeXTstep/options.mk --- Part of Makefile for PFE, compiler options for NeXT
#

PREFIX	= '"/usr/local"'

# cc on NeXTstep is actually a sort of gcc 2.2
# Global register variables don't work with that. So if you install a newer
# version of gcc you're better off.

CC	= cc -posix -Wall
OPTIM	= -O2 -fomit-frame-pointer
DEBUG	= -g -O

#CC	= gcc -Wall
#OPTIM	= -O2 -fomit-frame-pointer -DUSE_REGS
#DEBUG	= -g -O

CL	= $(CC) -v
CPP	= $(CC) -E

STRIP	= -s
OPTIONS	= -DUSE_TERMCAP# -D_BSD
TERM_O	= termcap$o
SYS_O	= unix$o
LFLAGS	= 
LIBS	= -ltermlib -lm -lsys_s -lNeXT_s


