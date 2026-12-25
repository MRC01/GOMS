# FILE: makefile
#
# BUILDS THE 'clip' PROGRAM

TARG = clip

all: $(TARG)

include ../etc.mk

clip: clip.o ../matrxfns.o ../ptlist.o
	$(LD) clip.o ../matrxfns.o ../ptlist.o -lm
	strip clip

clip.o: clip.c ../common.h ../matrxfns.h ../ptlist.h
	$(CC) clip.c
