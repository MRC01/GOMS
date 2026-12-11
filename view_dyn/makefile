#FILE: makefile

# LOAD GLOBAL G.O.M.S. MAKE MACROS

include ../etc.mk

ALL: view_dyn

view_dyn: view_dyn.o ../matrxfns.o ../graphics.o
	$(LD) view_dyn.o ../matrxfns.o ../graphics.o $(shell sdl2-config --cflags --libs) -lm
	strip view_dyn

view_dyn.o: view_dyn.c ../common.h ../matrxfns.h ../graphics.h
	$(CC) view_dyn.c
