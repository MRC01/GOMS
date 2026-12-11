# FILE: makefile
#
# GENERATES THE 'clip' EXECUTABLE

# GLOBAL MACROS

include ../etc.mk

# DEPENDENCIES

ALL: clip

clip: clip.o ../matrxfns.o ../ptlist.o
	$(LD) clip.o ../matrxfns.o ../ptlist.o -lm
	strip clip

clip.o: clip.c ../common.h ../matrxfns.h ../ptlist.h
	$(CC) clip.c
