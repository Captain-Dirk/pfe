RCSID="$Id: makefile,v 1.1.1.1 1997/01/19 20:28:44 duz Exp $"

SOURCES= meta6301.pfe core6301.pfe tune.pfe a6301.pfe sys6301.pfe res6301.pfe \
	init6301.pfe voc6301.pfe ser6301.pfe deb6301.pfe

RCSFILES= RCS/*,v

all:	f6301.bin

f6301.bin:	$(SOURCES)
	meta6301.pfe 

dis6301:	dis6301.c
	gcc -O2 -Wall -o dis6301 dis6301.c

clean:
	rm f6301.bin f6301.sym *.o dis6301









