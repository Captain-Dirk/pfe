#
# makefile ---	builds forth online help utilities.
#		Please change options for your system.
#


#
# How to install online help for usage with pfe:
# Run `make install' as root. Provided that you've set the HELPDIR
# both in `src/options.h' and in this makefile to the same existing
# directory, this should be all.
# If you prefer to do it by hand:
#
#   copy *.hlp and helpindex to the help directory
#   change to the help directory and run
#
#	helpindex -o index `pwd`/*.hlp
#
# This creates a file index which is the key to all help files.
# It's used both by the showhelp utility and by pfe.
#


#
# Destination directory for executables and help files.
# Must be the same as defined in `src/options.h':
#
HELPDIR =	/usr/local/lib/pfe/help

#
# The compiler to use:
#
CC = gcc

#
# Compiler and linker options,
# swap these two sets of options to get debuggable executables:
#
OPTIMIZE =	-g -Wall -ansi -pedantic
LDFLAGS =	-g

OPTIMIZE =	-O2 -fomit-frame-pointer -Wall -ansi -pedantic
LDFLAGS =	-s -N

#
# Dependencies, probably not neccessary to change below.
#
OPTIONS =	-DSTANDALONE

CFLAGS =	$(OPTIONS) $(OPTIMIZE)

OBJECTS =	showhelp.o helpindex.o helpsubr.o

all:		showhelp helpindex

helpindex:	helpindex.o helpsubr.o
		$(CC) $(LDFLAGS) helpindex.o helpsubr.o -o helpindex

showhelp:	showhelp.o helpsubr.o
		$(CC) $(LDFLAGS) showhelp.o helpsubr.o -o showhelp

install:	all *.hlp
		(						\
		  [ -d $(HELPDIR) ] || mkdir $(HELPDIR);	\
		  cp helpindex showhelp *.hlp $(HELPDIR);	\
		  cd $(HELPDIR);				\
		  helpindex -o index `pwd`/*.hlp;		\
		)

$(OBJECTS):	help.h

clean:	;	rm -f *.o core showhelp helpindex index
new:		clean all
