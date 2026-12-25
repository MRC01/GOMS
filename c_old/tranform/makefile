# FILE: makefile
#
# BUILDS THE 'tranform' PROGRAM

TARG = tranform

all: $(TARG)

include ../etc.mk

tranform: tranform.o ../matrxfns.o
	$(LD) tranform.o ../matrxfns.o -lm
	strip tranform

tranform.o: tranform.c
	$(CC) tranform.c
