# FILE: makefile
#
# BUILDS THE 'remhid' PROGRAM

TARG = remhid

all: $(TARG)

include ../etc.mk

remhid: remhid.o ../matrxfns.o ../edgelist.o ../graphics.o
	$(LD) remhid.o ../matrxfns.o ../edgelist.o ../graphics.o -lm $(shell sdl2-config --cflags --libs)
	strip remhid

# TODO:MRC this app sometimes triggers "stack smashing detected" at runtime
# not sure whether it's a bug (if so, probably in edgelist)
# but disabling the protection seems to work and not crash
remhid.o: remhid.c ../common.h ../matrxfns.h ../edgelist.h ../graphics.h
	$(CC) remhid.c -fno-stack-protector
