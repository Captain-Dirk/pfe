  LINUX =	1
# AIX3 =	1
# HPUX =	1

ifdef LINUX
  CC =		gcc
  CFLAGS =	-Wall -O2 -fomit-frame-pointer -ansi -pedantic
  LDFLAGS =	-s
  LIBS =	-lm -ltermcap -N
  SYSTEM =	LINUX
endif
ifdef AIX3
  CC =		cc
  CFLAGS =	-O
  LDFLAGS =	-s
  LIBS =	-lm -lcurses
  SYSTEM =	AIX3
endif
ifdef HPUX
  CC =		cc
  CFLAGS =	-O
  LDFLAGS =	-s
  LIBS =	-lm -lcurses
  SYSTEM =	HPUX
endif


EF =		core.o block.o double.o exception.o facility.o file.o \
		floating.o locals.o memory.o toolkit.o search.o string.o \
		forth-83.o misc.o support.o dblsub.o 4ed.o lined.o main.o

DRIVERS =	term.o syserr.o sysdep.o

HEADERS =	ef.h efconst.h eftypes.h efmacros.h efpreload.h \
		support.h dblsub.h syserr.h term.h lined.h sysdep.h termcap.h

ef:		$(EF) $(DRIVERS)
		$(CC) $(LDFLAGS) -o ef $(EF) $(DRIVERS) $(LIBS)

test:		ef
		ef test.4

.c.o:
		$(CC) -c $(CFLAGS) -D$(SYSTEM) $<

$(EF):		$(HEADERS)
$(DRIVERS):	$(HEADERS)
ef.h:		efconst.h eftypes.h efmacros.h efpreload.h

clean: ;	rm -rf $(EF) $(DRIVERS) ef core #*#
