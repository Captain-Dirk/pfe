#
# default/rules.mk ---	Part of Makefile for PFE, additional rules.
#

.SUFFIXES:	$c $i $s $o $e

$c$s:
		$(CC) $(CFLAGS) -S $<

$c$i:
		$(CPP) $(CFLAGS) $< > $*.i

$c$e:
		$(CC) $(CFLAGS) $< $(LDFLAGS) $(LIBS) -o $@


