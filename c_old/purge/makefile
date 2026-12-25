# FILE: makefile
#
# BUILDS THE 'purge' PROGRAM

TARG = purge

all: $(TARG)

include ../etc.mk

purge: purge.o ../matrxfns.o
	$(LD) purge.o ../matrxfns.o -lm
	strip purge

purge.o: purge.c ../common.h ../matrxfns.h
	$(CC) purge.c
