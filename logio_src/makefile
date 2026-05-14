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

#-----------------------------------------------------------------------
# This is the (hopefully) site independant part of the liblogio.a makefile.
# The site-specific part should be appended to this makefile and named
# Makefile by the configure script also present in this directory. You
# should not have to modify this file - changes should only be made to
# the configure script.
# The configure script must define CC, CFLAGS, INCDIR, LIBDIR, HELPDIR,
# RANLIB.
#-----------------------------------------------------------------------
# Description: Makefile for the log I/O library.
#
# Martin Shepherd  (mcs@phobos.caltech.edu)
#-----------------------------------------------------------------------

# Compile time C compiler flags.

CFLAGC = -c $(CFLAGS) -I$(INCDIR)

# This tells make how to compile a C file - don't touch.

.c.o:
	$(CC) $(CFLAGC) $<

# List logio object files.

LOGIO_OBS = logio.o print.o

# The library name.

LIBLOGIO = $(LIBDIR)/liblogio.a

#-----------------------------------------------------------------------

default: $(LIBLOGIO) install-header

$(LIBLOGIO): $(LOGIO_OBS)
	ar ru $(LIBLOGIO) $(LOGIO_OBS)
	$(RANLIB) $(LIBLOGIO)

install-header:	$(INCDIR)/logio.h

$(INCDIR)/logio.h: logio.h
	cp logio.h $(INCDIR)/logio.h
	chmod ugo+r $(INCDIR)/logio.h

#-----------------------------------------------------------------------
# list object file dependancies

logio.o: logio.h $(INCDIR)/scrfil.h

print.o: logio.h
