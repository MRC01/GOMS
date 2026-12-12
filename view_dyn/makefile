# FILE: makefile
#
# BUILDS THE 'view_dyn' PROGRAM

TARG = view_dyn

all: $(TARG)

include ../etc.mk

view_dyn: view_dyn.o ../matrxfns.o ../graphics.o ../polylist.o ../ptlist.o
	$(LD) view_dyn.o ../matrxfns.o ../graphics.o ../polylist.o ../ptlist.o $(shell sdl2-config --cflags --libs) -lm
	strip view_dyn

view_dyn.o: view_dyn.c ../common.h ../matrxfns.h ../graphics.h ../polylist.h ../ptlist.h
	$(CC) view_dyn.c
