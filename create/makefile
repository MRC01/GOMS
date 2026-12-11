# FILE: makefile
#
# BUILDS THE 'create' PROGRAM

TARG = create

all: $(TARG)

include ../etc.mk

create: create.o ../matrxfns.o
	$(LD) create.o ../matrxfns.o -lm
	strip create

create.o: create.c
	$(CC) create.c
