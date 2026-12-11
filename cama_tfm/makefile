#FILE: makefile
#

# LOAD GLOBAL G.O.M.S. MAKE MACROS

include ../etc.mk

# DEPENDENCIES

ALL: cama_tfm

cama_tfm: cama_tfm.o ../matrxfns.o
	$(LD) cama_tfm.o ../matrxfns.o -lm
	strip cama_tfm

cama_tfm.o: ../common.h ../matrxfns.h
	$(CC) cama_tfm.c -o cama_tfm.o
