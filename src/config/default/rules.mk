#
# default/rules.mk ---	Part of Makefile for PFE, additional rules.
#
# $Id: rules.mk,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $

.SUFFIXES:	$c $i $s $o $e

$c$s:
		$(CC) $(CFLAGS) -S $<

$c$i:
		$(CPP) $(CFLAGS) $< > $*.i

$c$e:
		$(CC) $(CFLAGS) $< $(LDFLAGS) $(LIBS) -o $@


