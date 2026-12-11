# FILE: makefile
#
# BUILDS THE 'remhid' PROGRAM

TARG = remhid

all: $(TARG)

include ../etc.mk

remhid: remhid.o ../matrxfns.o ../edgelist.o ../graphics.o
	$(LD) remhid.o ../matrxfns.o ../edgelist.o ../graphics.o -lm $(shell sdl2-config --cflags --libs)
	strip remhid

remhid.o: remhid.c ../common.h ../matrxfns.h ../edgelist.h ../graphics.h
	$(CC) remhid.c
