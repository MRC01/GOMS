# FILE: makefile
#
# BUILDS THE 'purge' PROGRAM

# GLOBAL MACROS

include ../etc.mk

# DEPENDENCIES

ALL: purge

purge: purge.o ../matrxfns.o
	$(LD) purge.o ../matrxfns.o -lm
	strip purge

purge.o: purge.c ../common.h ../matrxfns.h
	$(CC) purge.c

