# FILE: makefile
#
# BUILDS THE 'remhid' PROGRAM

# GLOBAL MACROS

include ../etc.mk

# DEPENDENCIES

ALL: remhid

remhid: remhid.o ../matrxfns.o ../edgelist.o ../graphics.o
	$(LD) remhid.o ../matrxfns.o ../edgelist.o ../graphics.o -lm $(shell sdl2-config --cflags --libs)
	strip remhid

remhid.o: remhid.c ../common.h ../matrxfns.h ../edgelist.h ../graphics.h
	$(CC) remhid.c

