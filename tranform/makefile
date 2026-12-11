# FILE: makefile
#
# BUILDS THE 'tranform' PROGRAM

# GLOBAL MACROS

include ../etc.mk

# DEPENDENCIES

ALL: tranform

tranform: tranform.o ../matrxfns.o
	$(LD) tranform.o ../matrxfns.o -lm
	strip tranform

tranform.o: tranform.c
	$(CC) tranform.c
