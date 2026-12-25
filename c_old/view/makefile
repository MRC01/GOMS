# FILE: makefile
#
# BUILDS THE 'view' PROGRAM

TARG = view

all: $(TARG)

include ../etc.mk

view: view.o ../graphics.o
	$(LD) view.o ../graphics.o $(shell sdl2-config --cflags --libs)
	strip view

view.o: view.c ../common.h ../graphics.h
	$(CC) view.c
