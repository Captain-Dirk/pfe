#
# default/basics.mk ---	Part of makefile for pfe, some basic variables.
#
# $Id: basics.mk,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $

c	= .c
i	= .i
s	= .s
o	= .o
e	=

nothing	=
eo	= -o $(nothing)
oo	= -o $(nothing)
d	= -D
x	= /

RM	= rm -f
CP	= cp -p
MV	= mv
MD	= mkdir -p

TRASH	= core *.core a.out *.bak *~


