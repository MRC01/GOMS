# FILE: makefile
#
# BUILDS THE 'create' PROGRAM

# GLOBAL MACROS

include ../etc.mk

# DEPENDENCIES

ALL: create

create: create.o ../matrxfns.o
	$(LD) create.o ../matrxfns.o -lm
	strip create

create.o: create.c
	$(CC) create.c

