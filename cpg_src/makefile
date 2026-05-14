# Copyright (c) 1993 by the California Institute of Technology.

# ANSI-C compiler.

CC = gcc

# ANSI-C run-time library

CCLIB = /usr/lib/gcc/x86_64-linux-gnu/13/libgcc.a

# FORTRAN compiler.

FC = f77

# C and FORTRAN compilation flags.

CFLAGS = $(OPT) -Dia64 -O3 -msse -msse2 -msse3 -march=native -mtune=native -ftree-vectorize -ftree-vectorizer-verbose=2 -fopenmp
FFLAGS = -O

# Directory for executables.

BINDIR = /home/main/Research/difmap_test/difmap-plus-plus

# Directory for includes.

INCDIR = /home/main/Research/difmap_test/difmap-plus-plus/include

# Directory for libraries.

LIBDIR = /home/main/Research/difmap_test/difmap-plus-plus/lib

# Directory of help files.

HELPDIR = /home/main/Research/difmap_test/difmap-plus-plus/help

# Directory in which the PGPLOT library can be found.

PGPLOT_LIB = -lpgplot -lX11

FFTW_LIB = -lfftw3f -lfftw3f_threads -lgomp

# Use the tecla keyboard input library?

USE_TECLA = 1
TECLA_LIB = -ltecla -lncurses
TECLA_DEPEND = /home/main/Research/difmap_test/difmap-plus-plus/lib/libtecla.a /home/main/Research/difmap_test/difmap-plus-plus/include/libtecla.h

# Loader flags.

LDFLAGS = 

# Symbolic link creation.

LN = ln -s

# The way to invoke ranlib.

RANLIB = ranlib

# The default pager.

PAGER = more

# The flags used by cpg_src/pgbind.

PGBIND_FLAGS = bsd

# List cpgplot object files.

CPGPLOT_OBS=cpgarro.o cpgask.o cpgband.o cpgbbuf.o cpgbeg.o cpgbin.o cpgbox.o cpgcirc.o cpgclos.o cpgconb.o cpgconl.o cpgcons.o cpgcont.o cpgctab.o cpgcurs.o cpgdraw.o cpgebuf.o cpgend.o cpgenv.o cpgeras.o cpgerrb.o cpgerrx.o cpgerry.o cpgetxt.o cpggray.o cpghi2d.o cpghist.o cpgiden.o cpgimag.o cpglab.o cpglcur.o cpgldev.o cpglen.o cpgline.o cpgmove.o cpgmtxt.o cpgncur.o cpgnumb.o cpgolin.o cpgopen.o cpgpage.o cpgpanl.o cpgpap.o cpgpixl.o cpgpnts.o cpgpoly.o cpgpt.o cpgptxt.o cpgqah.o cpgqcf.o cpgqch.o cpgqci.o cpgqcir.o cpgqcol.o cpgqcr.o cpgqcs.o cpgqfs.o cpgqhs.o cpgqid.o cpgqinf.o cpgqitf.o cpgqls.o cpgqlw.o cpgqpos.o cpgqtbg.o cpgqtxt.o cpgqvp.o cpgqvsz.o cpgqwin.o cpgrect.o cpgrnd.o cpgrnge.o cpgsah.o cpgsave.o cpgunsa.o cpgscf.o cpgsch.o cpgsci.o cpgscir.o cpgscr.o cpgscrn.o cpgsfs.o cpgshls.o cpgshs.o cpgsitf.o cpgslct.o cpgsls.o cpgslw.o cpgstbg.o cpgsubp.o cpgsvp.o cpgswin.o cpgtbox.o cpgtext.o cpgupdt.o cpgvect.o cpgvsiz.o cpgvstd.o cpgwedg.o cpgwnad.o

# List cpgplot source files.

CPGPLOT_SRC=cpgarro.c cpgask.c cpgband.c cpgbbuf.c cpgbeg.c cpgbin.c cpgbox.c cpgcirc.c cpgclos.c cpgconb.c cpgconl.c cpgcons.c cpgcont.c cpgctab.c cpgcurs.c cpgdraw.c cpgebuf.c cpgend.c cpgenv.c cpgeras.c cpgerrb.c cpgerrx.c cpgerry.c cpgetxt.c cpggray.c cpghi2d.c cpghist.c cpgiden.c cpgimag.c cpglab.c cpglcur.c cpgldev.c cpglen.c cpgline.c cpgmove.c cpgmtxt.c cpgncur.c cpgnumb.c cpgolin.c cpgopen.c cpgpage.c cpgpanl.c cpgpap.c cpgpixl.c cpgpnts.c cpgpoly.c cpgpt.c cpgptxt.c cpgqah.c cpgqcf.c cpgqch.c cpgqci.c cpgqcir.c cpgqcol.c cpgqcr.c cpgqcs.c cpgqfs.c cpgqhs.c cpgqid.c cpgqinf.c cpgqitf.c cpgqls.c cpgqlw.c cpgqpos.c cpgqtbg.c cpgqtxt.c cpgqvp.c cpgqvsz.c cpgqwin.c cpgrect.c cpgrnd.c cpgrnge.c cpgsah.c cpgsave.c cpgunsa.c cpgscf.c cpgsch.c cpgsci.c cpgscir.c cpgscr.c cpgscrn.c cpgsfs.c cpgshls.c cpgshs.c cpgsitf.c cpgslct.c cpgsls.c cpgslw.c cpgstbg.c cpgsubp.c cpgsvp.c cpgswin.c cpgtbox.c cpgtext.c cpgupdt.c cpgvect.c cpgvsiz.c cpgvstd.c cpgwedg.c cpgwnad.c

#-----------------------------------------------------------------------
# This is the (hopefully) site independant part of the libcpgplot.a makefile.
# The site-specific part should be appended to this makefile and named
# Makefile by the configure script. You should not have to modify this
# file - changes should only be made to the configure script.
# The configure script must define CC, CFLAGS, INCDIR, LIBDIR, HELPDIR,
# RANLIB, PGBIND_FLAGS.
#-----------------------------------------------------------------------
# Description: Makefile for the record I/O interface library.
#
# Martin Shepherd  (mcs@phobos.caltech.edu)
#-----------------------------------------------------------------------

# Compile time C compiler flags.

CFLAGC = -c $(CFLAGS) -I$(INCDIR)

# This tells make how to compile a C file - don't touch.

.c.o:
	$(CC) $(CFLAGC) $<

# The library name.

LIBCPGPLOT = $(LIBDIR)/libcpgplot.a

#-----------------------------------------------------------------------

default: pgbind $(LIBCPGPLOT) $(INCDIR)/cpgplot.h

pgbind: pgbind.c
	$(CC) $(CFLAGS) -I$(INCDIR) -o pgbind pgbind.c

$(LIBCPGPLOT): $(CPGPLOT_OBS)
	ar ru $(LIBCPGPLOT) $(CPGPLOT_OBS)
	$(RANLIB) $(LIBCPGPLOT)

$(INCDIR)/cpgplot.h: cpgplot.h
	cp cpgplot.h $(INCDIR)/cpgplot.h
	chmod ugo+r $(INCDIR)/cpgplot.h

#-----------------------------------------------------------------------
# list object file dependencies

$(CPGPLOT_OBS): cpgplot.h
	./pgbind $(PGBIND_FLAGS) -w prototypes
	$(CC) $(CFLAGC) $(CPGPLOT_SRC)
	rm -f $(CPGPLOT_SRC)

cpgplot.h: makefile.lis pgbind
	./pgbind $(PGBIND_FLAGS) -h prototypes


