CC =		gcc -O

SYSTEM =	LINUX#AIX3	see missing.h for possible values

LIBS =		-lm -ltermcap

EF =		core.o block.o double.o exception.o facility.o file.o \
		floating.o locals.o memory.o toolkit.o search.o string.o \
		misc.o support.o 4ed.o lined.o main.o

DRIVERS =	dblsub.o term.o syserr.o

HEADERS =	ef.h efconst.h eftypes.h efmacros.h efpreload.h \
		support.h dblsub.h syserr.h term.h lined.h missing.h

ef:		$(EF) $(DRIVERS)
		$(CC) $(LDFLAGS) -o ef $(EF) $(DRIVERS) $(LIBS)

test:		ef
		ef test.4

.c.o:
		$(CC) -c $(CFLAGS) -D$(SYSTEM) -DPEDANTIC $<

$(EF):		ef.h support.h dblsub.h term.h
$(DRIVERS):	dblsub.h term.h
ef.h:		efconst.h eftypes.h efmacros.h efpreload.h

clean: ;	rm -rf $(EF) $(DRIVERS) ef core #*#
