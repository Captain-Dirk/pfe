#
# WC-OS2V2/rules.mk ---	Part of Makefile for PFE, rules to build with Watcom C
#

.SUFFIXES:	$c $i $s $o $e

%$o : %$c
		$(CC) $(CFLAGS) $< /fo=$@

%$i : %$c
		$(CPP) $(CFLAGS) $< > $*.i

%$e : %$o
		$(LD) $(LFLAGS) $< $(LIBS) /fe=$@

%$e : %$c
		$(CL) $(CFLAGS) $(LDFLAGS) $< $(LIBS) /fe=$@


