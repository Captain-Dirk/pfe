#
# EMX/basics.mk ---	Part of Makefile for PFE, defines variables for EMX.
#
# $Id: basics.mk,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $

c	= .c
i	= .i
s	= .s
o	= .o
e	= .exe

nothing	=
oo	= -o $(nothing)
eo	= -o $(nothing)
d	= -D
x	= \\

RM	= rm -f
CP	= copy
MV	= move
MD	= mkdir

TRASH	= core *.bak *~ \#*\#


