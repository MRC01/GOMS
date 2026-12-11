# FILE: makefile
#
# BUILDS THE 'view_tfm' PROGRAM

TARG = view_tfm

all: $(TARG)

include ../etc.mk

view_tfm: view_tfm.o ../matrxfns.o
	$(LD) view_tfm.o ../matrxfns.o -lm
	strip view_tfm

view_tfm.o: view_tfm.c ../common.h ../matrxfns.h
	$(CC) view_tfm.c
