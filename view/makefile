# FILE: makefile
#
# BUILDS THE 'view' PROGRAM

# GLOBAL MACROS

include ../etc.mk

# LOCAL MACROS

# DEPENDENCIES

ALL: view

view: view.o ../graphics.o
	$(LD) view.o ../graphics.o $(shell sdl2-config --cflags --libs)
	strip view

view.o: view.c ../common.h ../graphics.h
	$(CC) view.c
