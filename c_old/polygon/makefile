# FILE: makefile
#
# BUILDS THE 'polygon' PROGRAM

TARG = polygon

all: $(TARG)

include ../etc.mk

polygon: polygon.o
	$(LD) polygon.o
	strip polygon

polygon.o: polygon.c
	$(CC) polygon.c
