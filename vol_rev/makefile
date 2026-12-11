# FILE: makefile
#
# BUILDS THE 'vol_rev' PROGRAM

# GLOBAL MACROS

include ../etc.mk

# DEPENDENCIES

ALL: vol_rev

vol_rev: vol_rev.o ../ptlist.o ../matrxfns.o
	$(LD) vol_rev.o ../ptlist.o ../matrxfns.o -lm
	strip vol_rev

vol_rev.o: vol_rev.c ../common.h ../ptlist.h ../matrxfns.h
	$(CC) vol_rev.c

