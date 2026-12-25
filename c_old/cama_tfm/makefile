# FILE: makefile
#
# BUILDS THE 'cama_tfm' PROGRAM

TARG = cama_tfm

all: $(TARG)

include ../etc.mk

cama_tfm: cama_tfm.o ../matrxfns.o
	$(LD) cama_tfm.o ../matrxfns.o -lm
	strip cama_tfm

cama_tfm.o: ../common.h ../matrxfns.h
	$(CC) cama_tfm.c -o cama_tfm.o
