#
# Makefile for pfe/doc.
#
# $Id: Makefile,v 1.1.1.1 1997/01/19 20:28:43 duz Exp $

TEXI =	arithmetic.texi		\
	blocks.texi		\
	compiling.texi		\
	concept-idx.texi	\
	debugging.texi		\
	dictionary.texi		\
	display.texi		\
	doc-req.texi		\
	files.texi		\
	forth-idx.texi		\
	pfe.texi		\
	stacks.texi		\
	strings.texi		\
	talk.texi		\
	variables-idx.texi	\
	variables.texi

all:	info dvi

dvi:	$(TEXI)
	texi2dvi pfe.texi

info:	$(TEXI)
	makeinfo pfe.texi

clean:
	rm -f pfe *.info *.dvi *.log *.aux *.toc *.?? *.??s
