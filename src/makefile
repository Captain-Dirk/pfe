#==============================================================================
# Makefile for the portable Forth environment written in C.
# If your make knows no conditionals, try the `fakemake' script!
# (duz 11Aug93)
#==============================================================================

#==============================================================================
# Select system:
#==============================================================================

  FINAL =	1		# remove comment after debugging

# comment out other systems than your's:
  LINUX =	1		# PC clone running dos/replace
# EMX =		1		# PC clone with Eberhard Mattes' EMX system
# AIX3 =	1		# IBM RS 6000 running AIX 3.2
# HPUX =	1		# HP 9000/730 running HP-UX
# APOLLO =	1		# Apollo 68k Domain-OS (bsd4.3)
# ULTRIX =	1		# ULTRIX 4.3.0 RISC
# IRIX =	1		# IRIX (SGI machines) 4.0.x
# SYSVR2 =	1
# ESIX386 =  	1               # ESIX System V/386 release 4.0 
# XNX386 = 	1		# SCO XENIX 386 with gcc 1.37
# ALPHA_OSF1 =	1		# contact me if you need that -duz

# USEGCC =	1		# use gcc alternatively
# USEGPP =	1		# use g++ (for Linux)

#
# Default settings for compiler and linker options,
# reasonable guesses on any U*IX system:
#
SYSTEM =	UNIX
NAME =		pfe
ifdef USEGCC
  CC =		gcc -pipe
  STRICT =	-Wall -ansi -pedantic
  OPTIMIZE =	-O6 -fomit-frame-pointer
  DEBUG =	-g -O
else
  CC =		cc
  OPTIMIZE = 	-O
  DEBUG =	-g
endif
STRICT =
STRIPPED =	-s
LIBS =		-lm -ltermcap
SYSTEM_O =	unix.o
TERM_SYS_O =	term-ux.o

#
# These defaults are changed below if neccessary:
#

ifdef LINUX
  SYSTEM =	LINUX
  ifdef USEGPP
    CC =	g++ -pipe -m486 -D_CPLUSPLUS_
    STRICT =	-Wall
  else
    CC =	gcc -pipe -m486
    STRICT =	-Wall -ansi -pedantic
  endif
  OPTIMIZE =	-O6 -fomit-frame-pointer
  DEBUG =	-g -O
  LIBS =	-lm -ltermcap -N
endif
ifdef EMX
.SUFFIXES:	.c .o .exe
.c.o:
	$(CC) $(CFLAGS) -c $< -o $@
  NAME =	pfe.exe
  SYSTEM =	EMX
  CC =		gcc -m486
  STRICT =	-Wall -ansi -pedantic
  OPTIMIZE =	-O6 -fomit-frame-pointer
  DEBUG =	-g -O
  LIBS =	-lm -lvideo
  TERM_SYS_O =	term-emx.o
endif
ifdef AIX3
  SYSTEM =	AIX3
# runs with gcc 2.3.3 ff as well as with the IBM compiler
# (the latter is faster).
  ifdef USEGCC
  else
    OPTIMIZE =	-O3
  endif
  LIBS =	-lm -lcurses
endif
ifdef HPUX
  SYSTEM =	HPUX
# on the HP-UX I have access to, `c89 -O' seems to be broken
# and gcc can't compile for debugging. Hence we use both alternatively:
  CC =		c89
  ifdef FINAL
    CC =	gcc -pipe
  endif
  OPTIMIZE =	-O2 -fomit-frame-pointer -Wall #-DGLOBREG
  LIBS =	-lm -lcurses
endif
ifdef APOLLO
  SYSTEM =	APOLLO
endif
ifdef ULTRIX
  SYSTEM =	ULTRIX
  CC =		gcc
  OPTIMIZE =	-O2 -fomit-frame-pointer
  STRICT =	-ansi -pedantic -Wall
endif
ifdef SYSVR2
  SYSTEM =	SYSVR2
  CC =		gcc
  LIBS =	-lm -lcurses
endif
ifdef ESIX386
  SYSTEM = 	ESIX386
  CC = 		cc  # gcc should work too, if you have it.
  LIBS = 	-lm -lcurses
endif
ifdef XNX386
  SYSTEM =	XNX386
  CC =		gcc
  OPTIMIZE =	-O
  LIBS =	-lm -ltinfo -lmalloc
endif
ifdef IRIX	# see INSTALL for caveats on IRIX 4.0.1
  SYSTEM =	IRIX
  LIBS =	-lm -lcurses
endif
ifdef ALPHA_OSF1 # not finished yet!
  SYSTEM =	ALPHA_OSF1
  CC =		gcc
  DEBUG =	-O # -g is not yet available in gcc 2.4.5 for ALPHA
  STRICT =	#-Wall -ansi -pedantic
endif

ifdef FINAL
  CFLAGS =	$(OPTIMIZE) $(STRICT) -D$(SYSTEM)
  LDFLAGS =	$(STRIPPED)
else
  CFLAGS =	$(DEBUG) $(STRICT) -DDEBUG -D$(SYSTEM)
  LDFLAGS =	$(DEBUG)
endif

#==============================================================================
# dependencies
#==============================================================================

OBJECTS =	core.o block.o double.o xception.o facility.o file.o \
		floating.o locals.o memory.o toolkit.o search.o string.o \
		forth-83.o lpf83.o misc.o debug.o $(SYSTEM_O) yours.o \
		dblsub.o support.o dictnry.o 4ed.o lined.o main.o \
		term.o $(TERM_SYS_O) syserr.o sysdep.o version.o

HEADERS =	forth.h const.h types.h macros.h preload.h support.h \
		compiler.h dblsub.h syserr.h term.h lined.h sysdep.h termcap.h

$(NAME):	$(OBJECTS)
		ifdef EMX
		  $(CC) $(LDFLAGS) -o $(NAME) '*.o' $(LIBS)
		else
		  $(CC) $(LDFLAGS) -o $(NAME) $(OBJECTS) $(LIBS)
		endif
		rm version.o

$(OBJECTS):	$(HEADERS)

clean: ;	rm -rf $(NAME) core *.o *~ #*#

testit:		$(NAME)
		( cd ..; src/$(NAME) testsuite; cd src )
