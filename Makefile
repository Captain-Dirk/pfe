#==============================================================================
# Makefile for the portable Forth environment written in C.
# (duz 11Aug93)
#==============================================================================

  NAME =	pfe#		# name of executable

  FINAL =	1		# remove comment after debugging

# LINUX =	1		# comment out other systems than your's
  AIX3 =	1
# HPUX =	1
# SYSVR2 =	1
# XNX386 = 	1		# SCO XENIX 386 with gcc 1.37


# If your make knows no conditionals, just kill inappropriate lines!

ifdef LINUX
  SYSTEM =	LINUX
  CC =		gcc -pipe
  OPTIMIZE =	-O2 -fomit-frame-pointer
  DEBUG =	-g -O
  STRICT =	-ansi -pedantic -Wall
  STRIPPED =	-s
  LIBS =	-lm -ltermcap -N
endif
ifdef AIX3
  SYSTEM =	AIX3
  CC =		cc
  OPTIMIZE =	-O
  DEBUG =	-g
  STRICT =
  STRIPPED =	-s
  LIBS =	-lm -lcurses
endif
ifdef SYSVR2
  SYSTEM =	SYSVR2
  CC =		gcc
  OPTIMIZE = 	-O
  DEBUG =	-g
  STRICT =	
  STRIPPED =
  LIBS =	-lm -lcurses
endif
ifdef HPUX
  SYSTEM =	HPUX
  CC =		c89
  OPTIMIZE =	+O3
  DEBUG =	-g
  STRICT =
  STRIPPED =	-s
  LIBS =	-lm -lcurses
endif

ifdef FINAL
  CFLAGS =	$(STRICT) $(OPTIMIZE) -D$(SYSTEM)
  LDFLAGS =	$(STRIPPED)
else
  CFLAGS =	$(STRICT) $(DEBUG) -DDEBUG -D$(SYSTEM)
  LDFLAGS =	$(DEBUG)
endif

#==============================================================================
# dependencies
#==============================================================================

OBJECTS =	core.o block.o double.o exception.o facility.o file.o \
		floating.o locals.o memory.o toolkit.o search.o string.o \
		forth-83.o misc.o dblsub.o support.o 4ed.o lined.o main.o \
		term.o syserr.o sysdep.o

HEADERS =	forth.h const.h types.h macros.h preload.h \
		support.h dblsub.h syserr.h term.h lined.h sysdep.h termcap.h

OTHER =		COPYING.LIB README INSTALL CHANGES TODO LIES.MICH \
		test.4 test sieve.blk fakemake Makefile.dist

UTILS =		trallala finish 

SUBDIR =	$(NAME)-$(VERSION)

$(NAME):	$(OBJECTS)
		$(CC) $(LDFLAGS) -o $(NAME) $(OBJECTS) $(LIBS)

$(OBJECTS):	$(HEADERS)

clean: ;	rm -rf $(OBJECTS) $(NAME) core $(NAME)-?.?.?* #*#

testit:		$(NAME)
		$(NAME) test.4
