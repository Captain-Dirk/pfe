#
# WC-OS2V2/rules.mk ---	Part of Makefile for PFE, rules to build with Watcom C
#
# $Id: rules.mk,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $

.SUFFIXES:	$c $i $s $o $e

%$o : %$c
		$(CC) $(CFLAGS) $< /fo=$@

%$i : %$c
		$(CPP) $(CFLAGS) $< > $*.i

%$e : %$o
		$(LD) $(LFLAGS) $< $(LIBS) /fe=$@

%$e : %$c
		$(CL) $(CFLAGS) $(LDFLAGS) $< $(LIBS) /fe=$@


