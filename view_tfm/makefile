#FILE: makefile
#

# LOAD GLOBAL G.O.M.S. MAKE MACROS

include ../etc.mk

ALL: view_tfm

view_tfm: view_tfm.o ../matrxfns.o
	$(LD) view_tfm.o ../matrxfns.o -lm
	strip view_tfm

view_tfm.o: view_tfm.c ../common.h ../matrxfns.h
	$(CC) view_tfm.c

