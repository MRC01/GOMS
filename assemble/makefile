# FILE: makefile
#
# BUILDS THE 'assemble' PROGRAM

TARG = assemble

all: $(TARG)

include ../etc.mk

assemble: assemble.o
	$(LD) assemble.o

assemble.o: assemble.c
	$(CC) assemble.c
