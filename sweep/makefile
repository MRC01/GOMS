# FILE: makefile
#
# BUILDS THE 'sweep' PROGRAM

# GLOBAL MACROS

include ../etc.mk

# DEPENDENCIES

ALL: sweep

sweep: sweep.o
	$(LD) sweep.o ../matrxfns.o ../ptstack.o ../ptlist.o -lm
	strip sweep

sweep.o: sweep.c ../common.h ../matrxfns.h ../ptstack.h ../ptlist.h
	$(CC) sweep.c

