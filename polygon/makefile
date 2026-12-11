# FILE: makefile
#
# BUILDS THE 'polygon' PROGRAM

# GLOBAL MACROS

include ../etc.mk

# DEPENDENCIES

ALL: polygon

polygon: polygon.o
	$(LD) polygon.o
	strip polygon

polygon.o: polygon.c
	$(CC) polygon.c
