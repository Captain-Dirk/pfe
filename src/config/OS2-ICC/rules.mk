#
# OS2-ICC/rules.mk ---	Part of Makefile for PFE, rules to build
#			with IBM C Set/2 on OS/2
#
# $Id: rules.mk,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $

.SUFFIXES:	$c $i $s $o $e

%$o : %$c
		$(CC) $(CFLAGS) /c /fo$@ $<

%$i : %$c
		$(CC) $(CFLAGS) /P $<

%$s : %$c
		$(CC) $(CFLAGS) /c /Fa $<

%$e : %$o
		$(LD) $(LFLAGS) $(LIBS) /fe$@ $<

%$e : %$c
		$(CL) $(CFLAGS) $(LDFLAGS) $(LIBS) /fe$@ $<


