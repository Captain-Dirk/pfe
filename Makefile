# $Id: Makefile,v 1.1.1.1 1997/01/19 20:28:42 duz Exp $
#==============================================================================
# Makefile for the portable Forth environment written in C.
# (duz 11Aug93)
#==============================================================================

VERSION =	0
RELEASE =	9
PATCH =		15
SUBDIR =	pfe-$(VERSION).$(RELEASE).$(PATCH)
ZIPDIR =	pfe-$(VERSION)-$(RELEASE).$(PATCH)
ZIPNAME =	pfe$(VERSION)$(RELEASE)$(PATCH)
DATE =		`date +%d-%B-%y`
NAME =		pfe

MAKE =		make

OTHER =		IAFA.PKG	\
		README		\
		INSTALL		\
		TUNING		\
		CHANGES		\
		TODO		\
		COPYING.LIB	\
		LiesMich	\
		np		\
		doc		\
		help		\
		demo		\
		lib		\
		test		\
		etc		\
		benchm.res	\
		mkbins.cmd

pfe:
		cd src; make

clean:
		rm -rf pfe*
		- cd src; make -k veryclean

pack:		pack_bin

pack_bin:	pack_src
		rm -rf $(SUBDIR)/*
		tar cf - bin | ( cd $(SUBDIR); tar xf - )
		tar cf - $(SUBDIR) | gzip -9 > $(SUBDIR).bin.tar.gz
		zip -ro9 $(ZIPNAME)b.zip $(SUBDIR)

pack_src:	clean
		mkdir $(SUBDIR)
		tar cf - $(OTHER) | ( cd $(SUBDIR); tar xf - )
		mkdir $(SUBDIR)/src
		cp -rp src/*.sh src/config $(SUBDIR)/src
		for i in src/*.h src/*.c ; \
		do \
			cat trallala $$i | \
			sed "s/X\.X\.Xx/$(VERSION).$(RELEASE).$(PATCH)/" | \
			sed "s/DD-Mon-YY/$(DATE)/" > $(SUBDIR)/$$i ; \
		done
		tar cf - $(SUBDIR) | gzip -9 > $(SUBDIR).tar.gz
		mv $(SUBDIR) $(ZIPDIR)
		zip -ro9 $(ZIPNAME).zip $(ZIPDIR)
		mv $(ZIPDIR) $(SUBDIR)

dist:		pack_src
		cd $(SUBDIR)/src; \
		sh config.sh; \
		echo "$(MAKE) install" | su; \
		$(MAKE) testit; \
		cd ..
