#==============================================================================
# Makefile for the portable Forth environment written in C.
# If your make knows no conditionals, try the `fakemake' script!
# (duz 11Aug93)
#==============================================================================

VERSION =	0.8.7
DATE =		16-Sep-93
NAME =		pfe

#==============================================================================
# Select system:
#==============================================================================

  FINAL =	1		# remove comment after debugging

# comment out other systems than your's:
  LINUX =	1		# PC clone running dos/replace
# AIX3 =	1		# IBM RS 6000 running AIX 3.x
# HPUX =	1		# HP 9000/730 running HP-UX
# IRIX =	1		# IRIX (SGI machines) 4.0.x
# ALPHA_OSF1 =	1		# a new BIG machine
# SYSVR2 =	1
# AIX12 =	1		# IBM PS/2 Model 70 running AIX 1.2
# XNX386 = 	1		# SCO XENIX 386 with gcc 1.37

# USEGPP =	1		# use g++ (for Linux and AIX)


ifdef LINUX
  SYSTEM =	LINUX
  ifdef USEGPP
    CC =	g++ -pipe -m486
    STRICT =	-Wall
  else
    CC =	gcc -pipe -m486
    STRICT =	-ansi -pedantic -Wall -Wstrict-prototypes
  endif
  OPTIMIZE =	-O6 -fomit-frame-pointer
  DEBUG =	-g -O
  STRIPPED =	-s
  LIBS =	-lm -ltermcap -N
endif
ifdef AIX3
  SYSTEM =	AIX3
  ifdef USEGPP
    CC =	g++ -pipe
    STRICT =	-Wall
    OPTIMIZE =	-O2 -fomit-frame-pointer
  else
    CC =	cc
    OPTIMIZE =	-O
  endif
  DEBUG =	-g
  STRICT =
  STRIPPED =	-s
  LIBS =	-lm -lcurses
endif
ifdef AIX12
  SYSTEM =	AIX12
  CC =		gcc
  OPTIMIZE = 	-O2 -fomit-frame-pointer
  DEBUG =	-g -O
  STRICT =
  STRIPPED =	-s
  LIBS =	-lm -lcurses
endif
ifdef HPUX	# currently has problems, see INSTALL
  SYSTEM =	HPUX
  CC =		gcc
  OPTIMIZE =	-O2 -fomit-frame-pointer
  DEBUG =	-g -O
  STRICT =	-ansi -pedantic
  STRIPPED =	-s
  LIBS =	-lm -lcurses
endif
ifdef ALPHA_OSF1 # not finished yet!
  SYSTEM =	ALPHA_OSF1
  CC =		cc
  OPTIMIZE =	-O
  DEBUG =	-O # -g is not yet available in gcc 2.4.5 for ALPHA
  STRICT =	#-Wall -ansi -pedantic
  STRIPPED =	-s
  LIBS =	-lm -ltermcap
endif
ifdef SYSVR2
  SYSTEM =	SYSVR2
  CC =		gcc
  OPTIMIZE = 	-O
  DEBUG =	-g
  STRICT =
  STRIPPED =	-s
  LIBS =	-lm -lcurses
endif
ifdef XNX386
  SYSTEM =	XNX386
  CC =		gcc
  OPTIMIZE =	-O
  DEBUG =	-g
  STRICT =
  STRIPPED =
  LIBS =	-lm -ltinfo -lmalloc
endif
ifdef IRIX	# see INSTALL for caveats on IRIX 4.0.1
  SYSTEM =	IRIX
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
		forth-83.o lpf83.o misc.o debug.o dblsub.o support.o \
		4ed.o lined.o main.o term.o syserr.o sysdep.o

HEADERS =	forth.h const.h types.h macros.h preload.h support.h \
		compiler.h dblsub.h syserr.h term.h lined.h sysdep.h termcap.h

OTHER =		COPYING.LIB README INSTALL CHANGES TODO LIES.MICH pfe.1 \
		library.4 test.4 test benchmark.blk fakemake Makefile.dist

$(NAME):	$(OBJECTS)
		$(CC) $(LDFLAGS) -o $(NAME) $(OBJECTS) $(LIBS)

$(OBJECTS):	$(HEADERS)

clean: ;	rm -rf $(OBJECTS) $(NAME) core $(NAME)-?.?.?* #*#

testit:		$(NAME)
		$(NAME) test.4
